#include "led.h"
#include "fault.h"

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK_BOOL(actual, expected) do { \
    const bool actual_value = (actual); \
    const bool expected_value = (expected); \
    if (actual_value != expected_value) { \
        (void)fprintf(stderr, "%s:%d: %s: expected %s, got %s\n", \
            __FILE__, __LINE__, #actual, \
            expected_value ? "on" : "off", \
            actual_value ? "on" : "off"); \
        return 1; \
    } \
} while (0)

#define RUN_TEST(test) do { \
    if ((test)() != 0) { \
        return 1; \
    } \
} while (0)

#define PERIOD LED_CRITICAL_BLINK_PERIOD_MS
#define ON_MS  LED_CRITICAL_BLINK_ON_MS

static led_output_t outputs_at(bool charger_connected, battery_level_t level,
    uint32_t now_ms)
{
    const led_input_t input = {
        .charger_connected = charger_connected,
        .battery_level = level,
    };

    return update_led_outputs(&input, now_ms);
}

// Sample times spread over several blink periods and the uint32_t range.
static const uint32_t sample_times[] = {
    0u, 1u, ON_MS - 1u, ON_MS, PERIOD - 1u, PERIOD, 12345u,
    UINT32_MAX / 2u, UINT32_MAX - 1u, UINT32_MAX,
};

#define SAMPLE_COUNT (sizeof(sample_times) / sizeof(sample_times[0]))

static int test_all_off_when_idle(void)
{
    for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
        const led_output_t out = outputs_at(false, BATTERY_LEVEL_OK,
            sample_times[i]);

        CHECK_BOOL(out.charging_led, false);
        CHECK_BOOL(out.battery_led, false);
    }

    return 0;
}

static int test_charging_led_follows_charger(void)
{
    const battery_level_t levels[] = {
        BATTERY_LEVEL_UNKNOWN, BATTERY_LEVEL_OK, BATTERY_LEVEL_LOW, BATTERY_LEVEL_CRITICAL,
    };

    for (size_t l = 0; l < (sizeof levels / sizeof levels[0]); ++l) {
        for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
            CHECK_BOOL(outputs_at(true, levels[l], sample_times[i]).charging_led,
                true);
            CHECK_BOOL(outputs_at(false, levels[l], sample_times[i]).charging_led,
                false);
        }
    }

    return 0;
}

static int test_battery_led_solid_when_low(void)
{
    for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
        CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_LOW,
            sample_times[i]).battery_led, true);
    }

    return 0;
}

static int test_battery_led_off_when_ok(void)
{
    for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
        CHECK_BOOL(outputs_at(true, BATTERY_LEVEL_OK,
            sample_times[i]).battery_led, false);
    }

    return 0;
}

static int test_battery_led_blinks_when_critical(void)
{
    // First period: on phase, then off phase.
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, 0u).battery_led, true);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, ON_MS - 1u).battery_led,
        true);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, ON_MS).battery_led,
        false);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, PERIOD - 1u).battery_led,
        false);

    // Next period starts lit again.
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, PERIOD).battery_led,
        true);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL,
        PERIOD + ON_MS - 1u).battery_led, true);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL,
        PERIOD + ON_MS).battery_led, false);

    // Far in the future, the pattern repeats the same way.
    const uint32_t far = PERIOD * 1000000u;

    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL, far).battery_led, true);
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_CRITICAL,
        far + ON_MS).battery_led, false);

    return 0;
}

static int test_battery_led_unknown_flash_code(void)
{
    const uint32_t flashing_ms = LED_UNKNOWN_FLASHES * LED_UNKNOWN_SLOT_MS;
    const uint32_t period = flashing_ms + LED_UNKNOWN_PAUSE_MS;

    // Each flash: lit for ON_MS, dark for the rest of its slot
    for (uint32_t f = 0u; f < LED_UNKNOWN_FLASHES; ++f) {
        const uint32_t slot = f * LED_UNKNOWN_SLOT_MS;

        CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_UNKNOWN, slot).battery_led, true);
        CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_UNKNOWN, slot + LED_UNKNOWN_ON_MS - 1u).battery_led, true);
        CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_UNKNOWN, slot + LED_UNKNOWN_ON_MS).battery_led, false);
    }

    // Dark for the whole pause, then the code repeats
    for (uint32_t t = flashing_ms; t < period; ++t) {
        CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_UNKNOWN, t).battery_led, false);
    }
    CHECK_BOOL(outputs_at(false, BATTERY_LEVEL_UNKNOWN, period).battery_led, true);

    return 0;
}

