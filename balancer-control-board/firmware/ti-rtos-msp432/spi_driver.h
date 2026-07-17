/*
 * spi_driver.h
 *
 *  Created on: 14 mar. 2026
 *      Author: alemartinez
 */

#ifndef SPI_DRIVER_H
#define SPI_DRIVER_H

#include <stdint.h>
#include <stdbool.h>

void SPI_driverInit(void);

bool SPI_sendByte(uint8_t data);

bool SPI_sendSpeed(uint8_t left, uint8_t right);

#endif
