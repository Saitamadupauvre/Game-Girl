
#ifndef I2C_H
    #define I2C_H

#include "fault.h"

#include <stdint.h>

typedef enum {
    I2C_OK,
    I2C_NACK,       // No device at that address, or it refused a byte
    I2C_TIMEOUT,    // Bus stuck: device holding SDA, or a missing pull-up
    I2C_BUS_ERROR,  // Misplaced START/STOP seen on the bus
} i2c_status_t;

// After init_GPIO() and init_timer(). Calling it again resets the peripheral and recovers a stuck bus.
fault_t init_i2c(void);    // I2C1 on PB8/PB9 at 100 kHz

i2c_status_t i2c_write(const uint8_t saddr, const uint8_t *data_buffer, uint8_t data_len);
i2c_status_t i2c_read_reg(const uint8_t saddr, uint8_t reg, uint8_t *read_buffer, uint8_t read_len);

#endif
