/*
 * Delay.c
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */


#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pwm.h"
#include "driverlib/pin_map.h"
#include "driverlib/timer.h"
#include "Init_Periferics.h"


void delayUs(uint32_t us)
{
    uint32_t freq = SysCtlClockGet();       // 50 MHz
    uint32_t ticks = (freq / 1000000) * us; // ex: 50 * us

    TimerLoadSet(TIMER3_BASE, TIMER_A, ticks - 1);
    TimerEnable(TIMER3_BASE, TIMER_A);

    while(!(TimerIntStatus(TIMER3_BASE, false) & TIMER_TIMA_TIMEOUT));
    TimerIntClear(TIMER3_BASE, TIMER_TIMA_TIMEOUT);
}

void delayMs(uint32_t ms){

    uint32_t freq = SysCtlClockGet();
    uint32_t ticks = (freq / 1000) * ms - 1;

    TimerLoadSet(TIMER3_BASE, TIMER_A, ticks);
    TimerEnable(TIMER3_BASE, TIMER_A);

    while(!(TimerIntStatus(TIMER3_BASE, false) & TIMER_TIMA_TIMEOUT));
    TimerIntClear(TIMER3_BASE, TIMER_TIMA_TIMEOUT);
}
