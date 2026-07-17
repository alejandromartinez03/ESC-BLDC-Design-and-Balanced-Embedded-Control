/*
 * OpenLoopTransition.c
 *
 *  Created on: 23 oct. 2025
 *      Author: alemartinez
 */

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "PWM_HighMOSFETs.h"
#include "LowMOSFETs.h"
#include "Delay.h"

uint8_t FaseOL = 0;

// Funció de la máquina d'estats per activar una fase trapezoïdal concreta
void activatePhase(uint8_t state, uint32_t freq, float duty) {
    disablePWM_A(); disablePWM_B(); disablePWM_C();
    disableLow_A(); disableLow_B(); disableLow_C();

    switch (state) {
    case 0: enablePWM_A(freq, duty); enableLow_C(); break; // AH-CL
    case 1: enablePWM_B(freq, duty); enableLow_C(); break; // BH-CL
    case 2: enablePWM_B(freq, duty); enableLow_A(); break; // BH-AL
    case 3: enablePWM_C(freq, duty); enableLow_A(); break; // CH-AL
    case 4: enablePWM_C(freq, duty); enableLow_B(); break; // CH-BL
    case 5: enablePWM_A(freq, duty); enableLow_B(); break; // AH-BL
    }
}


// Funció principal que controla l'arrencada del motor
void rampaArrencada(void) {
    const float dutyInicial = 0.25f;
    const float dutyFinal = 0.20f;
    const float tfaseInicial = 4.00f;
    const float tfaseFinal = 1.20f;
    const int passosDuty = 100;
    int i = 0;

    float duty;
    float tfase;
    int state;

    // Aproximació constant i succesiva al duty i tfase desitjats en funció de passosDuty
    for (i = 0; i < passosDuty; i++) {
        duty = dutyInicial - ((dutyInicial - dutyFinal) * i) / passosDuty;
        tfase = tfaseInicial - ((tfaseInicial - tfaseFinal) * i) / passosDuty;

        for (state = 0; state < 6; state++) {
            activatePhase(state, 20000, duty);
            uint32_t tempsFase_us = (uint32_t)(tfase * 1000.0f);  // 1.2 * 1000 = 1200
            delayUs(tempsFase_us);
        }
    }
}

// Funció per mantenir el control en Open Loop durant un temps determinat
void maintainOpenLoop(uint32_t tfase_ms, uint32_t duracioTotal_ms, float duty) {
    int state;
    uint32_t tempsTranscorregut = 0;

    // Calcula el temps d’un cicle complet (6 fases)
    uint32_t tempsCicle = tfase_ms * 6;

    while (tempsTranscorregut < duracioTotal_ms) {
        for (state = 0; state < 6; state++) {
            activatePhase(state, 20000, duty);   // PWM 20 kHz
            uint32_t tempsFase_us = (uint32_t)(tfase_ms * 1000.0f);
            delayUs(tempsFase_us);
            FaseOL = state;
        }
        tempsTranscorregut += tempsCicle;
    }
}


