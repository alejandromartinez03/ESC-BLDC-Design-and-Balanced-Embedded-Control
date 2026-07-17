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

