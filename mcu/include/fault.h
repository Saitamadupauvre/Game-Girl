
#ifndef FAULT_H
    #define FAULT_H

    #include <stdint.h>

/*
 * Fault codes: 0xSN
 *
 *   S (high nibble) = subsystem, which part of the firmware failed (fault_subsystem_t)
 *   N (low nibble)  = step,      which wait or check inside it failed
 *
 * The values are fixed on purpose: they are stored in a backup register and sent to the Pi, so an
 * existing code must never change. Add new codes at the end of their subsystem's block.
 * Each subsystem has room for 16 codes (N = 0x0-0xF).
 */

typedef enum {
    FAULT_NONE                  = 0x00,     // Must stay 0: zeroed memory reads as "no fault"

    // 0x1_: clock (hardware_clock.c)
    FAULT_CLOCK_VOS             = 0x10,     // PWR_VOSR.VOSRDY never set after selecting range 3
    FAULT_CLOCK_MSIS_NOT_READY  = 0x11,     // RCC_CR.MSISRDY not set before changing the range
    FAULT_CLOCK_MSIS_RANGE      = 0x12,     // RCC_CR.MSISRDY not set again after switching to 24 MHz

    // 0x2_: USB start-up (usb.c)
    FAULT_USB_HSI48             = 0x20,     // RCC_CR.HSI48RDY never set
    FAULT_USB_AHB_IDLE          = 0x21,     // GRSTCTL.AHBIDL never set before the core soft reset
    FAULT_USB_CORE_RESET        = 0x22,     // GRSTCTL.CSRST never cleared
    FAULT_USB_DEVICE_MODE       = 0x23,     // GINTSTS.CMOD still says host after forcing device mode
    FAULT_USB_TX_FLUSH          = 0x24,     // TX FIFO flush timed out
    FAULT_USB_RX_FLUSH          = 0x25,     // RX FIFO flush timed out
    FAULT_USB_BSESSION          = 0x26,     // GOTGCTL.BSVLD not set after the B-valid override
    FAULT_USB_VDDUSB            = 0x27,     // PWR_SVMSR.VDDUSBRDY never set: VDDUSB absent
    FAULT_USB_HOST_LOST         = 0x28,     // Bus active but the host made no progress; soft replug
    FAULT_USB_HANG              = 0x29,     // 3 watchdog resets in a row with the USB breadcrumb: USB disabled

    // 0x3_: system / software
    FAULT_SYS_WATCHDOG_LOOP     = 0x30,     // Too many watchdog resets in a row (#42)
    FAULT_SYS_HARDFAULT         = 0x31,     // Reached the HardFault handler (needs startup code, #46)
    FAULT_SYS_WATCHDOG_CONFIG   = 0x32,     // IWDG_SR never cleared after writing PR/RLR: still runs, on whichever values were applied

    FAULT_I2C_INIT              = 0x50,     // RCC_CR.HSIRDY never set: no I2C1 kernel clock, battery level stays unknown
    FAULT_I2C_LOST              = 0x51,     // Gauge stopped answering after init (battery.c, failed polls)
    FAULT_I2C_HANG              = 0x52,     // 3 watchdog resets in a row with the I2C breadcrumb: I2C disabled
} fault_t;

// Which part of the firmware a fault or a breadcrumb points to (high nibble of a fault_t).
typedef enum {
    FAULT_SUBSYS_NONE   = 0x0,
    FAULT_SUBSYS_CLOCK  = 0x1,
    FAULT_SUBSYS_USB    = 0x2,
    FAULT_SUBSYS_SYS    = 0x3,
    FAULT_SUBSYS_INPUT  = 0x4,
    FAULT_SUBSYS_I2C    = 0x5,
    FAULT_SUBSYS_POWER  = 0x6,

    FAULT_SUBSYS_COUNT,                     // Array size, keep last
} fault_subsystem_t;


static inline fault_subsystem_t fault_subsys(fault_t f)
{
    return (fault_subsystem_t)(((uint8_t)f >> 4) & 0xFu);
}

static inline uint8_t fault_step(fault_t f)
{
    return (uint8_t)((uint8_t)f & 0xFu);
}

// Right after init_backup(), before anything can fault_log(): keeps the previous boot's last fault, then clears the slot.
void init_fault(void);

void fault_log(fault_t f);
void fault_clear_failure(fault_subsystem_t subsys);
void fault_set_failure(fault_t f);

fault_t fault_read_active(fault_subsystem_t subsys);
fault_t fault_first_active(void);   // Lowest subsystem first: a clock fault also stops USB, so it is the cause
fault_t fault_prev_boot(void);      // Last fault logged before the latest reset, FAULT_NONE after a power cut
uint8_t fault_read_count(fault_subsystem_t subsys);     // Faults logged this boot, saturates at 255

#ifdef GAME_GIRL_HOST_TEST
// Host tests only: clear the history and the active faults, as at power-on.
void fault_reset_test(void);
#endif

#endif
