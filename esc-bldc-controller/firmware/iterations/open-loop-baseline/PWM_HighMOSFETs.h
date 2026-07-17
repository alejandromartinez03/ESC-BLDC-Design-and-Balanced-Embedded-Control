/*
 * PWM_Config.h
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */

#ifndef PWM_HIGHMOSFETS_H_
#define PWM_HIGHMOSFETS_H_

#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pwm.h"
#include "driverlib/pin_map.h"


// Inicialització del mòdul PWM i els GPIOs per PE4, PE5, PB4

void configPWM_GPIO(void);


// Funcions d’activació de PWM amb freq i duty com a paràmetres

void enablePWM_A(uint32_t freq, float duty);

void enablePWM_B(uint32_t freq, float duty);

void enablePWM_C(uint32_t freq, float duty);


// Funcions de desactivació de cada PWM individual

void disablePWM_A(void);

void disablePWM_B(void);

void disablePWM_C(void);




#endif /* PWM_HIGHMOSFETS_H_ */
