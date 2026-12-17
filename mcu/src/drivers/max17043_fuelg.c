
/**
  ******************************************************************************
  * @file    max17043_fuelg.c
  * @brief   MAX17043 fuel gauge: cell voltage and state of charge over I2C1.
  *
  *          This file provides functions to:
  *           + Check the gauge is on the bus
  *           + Read the cell voltage in mV
  *           + Read the state of charge in whole %
  ******************************************************************************
  *
  * Read-only: no POR, quick-start or CONFIG write. The gauge runs off the battery and keeps its
  * estimate across STM32 resets, which a restart would throw away. RCOMP stays at its default.
  *
  * Returns i2c_status_t, not fault_t: battery.c decides what a failed read means.
  ******************************************************************************
  */

#include "stm32u575_regs.h"
#include "max17043.h"
#include "i2c.h"

#include <stdint.h>

// Registers are 16-bit, MSB first (datasheet Figure 7). The value is only written on I2C_OK
static i2c_status_t read_reg16(uint8_t reg, uint16_t *value)
{
    uint8_t raw[2];
    i2c_status_t status = i2c_read_reg(MAX17043_I2C_ADDR, reg, raw, 2u);

    if (status == I2C_OK) {
        *value = (uint16_t)(((uint16_t)raw[0] << 8) | raw[1]);
    }

    return status;
}


i2c_status_t max17043_read_soc(uint8_t *percent)
{
    uint16_t raw;
    i2c_status_t status = read_reg16(MAX17043_REG_SOC, &raw);

    if (status == I2C_OK) {
        *percent = (uint8_t)(raw >> MAX17043_SOC_FRAC_BITS);    // High byte is whole %, the 1/256 % fraction is dropped
    }

    return status;
}

i2c_status_t max17043_read_mv(uint16_t *mv)
{
    uint16_t raw;
    i2c_status_t status = read_reg16(MAX17043_REG_VCELL, &raw);

    if (status == I2C_OK) {
        *mv = (uint16_t)(((uint32_t)(raw >> MAX17043_VCELL_SHIFT) * MAX17043_VCELL_UV_LSB) / 1000u);    // 12 bits at 1.25 mV: 5118 mV max, fits a uint16_t
    }

    return status;
}

i2c_status_t init_max17043(void)
{
    uint16_t version;   // The datasheet gives no fixed value: only the read succeeding matters

    return read_reg16(MAX17043_REG_VERSION, &version);
}
