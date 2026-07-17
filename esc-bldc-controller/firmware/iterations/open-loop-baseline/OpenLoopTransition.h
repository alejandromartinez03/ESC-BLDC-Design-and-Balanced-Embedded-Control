/*
 * OpenLoopTransition.h
 *
 *  Created on: 23 oct. 2025
 *      Author: alemartinez
 */

#ifndef OPENLOOPTRANSITION_H_
#define OPENLOOPTRANSITION_H_

#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "PWM_HighMOSFETs.h"
#include "LowMOSFETs.h"
#include "Delay.h"

extern uint8_t FaseOL;

// Activació de la combinació de fases
void activatePhase(uint8_t state, uint32_t freq, float duty);

// Simulació de la transició cap a closed-loop
void transitionToClosedLoop(void);

// Executació la rampa d’arrencada en open-loop
void rampaArrencada(void);

// Funcionament del motor en open loop
void maintainOpenLoop(uint32_t tfase_ms, uint32_t duracioTotal_ms, float duty);

#endif /* OPENLOOPTRANSITION_H_ */
