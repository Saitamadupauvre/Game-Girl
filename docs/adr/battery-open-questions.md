# Battery: open questions

Decisions for `i2c.c`, `max17043_fuelg.c` and the battery service. Answers are under each question; the resulting work is in [`../todos/battery_TODO.md`](../todos/battery_TODO.md).
Also settled: the I²C driver design and polling instead of ALRT.

Still open: §3 (shutdown threshold), and the follow-ups marked *(proposed)* in the TODO: the failure count, `FAULT_I2C_HANG`, the UNKNOWN blink timing and the v2 report layout.

Suggested order: scope first (10), then the policy questions that shape the `battery.h` API (1–3).

## Battery service policy

1. **`battery_level_t`.** Move it from `led.h` to `battery.h`, and add `BATTERY_LEVEL_UNKNOWN`? If so, what does the red LED show while the level is unknown: off, or its own pattern?

    - Move it
    - Yes as teh default until we get a result of SoC after polling.
    - Faster blinks broken up by 5 secs of silence, rince and repeat.

2. **Hysteresis.** How wide a gap on the 35% and 15% thresholds, so the LED doesn't flicker at a boundary (2%? 3%?)?

    - 2% seems acceptable.

3. **Shutdown rule.** Is "under 3.3 V for 5 s" the right threshold? The cell sags under the boost converter's load (Pi 4 at about 3 A), so 3.3 V may trip early. Should a critical SOC also start a shutdown, or only the voltage?
    
    - not sure yet, rain check.

4. **Smoothing.** ModelGauge already smooths SOC. Drop the moving-average TODO unless board testing shows jitter?
    
    - Drop it.

## Driver behaviour

5. **Init sequence.** 9-clock bus recovery, then read VERSION as a presence check. No POR, no quick-start, RCOMP left at the default: the gauge runs off the battery and keeps its estimate across STM32 resets. Agreed?
    
    - Yes.

6. **Failure handling.**
   - On a failed read: keep the last value, retry, and after how many failures report `UNKNOWN`?  
        - Failed read could mean i²c failed for some reason no ?
   - Which `fault_t` codes go under `FAULT_SUBSYS_I2C`? 
        - i²c dropped off (failed polling), i²c init failed.
   - Make I2C a subsystem the reset guard can disable (the comment in `reset_guard.c` already plans it)? 
        - Yes it isnt mandatory, for our console to function

## Integration

7. **Task.** `battery_task()` in the main loop, run once a second through `timer_api`, with a breadcrumb set while it runs, as `usb_task` does?
    
    - Sure.

8. **Telemetry to the Pi.** The HID status report has 34 bytes left for battery and charger (v2). Which fields: SOC %, mV, level, charging flag? This bumps the format version to 2.

    - We want current charge, and if it's charging.

9. **Charger pins.** CHRG/STDBY drive the green LED. In scope for this branch, or later?
    
    - Explain


## Scope and tests

10. **Branch scope.** Does `feat/mcu/power` stop at "the battery level is known and shown on the LEDs", or include the shutdown state machine too?

    - We'll stack for shutdown state machine and leading power to STM and Pi.

11. **Host tests.** Test the `max17043` conversions and the `battery.c` policy on the host, with a fake `i2c.c` linked in place of the real one, like the existing test targets?

    - Sure
