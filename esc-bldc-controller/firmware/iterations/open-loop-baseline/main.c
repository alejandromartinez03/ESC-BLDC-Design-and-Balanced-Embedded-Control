#include <stdint.h>
#include <stdbool.h>
#include "PWM_HighMOSFETs.h"
#include "inc/hw_memmap.h"
#include "driverlib/debug.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/pin_map.h"
#include "driverlib/pwm.h"
#include "Delay.h"
#include "LowMOSFETs.h"
#include "OpenLoopTransition.h"
#include "driverlib/interrupt.h"
#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_gpio.h"
#include "driverlib/timer.h"
#include "Init_Periferics.h"
#include "DutyPotenciometre.h"

uint8_t canviFase = 0;                  // Flag d'interrupció
uint8_t estatFase = 0;
uint32_t tempsAnterior = 0;

// Definició de les variables per la seqüència Closed Loop
const uint32_t fasesGPIO[6] = {
                               GPIO_PIN_6,  // estatFase 0 → B (PC6)
                               GPIO_PIN_5,  // estatFase 1 → A (PC5)
                               GPIO_PIN_4,  // estatFase 2 → C (PC4)
                               GPIO_PIN_6,  // estatFase 3 → B (PC6)
                               GPIO_PIN_5,  // estatFase 4 → A (PC5)
                               GPIO_PIN_4   // estatFase 5 → C (PC4)
};

const uint32_t flancGPIO[6] = {
                               GPIO_RISING_EDGE,  // estat 1 → A puja
                               GPIO_FALLING_EDGE, // estat 2 → C cau
                               GPIO_RISING_EDGE,  // estat 3 → B puja
                               GPIO_FALLING_EDGE, // estat 4 → A cau
                               GPIO_RISING_EDGE,  // estat 5 → C puja
                               GPIO_FALLING_EDGE, // estat 0 → B cau
};

/*const uint32_t flancGPIO[6] = {
                               GPIO_FALLING_EDGE, // estat 0 → B cau
                               GPIO_RISING_EDGE,  // estat 1 → A puja
                               GPIO_FALLING_EDGE, // estat 2 → C cau
                               GPIO_RISING_EDGE,  // estat 3 → B puja
                               GPIO_FALLING_EDGE, // estat 4 → A cau
                               GPIO_RISING_EDGE,   // estat 5 → C puja
};*/


// ISR de GPIO on només indiquem que hi ha zero crossing
void GPIOCIntHandler(void) {
    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
    canviFase = 1;  // Marquem que cal fer un canvi de fase
}


int main(void) {
    // Configuració de perifèrics per control del motor
    initPeriferics();
    initADC_Potenciometre();

    // Comprovació de la freqüència del sistema
    uint32_t freq1 = SysCtlClockGet();

    // Indicació d'encesa del sistema
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOF);
    while (!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOF));
    GPIOPinTypeGPIOOutput(GPIO_PORTF_BASE, GPIO_PIN_1);
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
    delayMs(2000);
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);

    // OPEN-LOOP: rampa + manteniment
    rampaArrencada();
    maintainOpenLoop(1.20f, 1000, 0.20f);  // (ms per fase, duració total en ms)

    // Preparem CL guardant la variable per la sincronització
    estatFase = FaseOL;
    activatePhase(estatFase, 20000, 0.20f);

    // Configuració d'interrupcions per closed-loop
    configClosedLoopInterrupts();

    // Configurem la interrupció del zero crossing correcte
    GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

    GPIOIntTypeSet(GPIO_PORTC_BASE, fasesGPIO[estatFase], flancGPIO[estatFase]);

    GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[estatFase]);
    IntMasterEnable();

    canviFase = 0;

    initTimerRetard();

    // Bucle principal gestionat per flag d'interrupció
    while (1) {
        if (canviFase == 1) {
            // Llegim temps actual del timer
            uint32_t tempsActual = TimerValueGet(TIMER1_BASE, TIMER_A);
            uint32_t deltaTemps;

            // Càlcul de diferència (considera possible overflow)
            if (tempsActual < tempsAnterior) {
                deltaTemps = (0xFFFFFFFF - tempsAnterior) + tempsActual;
            } else {
                deltaTemps = tempsActual - tempsAnterior;
            }
            tempsAnterior = tempsActual;

            // Càlcul del retard per 30° = 1/2 de 60°
            uint32_t retard30Graus = (deltaTemps / 2) / 50; // 50 MHz → us

            // Bloquegem IRQs BEMF durant el retard
            GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

            // Aplicar retard
            //delayUs(retard30Graus);

            // Actualitza la fase i activa la nova
            float dutyPot = llegirDutyPotenciometre(); //Llegim el duty del potenciometre
            estatFase = (estatFase + 1) % 6;
            activatePhase(estatFase, 20000, 0.20f);

            // Actualitza les interrupcions actives (només la que toca)
            GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6); // Desactivem totes les interrupcions
            GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[(estatFase + 1) % 6]);        // Activa la següent esperada
            GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
            //GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[(estatFase + 1) % 6]);        // Activa la següent esperada

            GPIOIntTypeSet(GPIO_PORTC_BASE, fasesGPIO[estatFase], flancGPIO[estatFase]);

            GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[estatFase]);

            canviFase = 0; // S'actualitza la flag d'interrupció

        }
    }
}
