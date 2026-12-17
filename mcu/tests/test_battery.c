#include "battery.h"
#include "backup.h"
#include "fault.h"
#include "max17043.h"

#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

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


/* Fakes: max17043_fuelg.c, timer.c and backup.c are not linked */

static uint32_t now_ms;
static uint32_t fake_bkp[3];
static i2c_status_t fake_version_status;
static i2c_status_t fake_soc_status;
static uint8_t fake_soc;
static uint32_t soc_reads;

uint32_t time_now_ms(void)
{
    return now_ms;
}

uint32_t backup_read(const uint32_t idx)
{
    return (idx < 3u) ? fake_bkp[idx] : 0u;
}

void backup_write(const uint32_t idx, const uint32_t value)
{
    if (idx < 3u) {
        fake_bkp[idx] = value;
    }
}

i2c_status_t init_max17043(void)
{
    return fake_version_status;
}

i2c_status_t max17043_read_soc(uint8_t *percent)
{
    soc_reads++;
    if (fake_soc_status == I2C_OK) {
        *percent = fake_soc;
    }

    return fake_soc_status;
}

// Fresh module and fault state, gauge answering with soc
static void setup(uint8_t soc)
{
    now_ms = 0u;
    fake_version_status = I2C_OK;
    fake_soc_status = I2C_OK;
    fake_soc = soc;
    soc_reads = 0u;
    fault_reset_test();
    battery_reset_test();
}

// Moves time forward one poll period and runs the task once
static void next_poll(void)
{
    now_ms += 1000u;
    battery_task();
}


/* battery_classify() */

int test_classify_falls_at_once(void)
{
    CHECK_HEX(battery_classify(BATTERY_LEVEL_OK, 35u), BATTERY_LEVEL_OK);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_OK, 34u), BATTERY_LEVEL_LOW);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_LOW, 15u), BATTERY_LEVEL_LOW);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_LOW, 14u), BATTERY_LEVEL_CRITICAL);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_OK, 14u), BATTERY_LEVEL_CRITICAL);

    return 0;
}

int test_classify_rises_with_hysteresis(void)
{
    CHECK_HEX(battery_classify(BATTERY_LEVEL_LOW, 36u), BATTERY_LEVEL_LOW);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_LOW, 37u), BATTERY_LEVEL_OK);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_CRITICAL, 16u), BATTERY_LEVEL_CRITICAL);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_CRITICAL, 17u), BATTERY_LEVEL_LOW);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_CRITICAL, 40u), BATTERY_LEVEL_OK);

    return 0;
}

int test_classify_from_unknown_uses_plain_thresholds(void)
{
    CHECK_HEX(battery_classify(BATTERY_LEVEL_UNKNOWN, 35u), BATTERY_LEVEL_OK);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_UNKNOWN, 34u), BATTERY_LEVEL_LOW);
    CHECK_HEX(battery_classify(BATTERY_LEVEL_UNKNOWN, 14u), BATTERY_LEVEL_CRITICAL);

    return 0;
}


/* init_battery() and battery_task() */

int test_task_does_nothing_before_init(void)
{
    setup(80u);

    next_poll();
    CHECK_HEX(soc_reads, 0u);
    CHECK_HEX(battery_level(), BATTERY_LEVEL_UNKNOWN);

    return 0;
}

int test_init_reads_level_at_boot(void)
{
    setup(80u);

    init_battery();
    CHECK_HEX(soc_reads, 1u);
    CHECK_HEX(battery_level(), BATTERY_LEVEL_OK);

    return 0;
}

int test_polls_once_a_second(void)
{
    setup(80u);
    init_battery();

    now_ms = 999u;
    battery_task();
    CHECK_HEX(soc_reads, 1u);

    now_ms = 1000u;
    battery_task();
    CHECK_HEX(soc_reads, 2u);

    return 0;
}

int test_three_failures_make_level_unknown(void)
{
    setup(80u);
    init_battery();

    fake_soc_status = I2C_NACK;
    next_poll();
    next_poll();
    CHECK_HEX(battery_level(), BATTERY_LEVEL_OK);
    CHECK_HEX(fault_read_active(FAULT_SUBSYS_I2C), FAULT_NONE);

    next_poll();
    CHECK_HEX(battery_level(), BATTERY_LEVEL_UNKNOWN);
    CHECK_HEX(fault_read_active(FAULT_SUBSYS_I2C), FAULT_I2C_LOST);

    // Still failing: no new fault logged each second
    next_poll();
    next_poll();
    CHECK_HEX(fault_read_count(FAULT_SUBSYS_I2C), 1u);

    return 0;
}

int test_good_read_resets_failure_count(void)
{
    setup(80u);
    init_battery();

    fake_soc_status = I2C_NACK;
    next_poll();
    next_poll();
    fake_soc_status = I2C_OK;
    next_poll();
    fake_soc_status = I2C_NACK;
    next_poll();
    next_poll();
    CHECK_HEX(battery_level(), BATTERY_LEVEL_OK);

    return 0;
}

int test_recovers_when_gauge_answers_again(void)
{
    setup(80u);
    init_battery();

    fake_soc_status = I2C_TIMEOUT;
    next_poll();
    next_poll();
    next_poll();

    fake_soc_status = I2C_OK;
    fake_soc = 20u;
    next_poll();
    CHECK_HEX(battery_level(), BATTERY_LEVEL_LOW);
    CHECK_HEX(fault_read_active(FAULT_SUBSYS_I2C), FAULT_NONE);

    return 0;
}

int test_failed_version_counts_as_failure(void)
{
    setup(80u);
    fake_version_status = I2C_NACK;
    fake_soc_status = I2C_NACK;

    init_battery();
    CHECK_HEX(soc_reads, 0u);

    next_poll();
    next_poll();
    CHECK_HEX(battery_level(), BATTERY_LEVEL_UNKNOWN);
    CHECK_HEX(fault_read_active(FAULT_SUBSYS_I2C), FAULT_I2C_LOST);

    return 0;
}


/* battery_percent() */

int test_percent_unknown_until_first_read(void)
{
    setup(80u);
    CHECK_HEX(battery_percent(), BATTERY_PERCENT_UNKNOWN);

    init_battery();
    CHECK_HEX(battery_percent(), 80u);

    return 0;
}

int test_percent_capped_and_lost(void)
{
    setup(101u);
    init_battery();
    CHECK_HEX(battery_percent(), 100u);

    fake_soc_status = I2C_NACK;
    next_poll();
    next_poll();
    next_poll();
    CHECK_HEX(battery_percent(), BATTERY_PERCENT_UNKNOWN);

    return 0;
}


int main(void)
{
    int (*const tests[])(void) = {
        test_classify_falls_at_once,
        test_classify_rises_with_hysteresis,
        test_classify_from_unknown_uses_plain_thresholds,
        test_task_does_nothing_before_init,
        test_init_reads_level_at_boot,
        test_polls_once_a_second,
        test_three_failures_make_level_unknown,
        test_good_read_resets_failure_count,
        test_recovers_when_gauge_answers_again,
        test_failed_version_counts_as_failure,
        test_percent_unknown_until_first_read,
        test_percent_capped_and_lost,
    };

    for (size_t i = 0u; i < (sizeof tests / sizeof tests[0]); i++) {
        if (tests[i]() != 0) {
            return 1;
        }
    }

    return 0;
}
