/*
 * Delay.h
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */

#ifndef DELAY_H_
#define DELAY_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pwm.h"
#include "driverlib/pin_map.h"


void delayMs(uint32_t ms);
void delayUs(uint32_t us);
void delayMs_Timer(uint32_t ms);


#endif /* DELAY_H_ */
