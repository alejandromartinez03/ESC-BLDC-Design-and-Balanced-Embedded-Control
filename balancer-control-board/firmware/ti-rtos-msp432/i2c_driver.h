#ifndef I2C_DRIVER_H
#define I2C_DRIVER_H

#include <stdint.h>
#include <stdbool.h>

void I2C_driverInit(void);

bool I2C_writeRegister(uint8_t reg, uint8_t value);

bool I2C_readBytes(uint8_t reg, uint8_t *buffer, uint8_t length);

#endif
