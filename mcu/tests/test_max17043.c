#include "stm32u575_regs.h"
#include "max17043.h"
#include "i2c.h"

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CHECK(condition) do { \
    if (!(condition)) { \
        (void)fprintf(stderr, "%s:%d: assertion failed: %s\n", \
            __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

#define CHECK_HEX(actual, expected) do { \
    const uint32_t actual_val = (uint32_t)(actual); \
    const uint32_t expected_val = (uint32_t)(expected); \
    if (actual_val != expected_val) { \
        (void)fprintf(stderr, "%s:%d: expected 0x%08" PRIX32 \
            ", got 0x%08" PRIX32 "\n", __FILE__, __LINE__, \
            expected_val, actual_val); \
        return 1; \
    } \
} while (0)


/* Fake: i2c.c is not linked. Each register holds its two bytes as the gauge sends them, MSB first */

static uint8_t fake_regs[256][2];
static i2c_status_t fake_status;
static uint8_t last_saddr;
static uint8_t last_reg;
static uint8_t last_len;

i2c_status_t i2c_read_reg(const uint8_t saddr, uint8_t reg, uint8_t *read_buffer, uint8_t read_len)
{
    last_saddr = saddr;
    last_reg = reg;
    last_len = read_len;

    for (uint8_t i = 0u; (i < read_len) && (i < 2u); i++) {
        read_buffer[i] = (fake_status == I2C_OK) ? fake_regs[reg][i] : 0xAAu;    // Junk on failure, like a partial read
    }

    return fake_status;
}

static void fake_reset(void)
{
    memset(fake_regs, 0, sizeof fake_regs);
    fake_status = I2C_OK;
    last_saddr = 0u;
    last_reg = 0u;
    last_len = 0u;
}

static void fake_reg(uint8_t reg, uint8_t msb, uint8_t lsb)
{
    fake_regs[reg][0] = msb;
    fake_regs[reg][1] = lsb;
}


/* max17043_read_mv() */

int test_read_mv_full_cell(void)
{
    uint16_t mv = 0u;

    fake_reset();
    fake_reg(MAX17043_REG_VCELL, 0xD2u, 0x0Fu);     // 3360 counts; the low nibble is not part of the reading

    CHECK(max17043_read_mv(&mv) == I2C_OK);
    CHECK_HEX(mv, 4200u);
    CHECK_HEX(last_saddr, MAX17043_I2C_ADDR);
    CHECK_HEX(last_reg, MAX17043_REG_VCELL);
    CHECK_HEX(last_len, 2u);

    return 0;
}

int test_read_mv_truncates_below_1mv(void)
{
    uint16_t mv = 0u;

    fake_reset();
    fake_reg(MAX17043_REG_VCELL, 0xB9u, 0x10u);     // 2961 counts = 3701.25 mV

    CHECK(max17043_read_mv(&mv) == I2C_OK);
    CHECK_HEX(mv, 3701u);

    return 0;
}

int test_read_mv_max_does_not_overflow(void)
{
    uint16_t mv = 0u;

    fake_reset();
    fake_reg(MAX17043_REG_VCELL, 0xFFu, 0xF0u);     // 4095 counts = 5118.75 mV

    CHECK(max17043_read_mv(&mv) == I2C_OK);
    CHECK_HEX(mv, 5118u);

    return 0;
}


/* max17043_read_soc() */

int test_read_soc_whole_percent(void)
{
    uint8_t percent = 0u;

    fake_reset();
    fake_reg(MAX17043_REG_SOC, 0x55u, 0x80u);       // 85.5 %

    CHECK(max17043_read_soc(&percent) == I2C_OK);
    CHECK_HEX(percent, 85u);
    CHECK_HEX(last_reg, MAX17043_REG_SOC);

    return 0;
}

int test_read_soc_above_100_not_clamped(void)
{
    uint8_t percent = 0u;

    fake_reset();
    fake_reg(MAX17043_REG_SOC, 0x65u, 0x00u);       // 101 %

    CHECK(max17043_read_soc(&percent) == I2C_OK);
    CHECK_HEX(percent, 101u);

    return 0;
}


/* Failures */

int test_failed_read_leaves_output(void)
{
    uint16_t mv = 1234u;
    uint8_t percent = 42u;

    fake_reset();
    fake_status = I2C_NACK;
    CHECK(max17043_read_mv(&mv) == I2C_NACK);
    CHECK_HEX(mv, 1234u);

    fake_status = I2C_TIMEOUT;
    CHECK(max17043_read_soc(&percent) == I2C_TIMEOUT);
    CHECK_HEX(percent, 42u);

    return 0;
}


/* init_max17043() */

int test_init_reads_version(void)
{
    fake_reset();

    CHECK(init_max17043() == I2C_OK);
    CHECK_HEX(last_reg, MAX17043_REG_VERSION);

    fake_status = I2C_NACK;
    CHECK(init_max17043() == I2C_NACK);

    return 0;
}


int main(void)
{
    int (*const tests[])(void) = {
        test_read_mv_full_cell,
        test_read_mv_truncates_below_1mv,
        test_read_mv_max_does_not_overflow,
        test_read_soc_whole_percent,
        test_read_soc_above_100_not_clamped,
        test_failed_read_leaves_output,
        test_init_reads_version,
    };

    for (size_t i = 0u; i < (sizeof tests / sizeof tests[0]); i++) {
        if (tests[i]() != 0) {
            return 1;
        }
    }

    return 0;
}
