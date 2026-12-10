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
- [ ] Wire ALRT to a free GPIO with a 3.3V pull-up
- [ ] Wire charger CHRG/STDBY to two GPIOs with pull-ups
- [ ] Power the STM32 from an always-on 3.3V supply off the battery, not from the Pi

## Firmware
- [ ] Add `max17043.c/.h` and set the `FG_ALRT_*` defines to your pin
- [ ] Read the VERSION register to confirm I2C works
- [ ] Check that `fg_read_mv` matches a multimeter reading at the cell
- [ ] Replace the loop-count timeout with SysTick
- [ ] Smooth the SOC value (moving average)
- [ ] Add the voltage cutoff (under 3.3V for 5 s → shut down)
- [ ] Read the charging state from the charger pins
- [ ] Set up USB as a composite device: HID gamepad plus CDC or a vendor report for battery data

## Pi side
- [ ] Write a daemon that reads battery data and shutdown requests over USB
- [ ] Enable the `gpio-poweroff` overlay so the Pi signals when shutdown is done
- [ ] Make the STM32 disable the boost converter after the Pi signals it's done

## Testing
- [ ] Discharge fully under a real Pi 4 load and log SOC against voltage
- [ ] Check how much SOC jumps when the charger is plugged in or unplugged
- [ ] Test low-battery shutdown from start to finish
- [ ] Unplug the battery and plug it back in, and check the driver recovers (`FG_NACK`)
