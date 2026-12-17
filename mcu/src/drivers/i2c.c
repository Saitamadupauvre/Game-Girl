/**
  ******************************************************************************
  * @file    i2c.c
  * @brief   I2C1 controller on PB8 (SCL) / PB9 (SDA) at 100 kHz, polled.
  *
  *          This file provides functions to:
  *           + Clock, pin and peripheral setup, with bus recovery
  *           + Write bytes to a device
  *           + Read bytes from a device register
  ******************************************************************************
  *
  * Fixed to I2C1: the peripheral, pins and timing are hardcoded. The device address, register and
  * buffers are passed in, so any device on this bus can use it. Byte order and register meaning
  * belong to the device driver.
  *
  * The kernel clock is HSI16, so TIMINGR stays valid if MSIS falls back to 4 MHz. Transfers are
  * polled with one timeout each from timer_api. Must run after init_timer().
  ******************************************************************************
  */

#include "stm32u575_regs.h"
#include "i2c.h"
#include "cpu.h"
#include "timer_api.h"

#include <stdbool.h>
#include <stdint.h>

#define I2C1_TIMINGR_100KHZ     0x30420F13UL    // RM0456 Table 664: 100 kHz from a 16 MHz kernel clock. PRESC 3, SCLDEL 4, SDADEL 2, SCLH 0x0F, SCLL 0x13


// A gauge transfer takes ~0.5 ms; the timer ticks in 1 ms, so leave margin
#define I2C_TRANSFER_TIMEOUT_MS 5UL
#define HSI16_READY_TIMEOUT_MS  2UL

#define BUS_RECOVERY_CLOCKS     9u  // A stuck target releases SDA within 9 SCL clocks

#define BUS_RECOVERY_HALF_PERIOD_MS 2UL     // Timer resolution is 1 ms, so 2 ms guarantees at least 1 ms per half clock (I2C needs >= 4.7 us)

#define I2C_ISR_ERRORS  (I2C_ISR_BERR | I2C_ISR_ARLO)

/*
 * Software reset (RM0456 65.4.6): PE = 0 clears the state machine and the status flags, and must
 * stay low for 3 APB cycles. Reading PE back until it is 0 covers that. It does not free a target
 * holding SDA low: bus_recover() does.
 */
static void peripheral_reset(void)
{
    I2C1_CR1 &= ~I2C_CR1_PE;
    while ((I2C1_CR1 & I2C_CR1_PE) != 0u) {
        cpu_nop();
    }

    I2C1_CR1 |= I2C_CR1_PE;
}

/*
 * Waits for one ISR flag, checking for errors on every pass. The deadline covers the whole
 * transfer, set by the caller. On a bus error or timeout the peripheral is reset, which also
 * clears the ISR flags (RM0456 65.4.6).
 */
static i2c_status_t wait_flag(uint32_t flag, const deadline_t *deadline)
{
    for (;;) {
        uint32_t isr = I2C1_ISR;

        // Checked before flag: after a NACK, STOPF is set too
        if ((isr & I2C_ISR_NACKF) != 0u) {
            // Hardware sends STOP after a NACK; wait for it so the bus is free on return
            while ((I2C1_ISR & I2C_ISR_STOPF) == 0u) {
                if (timer_expired(deadline)) {
                    peripheral_reset();
                    return I2C_TIMEOUT;
                }
            }
            I2C1_ICR = I2C_ICR_NACKCF | I2C_ICR_STOPCF;
            return I2C_NACK;
        }
        if ((isr & I2C_ISR_ERRORS) != 0u) {
            peripheral_reset();
            return I2C_BUS_ERROR;
        }
        if ((isr & flag) != 0u) {
            return I2C_OK;
        }
        if (timer_expired(deadline)) {
            peripheral_reset();
            return I2C_TIMEOUT;
        }
    }
}

