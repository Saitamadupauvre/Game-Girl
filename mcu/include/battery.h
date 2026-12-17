#ifndef BATTERY_H
    #define BATTERY_H

#include <stdint.h>

#define BATTERY_PERCENT_UNKNOWN 0xFFu   // battery_percent() while the level is UNKNOWN

// Classified by battery.c from the gauge's SOC, shown by led.c
typedef enum {
    BATTERY_LEVEL_UNKNOWN,      // No good read yet, or the gauge stopped answering
    BATTERY_LEVEL_OK,           // 35% and above
    BATTERY_LEVEL_LOW,          // Below 35%
    BATTERY_LEVEL_CRITICAL,     // Below 15%
} battery_level_t;

battery_level_t battery_classify(battery_level_t prev, uint8_t percent);

void init_battery(void);
void battery_task(void);

battery_level_t battery_level(void);
uint8_t battery_percent(void);

#ifdef GAME_GIRL_HOST_TEST
void battery_reset_test(void);
#endif

#endif
