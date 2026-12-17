
#ifndef MAX_17043_H
    #define MAX_17043_H

    // 7-bit I2C address, fixed in silicon. 0x6C write / 0x6D read once shifted.
    #define MAX17043_I2C_ADDR       0x36u

    // Register map. All registers are 16-bit, MSB at the even address; both bytes must
    // go in one transaction or the access is ignored.
    #define MAX17043_REG_VCELL      0x02u   // R:  12-bit cell voltage, left-aligned
    #define MAX17043_REG_SOC        0x04u   // R:  state of charge, 8.8 fixed point in %
    #define MAX17043_REG_MODE       0x06u   // W:  special commands
    #define MAX17043_REG_VERSION    0x08u   // R:  silicon version
    #define MAX17043_REG_CONFIG     0x0Cu   // RW: RCOMP | SLEEP | ALRT | ATHD
    #define MAX17043_REG_COMMAND    0xFEu   // W:  special commands

    // VCELL: drop the 4 always-zero LSBs, then 1.25 mV per count.
    #define MAX17043_VCELL_SHIFT    4u
    #define MAX17043_VCELL_UV_LSB   1250u

    // SOC: high byte = whole %, low byte = 1/256 %.
    #define MAX17043_SOC_FRAC_BITS  8u

    // MODE commands.
    #define MAX17043_MODE_QUICKSTART    0x4000u // Restart the SOC estimate as if just powered

    // COMMAND commands. The chip resets on the last bit and does not ACK it.
    #define MAX17043_COMMAND_POR        0x0054u

    // CONFIG fields.
    #define MAX17043_CONFIG_RCOMP_POS   8u
    #define MAX17043_CONFIG_RCOMP_MSK   (0xFFu << MAX17043_CONFIG_RCOMP_POS)    // Model compensation, battery-specific
    #define MAX17043_CONFIG_SLEEP       (1u << 7)   // 1 = sleep; only clearing it (or POR) wakes the chip
    #define MAX17043_CONFIG_ALRT        (1u << 5)   // Set by the chip when SOC < ATHD; software clears it
    #define MAX17043_CONFIG_ATHD_MSK    0x1Fu       // Alert threshold, stored as 32 - percent
    #define MAX17043_CONFIG_DEFAULT     0x971Cu     // RCOMP 0x97, alert at 4%

    // Alert threshold in percent (1..32) to its ATHD field encoding.
    #define MAX17043_ATHD(pct)          ((32u - (pct)) & MAX17043_CONFIG_ATHD_MSK)

    #include "i2c.h"

    #include <stdint.h>

    // Presence check: reads VERSION. Leaves the gauge's running estimate alone.
    i2c_status_t init_max17043(void);

    i2c_status_t max17043_read_mv(uint16_t *mv);
    i2c_status_t max17043_read_soc(uint8_t *percent);   // Whole %, may briefly exceed 100 after charging


#endif
