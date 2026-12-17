/**
  ******************************************************************************
  * @file    battery.c
  * @brief   Battery service: turns the gauge's state of charge into a level.
  *
  *          This file provides functions to:
  *           + Classify a SOC into OK / LOW / CRITICAL, with hysteresis
  *           + Poll the gauge once a second and count failed reads
  *           + Give the current level to the LED task
  ******************************************************************************
  *
  * A level drops as soon as SOC crosses its threshold, but only rises once SOC is
  * BATTERY_HYSTERESIS_PCT above it, so the red LED does not flicker on a boundary.
  *
  * BATTERY_FAIL_LIMIT failed reads in a row make the level UNKNOWN and set FAULT_I2C_LOST; the
  * next good read clears it. If init_battery() never ran (I2C failed to start), the task does
  * nothing and the level stays UNKNOWN.
  *
  * main.c sets the I2C breadcrumb and checks the reset guard around battery_task().
  * Tests with max17043 faked: tests/test_battery.c.
  ******************************************************************************
  */

#include "battery.h"
#include "fault.h"
#include "max17043.h"
#include "timer_api.h"

#include <stdbool.h>
#include <stdint.h>

#define BATTERY_LOW_PCT         35u
#define BATTERY_CRITICAL_PCT    15u
#define BATTERY_HYSTERESIS_PCT  2u      // Rising needs this much above a threshold
#define BATTERY_POLL_MS         1000UL
#define BATTERY_FAIL_LIMIT      3u      // Failed reads in a row before the level goes UNKNOWN

static bool started;
static battery_level_t level;
static uint8_t percent;     // Last good SOC, whole %
static uint8_t fail_count;
static deadline_t poll_timer;


static battery_level_t level_at(uint8_t percent, uint8_t margin)
{
    if (percent < (BATTERY_CRITICAL_PCT + margin)) {
        return BATTERY_LEVEL_CRITICAL;
    }
    if (percent < (BATTERY_LOW_PCT + margin)) {
        return BATTERY_LEVEL_LOW;
    }

    return BATTERY_LEVEL_OK;
}

battery_level_t battery_classify(battery_level_t prev, uint8_t percent)
{
    const battery_level_t falling = level_at(percent, 0u);
    if ((prev == BATTERY_LEVEL_UNKNOWN) || (falling >= prev)) {
        return falling;
    }

    const battery_level_t rising = level_at(percent, BATTERY_HYSTERESIS_PCT);    // Better than prev: needs the margin

    return (rising < prev) ? rising : prev;
}

static void record_failure(void)
{
    if (fail_count >= BATTERY_FAIL_LIMIT) {
        return;     // Already UNKNOWN, fault logged once
    }

    fail_count++;
    if (fail_count == BATTERY_FAIL_LIMIT) {
        level = BATTERY_LEVEL_UNKNOWN;
        fault_log(FAULT_I2C_LOST);
        fault_set_failure(FAULT_I2C_LOST);
    }
}

static void poll(void)
{
    uint8_t soc;

    if (max17043_read_soc(&soc) != I2C_OK) {
        record_failure();
        return;
    }

    if (fail_count >= BATTERY_FAIL_LIMIT) {
        fault_clear_failure(FAULT_SUBSYS_I2C);      // Gauge answering again
    }
    fail_count = 0u;
    percent = soc;
    level = battery_classify(level, soc);
}

void battery_task(void)
{
    if (!started || !timer_expired(&poll_timer)) {
        return;
    }

    timer_start(&poll_timer, BATTERY_POLL_MS);
    poll();
}

battery_level_t battery_level(void)
{
    return level;
}

uint8_t battery_percent(void)
{
    if (level == BATTERY_LEVEL_UNKNOWN) {
        return BATTERY_PERCENT_UNKNOWN;
    }

    return (percent > 100u) ? 100u : percent;   // ModelGauge can briefly read over 100 after charging
}

#ifdef GAME_GIRL_HOST_TEST
void battery_reset_test(void)
{
    started = false;
    level = BATTERY_LEVEL_UNKNOWN;
    percent = 0u;
    fail_count = 0u;
    poll_timer = (deadline_t){0};
}
#endif

void init_battery(void)
{
    started = true;

    if (init_max17043() == I2C_OK) {
        poll();     // First read now, so the level is known from boot
    } else {
        record_failure();
    }
    timer_start(&poll_timer, BATTERY_POLL_MS);
}
