/*
 * Init_Periferics.c
 *
 *  Created on: 11 dic. 2025
 *      Author: alemartinez
 */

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
#include "driverlib/uart.h"
#include "utils/uartstdio.h"

void configClosedLoopInterrupts(void)
{
    // Activem el port C
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOC));

    // PC4, PC5 i PC6 com a entrades (BEMF)
    GPIOPinTypeGPIOInput(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

    // Desactivem totes les interrupcions de GPIOC
    GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

    // Netegem possibles flags pendents
    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

    // Habilitem la interrupció al NVIC (però no als pins)
    IntEnable(INT_GPIOC);
}

void initTimerRetard(void) {
    // TIMER1 comptador lliure per mesurar temps entre zero crossings i aplicar retard 30º
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER1);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER1));
    TimerDisable(TIMER1_BASE, TIMER_A);
    TimerConfigure(TIMER1_BASE, TIMER_CFG_PERIODIC_UP);  //Comptador ascendent
    TimerLoadSet(TIMER1_BASE, TIMER_A, 0xFFFFFFFF);
    TimerEnable(TIMER1_BASE, TIMER_A);
}

void initPeriferics(void) {

    // Configuració del Rellotge del Sistema a 50 MHz
    SysCtlClockSet(SYSCTL_SYSDIV_4 | SYSCTL_USE_PLL |
                   SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);

    // Configuració PWM i GPIOs MOSFETs high
    SysCtlPeripheralEnable(SYSCTL_PERIPH_PWM0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_PWM0));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    SysCtlPWMClockSet(SYSCTL_PWMDIV_64); // Rellotge PWM a 50 MHz / 64 (menys load necessari, més precisió)

    GPIOPinConfigure(GPIO_PE4_M0PWM4);  // PE4 → PWM4 (Driver A)
    GPIOPinConfigure(GPIO_PE5_M0PWM5);  // PE5 → PWM5 (Driver B)
    GPIOPinConfigure(GPIO_PB4_M0PWM2);  // PB4 → PWM2 (Driver C)

    GPIOPinTypePWM(GPIO_PORTE_BASE, GPIO_PIN_4 | GPIO_PIN_5);
    GPIOPinTypePWM(GPIO_PORTB_BASE, GPIO_PIN_4);

    // Configuració dels GPIOs per als MOSFETs low
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOA));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE));
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOB));

    GPIOPinTypeGPIOOutput(GPIO_PORTA_BASE, GPIO_PIN_4);  // PA4 → Driver A
    GPIOPinTypeGPIOOutput(GPIO_PORTE_BASE, GPIO_PIN_0);  // PE0 → Driver B
    GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, GPIO_PIN_2);  // PB2 → Driver C

    // Configuració GPIO per al botó i LEDs (PORTF)
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF));

    // Pins: PF1 = LED vermell, PF3 = LED verd, PF4 = botó
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1 | GPIO_PIN_3);
    GPIOPinTypeGPIOInput(GPIO_PORTF_BASE, GPIO_PIN_4);
    GPIOPadConfigSet(GPIO_PORTF_BASE, GPIO_PIN_4, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);

    // Inicialització de TIMER0
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER0));
    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    uint32_t periode_timer0 = SysCtlClockGet();  // 1 segon
    TimerLoadSet(TIMER0_BASE, TIMER_A, periode_timer0 - 1);
    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    IntEnable(INT_TIMER0A);

    // TIMER3 per delays de microsegons i milisegons
    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER3);
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_TIMER3));
    TimerDisable(TIMER3_BASE, TIMER_A);
    TimerConfigure(TIMER3_BASE, TIMER_CFG_ONE_SHOT);  // 32 bits per evitar overflow, només Timer A

    // Configuració UART pel debug
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 115200, (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE));
    UARTStdioConfig(0, 115200, SysCtlClockGet());
}

// Funció de gestió del canvi dinàmic de mode de funcionament
extern volatile bool modePar;
void gestionarCanviMode(void) {
    static bool botoAnterior = true;

    bool botoActual = GPIOPinRead(GPIO_PORTF_BASE, GPIO_PIN_4) != 0; // 1 = no premut, 0 = premut

    if (botoAnterior && !botoActual) { // Flanc de baixada = s’ha premut
        modePar = !modePar; // Canvi de mode

        if (modePar) {
            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3); // LED verd ON
            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);          // LED vermell OFF
        } else {
            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1); // LED vermell ON
            GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, 0);          // LED verd OFF
        }
    }

    botoAnterior = botoActual;
}