static int test_red_led_off_while_charging(void)
{
    const battery_level_t levels[] = {
        BATTERY_LEVEL_UNKNOWN, BATTERY_LEVEL_OK, BATTERY_LEVEL_LOW, BATTERY_LEVEL_CRITICAL,
    };

    for (size_t l = 0; l < (sizeof levels / sizeof levels[0]); ++l) {
        for (uint32_t t = 0; t < 3u * PERIOD; ++t) {
            CHECK_BOOL(outputs_at(true, levels[l], t).battery_led, false);
        }
    }

    return 0;
}

static int test_critical_blink_duty_cycle(void)
{
    uint32_t lit = 0;

    for (uint32_t t = 0; t < PERIOD; ++t) {
        if (outputs_at(false, BATTERY_LEVEL_CRITICAL, t).battery_led) {
            ++lit;
        }
    }

    if (lit != ON_MS) {
        (void)fprintf(stderr, "%s:%d: lit %u ms per period, expected %u\n",
            __FILE__, __LINE__, (unsigned)lit, (unsigned)ON_MS);
        return 1;
    }

    return 0;
}

static int test_input_is_not_modified(void)
{
    const led_input_t input = {
        .charger_connected = true,
        .battery_level = BATTERY_LEVEL_CRITICAL,
        .active_fault = FAULT_USB_HANG,
    };
    led_input_t copy = input;

    (void)update_led_outputs(&copy, 42u);

    CHECK_BOOL(copy.charger_connected, input.charger_connected);
    CHECK_BOOL(copy.battery_level == input.battery_level, true);
    CHECK_BOOL(copy.active_fault == input.active_fault, true);

    return 0;
}


/* Fault LED (blue) */

static bool fault_led_at(fault_t sys_fault, uint32_t now_ms)
{
    const led_input_t input = {
        .charger_connected = false,
        .battery_level = BATTERY_LEVEL_OK,
        .active_fault = sys_fault,
    };

    return update_led_outputs(&input, now_ms).fault_led;
}

// Expected blink codes, written out here rather than read from led.c
static const struct {
    fault_t sys_fault;
    uint32_t flashes;
} blink_codes[] = {
    { FAULT_CLOCK_VOS,            2u },
    { FAULT_CLOCK_MSIS_NOT_READY, 2u },
    { FAULT_CLOCK_MSIS_RANGE,     2u },
    { FAULT_USB_HSI48,            3u },
    { FAULT_USB_CORE_RESET,       3u },
    { FAULT_USB_VDDUSB,           3u },
    { FAULT_USB_HOST_LOST,        4u },
    { FAULT_USB_HANG,             5u },
};

#define BLINK_CODE_COUNT (sizeof(blink_codes) / sizeof(blink_codes[0]))

static uint32_t fault_period(uint32_t flashes)
{
    return (flashes * LED_FAULT_SLOT_MS) + LED_FAULT_PAUSE_MS;
}

static int test_fault_led_off_when_healthy(void)
{
    for (size_t i = 0; i < SAMPLE_COUNT; ++i) {
        CHECK_BOOL(fault_led_at(FAULT_NONE, sample_times[i]), false);
    }

    return 0;
}

static int test_fault_led_off_for_unknown_codes(void)
{
    const fault_t unknown[] = {
        FAULT_SYS_WATCHDOG_CONFIG, FAULT_SYS_WATCHDOG_LOOP, (fault_t)0xF0,
    };

    for (size_t c = 0; c < 3u; ++c) {
        for (uint32_t t = 0; t < 5000u; ++t) {
            CHECK_BOOL(fault_led_at(unknown[c], t), false);
        }
    }

    return 0;
}