static void half_clock_wait(void)
{
    deadline_t wait;

    timer_start(&wait, BUS_RECOVERY_HALF_PERIOD_MS);
    while (!timer_expired(&wait)) {
        cpu_nop();
    }
}

/*
 * Frees a target holding SDA low, e.g. after an MCU reset mid-read (UM10204 3.1.16): clocks SCL
 * until SDA is released, then sends a STOP. Pins must already be open-drain. Leaves them as
 * released GPIO outputs; init_i2c() hands them to the peripheral.
 */
static void bus_recover(void)
{
    const uint32_t pins = GPIO_2BIT_MASK(I2C1_SCL_PIN) | GPIO_2BIT_MASK(I2C1_SDA_PIN);

    GPIOB_BSRR = GPIO_BSRR_SET(I2C1_SCL_PIN) | GPIO_BSRR_SET(I2C1_SDA_PIN);    // Released before driving
    GPIOB_MODER = (GPIOB_MODER & ~pins) | GPIO_MODE_OUTPUT(I2C1_SCL_PIN) | GPIO_MODE_OUTPUT(I2C1_SDA_PIN);
    half_clock_wait();

    for (uint32_t i = 0; i < BUS_RECOVERY_CLOCKS; i++) {
        if ((GPIOB_IDR & GPIO_IDR_PIN_BIT(I2C1_SDA_PIN)) != 0u) {
            break;
        }
        GPIOB_BSRR = GPIO_BSRR_RESET(I2C1_SCL_PIN);
        half_clock_wait();
        GPIOB_BSRR = GPIO_BSRR_SET(I2C1_SCL_PIN);
        half_clock_wait();
    }

    // STOP: SDA goes low while SCL is low, then rises while SCL is high
    GPIOB_BSRR = GPIO_BSRR_RESET(I2C1_SCL_PIN);
    half_clock_wait();
    GPIOB_BSRR = GPIO_BSRR_RESET(I2C1_SDA_PIN);
    half_clock_wait();
    GPIOB_BSRR = GPIO_BSRR_SET(I2C1_SCL_PIN);
    half_clock_wait();
    GPIOB_BSRR = GPIO_BSRR_SET(I2C1_SDA_PIN);
    half_clock_wait();
}

// The bus must be free before a START: a target may still hold it from an interrupted transfer
static i2c_status_t wait_bus_idle(const deadline_t *deadline)
{
    while ((I2C1_ISR & I2C_ISR_BUSY) != 0u) {
        if (timer_expired(deadline)) {
            peripheral_reset();
            return I2C_TIMEOUT;
        }
    }

    return I2C_OK;
}

i2c_status_t i2c_write(const uint8_t saddr, const uint8_t *data_buffer, uint8_t data_len)
{
    deadline_t deadline;
    i2c_status_t status;

    if (data_len == 0u) {
        return I2C_OK;
    }

    timer_start(&deadline, I2C_TRANSFER_TIMEOUT_MS);
    status = wait_bus_idle(&deadline);
    if (status != I2C_OK) {
        return status;
    }

    // Written whole, not ORed, so the last transfer's NBYTES and RD_WRN can't carry over
    I2C1_CR2 = ((uint32_t)saddr << I2C_CR2_SADD_Pos) | ((uint32_t)data_len << I2C_CR2_NBYTES_Pos)
             | I2C_CR2_AUTOEND | I2C_CR2_START;

    for (uint8_t i = 0; i < data_len; i++) {
        status = wait_flag(I2C_ISR_TXIS, &deadline);
        if (status != I2C_OK) {
            return status;
        }
        I2C1_TXDR = data_buffer[i];
    }

    status = wait_flag(I2C_ISR_STOPF, &deadline);
    if (status == I2C_OK) {
        I2C1_ICR = I2C_ICR_STOPCF;
    }

    return status;
}

