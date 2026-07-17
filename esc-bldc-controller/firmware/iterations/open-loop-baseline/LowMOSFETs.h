/*
 * LowMOSFETs.h
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */

#ifndef LOWMOSFETS_H_
#define LOWMOSFETS_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

// Inicialització dels GPIOs per PA4, PE0, PB2

void configLowMOSFETs(void);

// Funcions d’activació i desactivació del LowMOS A
void enableLow_A(void);
void disableLow_A(void);

// Funcions d’activació i desactivació del LowMOS B
void enableLow_B(void);
void disableLow_B(void);

// Funcions d’activació i desactivació del LowMOS C
void enableLow_C(void);
void disableLow_C(void);



#endif /* LOWMOSFETS_H_ */
