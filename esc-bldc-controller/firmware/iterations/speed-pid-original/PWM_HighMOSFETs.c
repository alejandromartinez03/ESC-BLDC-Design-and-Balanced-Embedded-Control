/*
 * PWM_Config.c
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/pwm.h"
#include "inc/tm4c123gh6pm.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"


// 1. Funcions d’activació de PWM amb freq i duty com a paràmetres

void enablePWM_A(uint32_t freq, float duty) {
    // El sistema està configurat amb divisor 64 → 50MHz / 64 = 780KHz
    uint32_t pwmClock = SysCtlClockGet() / 64;

    // Calcula el valor de càrrega per obtenir la freqüència desitjada (load = (freqPWMClock / freqDesitjada) - 1)
    uint32_t load = (pwmClock / freq) - 1;

    // Configura el generador 2 del mòdul PWM0 (mode de comptatge descendent i sense sincronització amb altres generadors)
    PWMGenConfigure(PWM0_BASE, PWM_GEN_2, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);

    // Estableix el període del senyal PWM (determinat pel valor de càrrega)
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_2, load);

    // Defineix l'amplada del pols (temps en alt) segons el duty desitjat (dutycycle = duty * load)
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_4, (uint32_t)(duty * load));

    // Activa la sortida física PWM4 (pin PE4)
    PWMOutputState(PWM0_BASE, PWM_OUT_4_BIT, true);

    // Activa el generador 2 per començar a generar el senyal PWM
    PWMGenEnable(PWM0_BASE, PWM_GEN_2);
}

void enablePWM_B(uint32_t freq, float duty) {
    uint32_t pwmClock = SysCtlClockGet() / 64;
    uint32_t load = (pwmClock / freq) - 1;

    PWMGenConfigure(PWM0_BASE, PWM_GEN_2, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_2, load);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_5, (uint32_t)(duty * load));
    PWMOutputState(PWM0_BASE, PWM_OUT_5_BIT, true);
    PWMGenEnable(PWM0_BASE, PWM_GEN_2);
}

void enablePWM_C(uint32_t freq, float duty) {
    uint32_t pwmClock = SysCtlClockGet() / 64;
    uint32_t load = (pwmClock / freq) - 1;

    PWMGenConfigure(PWM0_BASE, PWM_GEN_1, PWM_GEN_MODE_DOWN | PWM_GEN_MODE_NO_SYNC);
    PWMGenPeriodSet(PWM0_BASE, PWM_GEN_1, load);
    PWMPulseWidthSet(PWM0_BASE, PWM_OUT_2, (uint32_t)(duty * load));
    PWMOutputState(PWM0_BASE, PWM_OUT_2_BIT, true);
    PWMGenEnable(PWM0_BASE, PWM_GEN_1);
}



// 2. Funcions de desactivació de cada PWM individual

void disablePWM_A(void) {
    PWMOutputState(PWM0_BASE, PWM_OUT_4_BIT, false);
}

void disablePWM_B(void) {
    PWMOutputState(PWM0_BASE, PWM_OUT_5_BIT, false);
}

void disablePWM_C(void) {
    PWMOutputState(PWM0_BASE, PWM_OUT_2_BIT, false);
}


