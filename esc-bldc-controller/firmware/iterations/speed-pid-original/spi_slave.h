/*
 * spi_slave.h
 *
 *  Created on: 18 mar. 2026
 *      Author: alemartinez
 *
 *  Driver SPI en mode SLAVE per la TIVA (SSI3)
 */

#ifndef SPI_SLAVE_H
#define SPI_SLAVE_H

#include <stdint.h>
#include <stdbool.h>

// Inicialitza el perifèric SPI (SSI3)
void SPI_Slave_Init(void);

// Lectura no bloquejant
bool SPI_Slave_Read(uint8_t *data);

// Lectura bloquejant
uint8_t SPI_Slave_ReadBlocking(void);

#endif
