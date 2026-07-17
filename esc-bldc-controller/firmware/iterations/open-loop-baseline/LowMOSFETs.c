/*
 * LowMOSFETs.c
 *
 *  Created on: 22 oct. 2025
 *      Author: alemartinez
 */

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"

// ──────────────────────────────────────────────
// Funció d'inicialització dels pins GPIO
// per controlar els MOSFETs low-side
// ──────────────────────────────────────────────
void configLowMOSFETs(void) {
    // Activa els perifèrics GPIO necessaris
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);  // Per controlar PA4 (Driver A)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);  // Per controlar PE0 (Driver B)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);  // Per controlar PB2 (Driver C)

    // Assegura que els perifèrics estan completament activats abans de continuar
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    // Configura els pins PA4, PE0 i PB2 com a sortides digitals
    GPIOPinTypeGPIOOutput(GPIO_PORTA_BASE, GPIO_PIN_4);  // Sortida per Driver A
    GPIOPinTypeGPIOOutput(GPIO_PORTE_BASE, GPIO_PIN_0);  // Sortida per Driver B
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, GPIO_PIN_2);  // Sortida per Driver C
}

// ──────────────────────────────────────
// FUNCIONS PER CONTROLAR LA FASE A (PA4)
// ──────────────────────────────────────

// Envia un nivell ALT (3.3V) al pin PA4 → activa el MOSFET low de la fase A
void enableLow_A(void) {
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_4, GPIO_PIN_4);
}

// Envia un nivell BAIX (0V) al pin PA4 → desactiva el MOSFET low de la fase A
void disableLow_A(void) {
    GPIOPinWrite(GPIO_PORTA_BASE, GPIO_PIN_4, 0x00);
}

// ──────────────────────────────────────
// FUNCIONS PER CONTROLAR LA FASE B (PE0)
// ──────────────────────────────────────

// Activa el MOSFET low de la fase B (nivell alt a PE0)
void enableLow_B(void) {
    GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_0, GPIO_PIN_0);
}

// Desactiva el MOSFET low de la fase B (nivell baix a PE0)
void disableLow_B(void) {
    GPIOPinWrite(GPIO_PORTE_BASE, GPIO_PIN_0, 0x00);
}

// ──────────────────────────────────────
// FUNCIONS PER CONTROLAR LA FASE C (PB2)
// ──────────────────────────────────────

// Activa el MOSFET low de la fase C (nivell alt a PB2)
void enableLow_C(void) {
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_2, GPIO_PIN_2);
}

// Desactiva el MOSFET low de la fase C (nivell baix a PB2)
void disableLow_C(void) {
    GPIOPinWrite(GPIO_PORTB_BASE, GPIO_PIN_2, 0x00);
}

