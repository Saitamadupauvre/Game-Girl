# MAX17043 integration TODO

## Before ordering
- [ ] Change row 9 of the BOM from MAX17048 to MAX17043
- [ ] Confirm the battery is a standard 4.2V LiPo, not a 4.35V HV cell
- [ ] Choose a charger module (row 7) with CHRG/STDBY outputs you can reach
- [ ] Choose a boost converter (row 8) with an EN pin

## Hardware
- [ ] Find out which rail the breakout's SDA/SCL pull-ups go to; if it's above 3.3V, remove them and add 4.7k to 3.3V
- [ ] Connect CELL/VDD directly to the battery terminals, using a separate thin sense wire
- [ ] Put a 0.1 µF cap close to the gauge
- [ ] Tie QSTRT to GND
- [ ] Wire SCL → PB8 and SDA → PB9, after checking the Nucleo pinout
- [ ] Leave ALRT unconnected: it's unused, low battery is detected from the polled readings
- [ ] Wire charger CHRG/STDBY to two GPIOs with pull-ups
- [ ] Power the STM32 from an always-on 3.3V supply off the battery, not from the Pi

## Firmware
- [x] Add `i2c.c/.h`: fixed to I2C1 on PB8/PB9 at 100 kHz, but neutral about the device
  - Hardcode the instance, pins, speed and `TIMINGR`, like `timer.c` does for TIM2; no instance handle
  - Take the device address, register, buffer and length in every call: `i2c_write()`, `i2c_read_reg()` (write the register, repeated START, read)
  - Return `i2c_status_t` (`OK`, `NACK`, `TIMEOUT`, `BUS_ERROR`); one `wait_flag()` checks NACKF/BERR and the `timer.h` timeout for every transfer
  - No register meaning or byte order in `i2c.c`: the device driver assembles its own values (MAX17043 is MSB first)
  - `len` is `uint8_t`: NBYTES caps a transfer at 255 without RELOAD
  - Add a second bus (base pointer) or 16-bit register addresses only when a device needs it
- [x] Add `max17043.c/.h`, polled every 1 s. ALRT is unused: the battery service checks the polled SOC and VCELL against its own thresholds
  - Init: read VERSION as a presence check (bus recovery is in `init_i2c()`). Returns `i2c_status_t`: `battery.c` maps failures to faults
  - No POR, no quick-start, RCOMP left at the default: the gauge runs off the battery and keeps its estimate across STM32 resets
  - No SOC smoothing: ModelGauge already smooths it. Revisit only if board testing shows jitter
- [x] Add `battery.c/.h` and `battery_task()`
  - Move `battery_level_t` from `led.h` to `battery.h`; add `BATTERY_LEVEL_UNKNOWN`, the level until the first good SOC read
  - 2% hysteresis on the 35% and 15% thresholds (e.g. LOW below 35%, OK again at 37%)
  - `battery_task()` polls every 1 s through `timer_api`; `main.c` sets its breadcrumb and checks the reset guard
  - `init_battery()` reads VERSION, then SOC at once, so UNKNOWN doesn't show on a normal boot. Only called if `init_i2c()` succeeded
  - Failed read: keep the last value; after 3 failures in a row report UNKNOWN and set `FAULT_I2C_LOST` (logged once); a good read clears it
- [ ] Re-run `init_i2c()` (bus recovery) while `FAULT_I2C_LOST` is active, if board testing shows a stuck bus doesn't clear on its own
- [x] Faults under `FAULT_SUBSYS_I2C` in `fault.h`: `FAULT_I2C_INIT` (0x50), `FAULT_I2C_LOST` (0x51), `FAULT_I2C_HANG` (0x52, I²C disabled by the reset guard)
- [x] Make I2C a subsystem the reset guard can disable: the console works without the gauge. The level then stays UNKNOWN. `battery_task` must still set the I2C breadcrumb and check `reset_guard_enabled()`
- [x] Red LED while UNKNOWN: 3 flashes of 100 ms on / 100 ms off, then 5 s off, repeated. Distinct from the steady critical blink
- [ ] Read the charger state from CHRG/STDBY: none / charging / charged. Feeds `charger_connected` for the green LED (hardcoded `false` in `led_task.c` today). The gauge can't tell charging on its own: it has no current measurement. Pins wait on the charger module choice
- [x] HID status report v2: 32 bytes, format version `0x02`. Offset 30 = SOC % capped at 100, `0xFF` = unknown; offset 31 = charger state (0 none, 1 charging, 2 charged), always 0 until the charger pins are read
- [x] Host tests: `max17043` conversions with a fake `i2c_read_reg()`, and the `battery.c` policy with a fake `max17043`

Out of this branch: the shutdown state machine, the voltage cutoff and power control of the STM32 and Pi go on a branch stacked on this one. The cutoff threshold is still open (`docs/adr/battery-open-questions.md` §3)

## Pi side
- [ ] Write a daemon that reads battery data and shutdown requests over USB. Status report v2: check byte 1 = `0x02` before decoding; byte 30 `0xFF` means unknown, not 255%
- [ ] Enable the `gpio-poweroff` overlay so the Pi signals when shutdown is done
- [ ] Make the STM32 disable the boost converter after the Pi signals it's done

## Testing
- [ ] Discharge fully under a real Pi 4 load and log SOC against voltage
- [ ] Check how much SOC jumps when the charger is plugged in or unplugged
- [ ] Test low-battery shutdown from start to finish
- [ ] Check that `max17043_read_mv()` matches a multimeter reading at the cell
- [ ] Unplug the gauge and plug it back in: the level goes UNKNOWN with `FAULT_I2C_LOST`, then recovers on its own
- [ ] No gauge wired: red LED shows the UNKNOWN pattern (3 quick flashes, 5 s off) and status byte 30 reads `0xFF`
- [ ] Logic analyser on PB8/PB9: 100 kHz SCL, a VERSION then SOC read at boot, one SOC read per second after

## Work Tomorrow (2026-12-11)
1. [x] `i2c.h`: `i2c_status_t` and the two prototypes, so the gauge driver can build against it
2. [x] `max17043_fuelg.c` + host tests: conversions and init, with the fake `i2c.c`
3. [x] `i2c.c`: the real I2C1 driver; build check for the ARM target (no board to run it yet)
4. [x] `fault.h`: the I2C fault codes, before `battery.c` logs them
5. [x] `battery.c` + tests: levels, hysteresis, UNKNOWN, failure counting. Also moved the enum out of `led.h` and added the UNKNOWN pattern in `led.c`
6. [x] Integration: `init_battery()` and `battery_task()` in `main.c` (I2C breadcrumb, reset guard check), `battery.c` and `max17043_fuelg.c` in the firmware CMake, `led_task.c` reads `battery_level()`, HID report v2. Charger pins left for when the module is chosen (Firmware list above)