static int test_fault_led_flash_count_per_code(void)
{
    for (size_t c = 0; c < BLINK_CODE_COUNT; ++c) {
        const uint32_t period = fault_period(blink_codes[c].flashes);
        uint32_t flashes = 0u;
        uint32_t lit_ms = 0u;
        bool was_on = false;

        for (uint32_t t = 0; t < period; ++t) {
            const bool on = fault_led_at(blink_codes[c].sys_fault, t);
            if (on && !was_on) {
                ++flashes;
            }
            if (on) {
                ++lit_ms;
            }
            was_on = on;
        }

        if ((flashes != blink_codes[c].flashes) ||
            (lit_ms != blink_codes[c].flashes * LED_FAULT_ON_MS)) {
            (void)fprintf(stderr, "%s:%d: fault 0x%02X: %u flashes, %u ms lit, expected %u flashes\n",
                __FILE__, __LINE__, (unsigned)blink_codes[c].sys_fault,
                (unsigned)flashes, (unsigned)lit_ms, (unsigned)blink_codes[c].flashes);
            return 1;
        }
    }

    return 0;
}

static int test_fault_led_pause_then_repeat(void)
{
    for (size_t c = 0; c < BLINK_CODE_COUNT; ++c) {
        const fault_t sys_fault = blink_codes[c].sys_fault;
        const uint32_t flashing_ms = blink_codes[c].flashes * LED_FAULT_SLOT_MS;
        const uint32_t period = fault_period(blink_codes[c].flashes);

        // Last flash ends, then the whole pause is dark
        CHECK_BOOL(fault_led_at(sys_fault, flashing_ms - LED_FAULT_SLOT_MS), true);
        for (uint32_t t = flashing_ms; t < period; ++t) {
            CHECK_BOOL(fault_led_at(sys_fault, t), false);
        }

        // Next code starts lit, and far later the pattern is the same
        CHECK_BOOL(fault_led_at(sys_fault, period), true);
        CHECK_BOOL(fault_led_at(sys_fault, period * 1000u), true);
        CHECK_BOOL(fault_led_at(sys_fault, (period * 1000u) + LED_FAULT_ON_MS), false);
    }

    return 0;
}

static int test_fault_does_not_change_red_or_green(void)
{
    const battery_level_t levels[] = {
        BATTERY_LEVEL_UNKNOWN, BATTERY_LEVEL_OK, BATTERY_LEVEL_LOW, BATTERY_LEVEL_CRITICAL,
    };

    for (size_t l = 0; l < (sizeof levels / sizeof levels[0]); ++l) {
        for (uint32_t charger = 0; charger < 2u; ++charger) {
            for (uint32_t t = 0; t < 3000u; ++t) {
                const led_input_t healthy = {
                    .charger_connected = (charger != 0u),
                    .battery_level = levels[l],
                    .active_fault = FAULT_NONE,
                };
                led_input_t faulty = healthy;
                faulty.active_fault = FAULT_USB_HANG;

                const led_output_t want = update_led_outputs(&healthy, t);
                const led_output_t got = update_led_outputs(&faulty, t);

                CHECK_BOOL(got.charging_led, want.charging_led);
                CHECK_BOOL(got.battery_led, want.battery_led);
            }
        }
    }

    return 0;
}

int main(void)
{
    RUN_TEST(test_all_off_when_idle);
    RUN_TEST(test_charging_led_follows_charger);
    RUN_TEST(test_battery_led_solid_when_low);
    RUN_TEST(test_battery_led_off_when_ok);
    RUN_TEST(test_battery_led_blinks_when_critical);
    RUN_TEST(test_battery_led_unknown_flash_code);
    RUN_TEST(test_red_led_off_while_charging);
    RUN_TEST(test_critical_blink_duty_cycle);
    RUN_TEST(test_input_is_not_modified);
    RUN_TEST(test_fault_led_off_when_healthy);
    RUN_TEST(test_fault_led_off_for_unknown_codes);
    RUN_TEST(test_fault_led_flash_count_per_code);
    RUN_TEST(test_fault_led_pause_then_repeat);
    RUN_TEST(test_fault_does_not_change_red_or_green);

    return 0;
}