i2c_status_t i2c_read_reg(const uint8_t saddr, uint8_t reg, uint8_t *read_buffer, uint8_t read_len)
{
    deadline_t deadline;
    i2c_status_t status;

    if (read_len == 0u) {
        return I2C_OK;
    }

    timer_start(&deadline, I2C_TRANSFER_TIMEOUT_MS);
    status = wait_bus_idle(&deadline);
    if (status != I2C_OK) {
        return status;
    }

    // Register address, without AUTOEND: TC then holds SCL low for the repeated START
    I2C1_CR2 = ((uint32_t)saddr << I2C_CR2_SADD_Pos) | (1UL << I2C_CR2_NBYTES_Pos) | I2C_CR2_START;
    status = wait_flag(I2C_ISR_TXIS, &deadline);
    if (status != I2C_OK) {
        return status;
    }

    I2C1_TXDR = reg;
    status = wait_flag(I2C_ISR_TC, &deadline);
    if (status != I2C_OK) {
        return status;
    }

    // Repeated START in the read direction, STOP after the last byte
    I2C1_CR2 = ((uint32_t)saddr << I2C_CR2_SADD_Pos) | I2C_CR2_RD_WRN
             | ((uint32_t)read_len << I2C_CR2_NBYTES_Pos) | I2C_CR2_AUTOEND | I2C_CR2_START;

    for (uint8_t i = 0; i < read_len; i++) {
        status = wait_flag(I2C_ISR_RXNE, &deadline);
        if (status != I2C_OK) {
            return status;
        }
        read_buffer[i] = (uint8_t)I2C1_RXDR;
    }

    status = wait_flag(I2C_ISR_STOPF, &deadline);
    if (status == I2C_OK) {
        I2C1_ICR = I2C_ICR_STOPCF;
    }

    return status;
}

fault_t init_i2c(void)
{
    const uint32_t pins = GPIO_2BIT_MASK(I2C1_SCL_PIN) | GPIO_2BIT_MASK(I2C1_SDA_PIN);
    deadline_t hsi_ready;

    // Kernel clock: HSI16, independent of the MSIS fallback
    RCC_CR |= RCC_CR_HSION;
    timer_start(&hsi_ready, HSI16_READY_TIMEOUT_MS);
    while ((RCC_CR & RCC_CR_HSIRDY) == 0u) {
        if (timer_expired(&hsi_ready)) {
            return FAULT_I2C_INIT;
        }
    }

    RCC_CCIPR1 = (RCC_CCIPR1 & ~RCC_CCIPR1_I2C1SEL_Msk) | RCC_CCIPR1_I2C1SEL_HSI16;
    RCC_APB1ENR1 |= RCC_APB1ENR1_I2C1EN;

    I2C1_CR1 &= ~I2C_CR1_PE;        // Off while recovering, so it ignores the GPIO toggling. TIMINGR only takes writes with PE = 0

    // Open-drain with the external 4.7k pull-ups, in GPIO mode for recovery and in AF mode after
    GPIOB_OTYPER |= GPIO_OTYPE_OD(I2C1_SCL_PIN) | GPIO_OTYPE_OD(I2C1_SDA_PIN);
    GPIOB_PUPDR &= ~pins;
    bus_recover();

    GPIOB_AFRH = (GPIOB_AFRH & ~(GPIO_AFRH_MASK(I2C1_SCL_PIN) | GPIO_AFRH_MASK(I2C1_SDA_PIN)))
               | GPIO_AFRH_AF(I2C1_SCL_PIN, GPIO_AF4_I2C1) | GPIO_AFRH_AF(I2C1_SDA_PIN, GPIO_AF4_I2C1);
    GPIOB_MODER = (GPIOB_MODER & ~pins) | GPIO_MODE_ALT(I2C1_SCL_PIN) | GPIO_MODE_ALT(I2C1_SDA_PIN);

    I2C1_TIMINGR = I2C1_TIMINGR_100KHZ;
    I2C1_CR1 |= I2C_CR1_PE;

    return FAULT_NONE;
}

