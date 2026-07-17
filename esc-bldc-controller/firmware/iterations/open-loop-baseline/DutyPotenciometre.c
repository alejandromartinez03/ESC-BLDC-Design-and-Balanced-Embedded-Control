/*
 * DutyPotenciometre.c
 *
 *  Created on: 16 dic. 2025
 *      Author: alemartinez
 */

#include <stdbool.h>
#include "inc/hw_memmap.h"
#include <stdint.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/adc.h"


//Inicialitza l'ADC per llegir el potenciòmetre
void initADC_Potenciometre(void)
{
    // Activar ADC0
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0));

    // Activar GPIOB
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    // PB5 com entrada analògica (AIN11)
    GPIOPinTypeADC(GPIO_PORTB_BASE, GPIO_PIN_5);

    // Sequencer 3, trigger per software
    ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);

    // Canal AIN11, fi de seqüència
    ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_CH11 | ADC_CTL_IE | ADC_CTL_END); //Usamos SS3 porque con 1 sample hay precisión suficiente

    // Activar sequencer
    ADCSequenceEnable(ADC0_BASE, 3);

    // Netejar possibles flags pendents
    ADCIntClear(ADC0_BASE, 3);

    // Habilitar interrupció del sequencer (necessari per ADCIntStatus)
    ADCIntEnable(ADC0_BASE, 3);
}


//Llegeix el valor ADC del potenciòmetre, Retorna: 0..4095
uint16_t llegirADC_Potenciometre(void)
{
    uint32_t valorADC;

    // Netejar flag abans de començar
    ADCIntClear(ADC0_BASE, 3);

    // Iniciar conversió
    ADCProcessorTrigger(ADC0_BASE, 3);

    // Esperar fi de conversió
    while(!ADCIntStatus(ADC0_BASE, 3, false)); //Llegim el flag habilitat al SS3

    // Netejar flag
    ADCIntClear(ADC0_BASE, 3);

    // Llegir mostra
    ADCSequenceDataGet(ADC0_BASE, 3, &valorADC);

    return (uint16_t)valorADC;
}

//Converteix ADC a duty cycle
float calcularDutyDesDeADC(uint16_t adc)
{
    const float dutyMin = 0.14f;
    const float dutyMax = 0.95f;

    // Escalat lineal 0..4095 → dutyMin..dutyMax
    return dutyMin + ((float)adc / 4095.0f) * (dutyMax - dutyMin);
}


//Llegeix el potenciòmetre i retorna el duty
float llegirDutyPotenciometre(void)
{
    return calcularDutyDesDeADC(llegirADC_Potenciometre());
}


