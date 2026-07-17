/*
 * Init_Periferics.h
 *
 *  Created on: 11 dic. 2025
 *      Author: alemartinez
 */

#ifndef INIT_PERIFERICS_H_
#define INIT_PERIFERICS_H_

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "inc/hw_memmap.h"
#include "driverlib/pin_map.h"
#include "PWM_HighMOSFETs.h"
#include "LowMOSFETs.h"
#include "driverlib/interrupt.h"
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_gpio.h"
#include "OpenLoopTransition.h"
#include "driverlib/timer.h"

void initTimerRetard(void);

void configClosedLoopInterrupts(void);

void initPeriferics(void);

void gestionarCanviMode(void);



#endif /* INIT_PERIFERICS_H_ */
