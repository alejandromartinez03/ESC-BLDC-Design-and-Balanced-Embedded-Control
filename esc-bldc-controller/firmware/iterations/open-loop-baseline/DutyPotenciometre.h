/*
 * DutyPotenciometre.h
 *
 *  Created on: 16 dic. 2025
 *      Author: alemartinez
 */

#ifndef DUTYPOTENCIOMETRE_H_
#define DUTYPOTENCIOMETRE_H_

void initADC_Potenciometre(void);

uint16_t llegirADC_Potenciometre(void);

float calcularDutyDesDeADC(uint16_t adc);

float llegirDutyPotenciometre(void);

#endif /* DUTYPOTENCIOMETRE_H_ */
