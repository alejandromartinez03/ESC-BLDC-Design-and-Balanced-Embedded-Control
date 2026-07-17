#include <stdint.h>
#include <stdbool.h>
#include <math.h>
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
#include "driverlib/uart.h"
#include "utils/uartstdio.h"
#include "driverlib/ssi.h"

/* SPI */
#include "spi_slave.h"


// Variables per la seqüència Closed Loop
uint8_t canviFase = 0;
uint8_t estatFase = 0;
uint32_t tempsAnterior = 0;
volatile bool modePar = true;

const uint32_t fasesGPIO[6] = {
                               GPIO_PIN_6,
                               GPIO_PIN_5,
                               GPIO_PIN_4,
                               GPIO_PIN_6,
                               GPIO_PIN_5,
                               GPIO_PIN_4
};

const uint32_t flancGPIO[6] = {
                               GPIO_RISING_EDGE,
                               GPIO_FALLING_EDGE,
                               GPIO_RISING_EDGE,
                               GPIO_FALLING_EDGE,
                               GPIO_RISING_EDGE,
                               GPIO_FALLING_EDGE
};

// Variables pel control PID
float dutyPID = 0.14f;
float Kp = 0.0012f;
float Ki = 0.0003f;
float Kd = 0.0000005f;
float errorI = 0.0f;
float errorIMax = 3.0f;
float tempsErrorPrev = 0.0f;
float dErrorFilt = 0.0f;
float alphaDerivada = 0.2f;

uint32_t contadorZC = 0;

// Control de velocitat / temps
uint32_t sumaDeltaTemps = 0;
uint32_t consignaTicks_Rapida = 50 * 50;
uint32_t consignaTicks_Lenta  = 2000 * 50;
uint32_t tempsVoltaConsigna = 0;


/* NOVA VARIABLE: valor rebut per SPI */
uint8_t spi_value = 60;


// ISR de GPIO on només indiquem que hi ha zero crossing
void GPIOCIntHandler(void) {
    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
    canviFase = 1;
}


int main(void) {

    // Configuració de perifèrics per control del motor
    initPeriferics();
    initADC_Potenciometre();

    /* Inicialització SPI (ARA EL CONTROL VE PER SPI) */
    SPI_Slave_Init();

    uint32_t freq1 = SysCtlClockGet();
    (void)freq1;

    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
    delayMs(2000);
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);

    rampaArrencada();
    maintainOpenLoop(1.20f, 1000, 0.20f);

    estatFase = FaseOL;
    activatePhase(estatFase, 20000, 0.20f);

    configClosedLoopInterrupts();

    GPIOIntTypeSet(GPIO_PORTC_BASE, fasesGPIO[estatFase], flancGPIO[estatFase]);
    GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[estatFase]);
    IntMasterEnable();

    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, GPIO_PIN_3);

    canviFase = 0;

    initTimerRetard();

    while (1) {

        gestionarCanviMode();

        /* LECTURA SPI (ARA SUBSTITUEIX EL POTENCIÒMETRE) */
        uint32_t data;
        uint32_t count1 = 0;

        while(SSIDataGetNonBlocking(SSI3_BASE, &data))
        {
            spi_value = (uint8_t)data;
            count1++;

            if(count1 > 4) break;   // limitar lectura
        }

        if (canviFase == 1) {

            contadorZC++;

            uint32_t tempsActual = TimerValueGet(TIMER1_BASE, TIMER_A);
            uint32_t deltaTemps;

            if (tempsActual < tempsAnterior) {
                deltaTemps = (0xFFFFFFFF - tempsAnterior) + tempsActual;
            } else {
                deltaTemps = tempsActual - tempsAnterior;
            }
            tempsAnterior = tempsActual;

            sumaDeltaTemps += deltaTemps;

            uint32_t retard30Graus_ticks = deltaTemps / 2;
            uint32_t retard30Graus_us    = retard30Graus_ticks / 50;

            if (modePar) {
                delayUs(retard30Graus_us);
            }

            if (contadorZC >= 6) {
                contadorZC = 0;

                float tempsVoltaMesurat_us = (float)(sumaDeltaTemps / 50);
                sumaDeltaTemps = 0;

                /* -------------------------------------------------- */
                /* ABANS: CONTROL PER POTENCIÒMETRE                  */
                /* -------------------------------------------------- */
                /*
                uint32_t adc = llegirADC_Potenciometre();
                float pot = (float)adc / 4095.0f;
                 */

                /* -------------------------------------------------- */
                /* ARA: CONTROL PER SPI                              */
                /* spi_value - [0,255]                               */
                /* -------------------------------------------------- */

                float pot = (float)spi_value / 255.0f;

                tempsVoltaConsigna = consignaTicks_Lenta -
                        (uint32_t)(pot * (consignaTicks_Lenta - consignaTicks_Rapida));

                float tempsVoltaConsigna_us = (float)(tempsVoltaConsigna / 50);

                float error = tempsVoltaMesurat_us - tempsVoltaConsigna_us;
                float Ts = 0.002f;

                float dError = (error - tempsErrorPrev) / Ts;
                dErrorFilt = alphaDerivada * dError + (1.0f - alphaDerivada) * dErrorFilt;
                tempsErrorPrev = error;

                if (fabsf(error) < 5000.0f) {
                    errorI += error * Ts;
                    if (errorI >  errorIMax) errorI =  errorIMax;
                    if (errorI < -errorIMax) errorI = -errorIMax;
                }

                float dutyPID_calc = Kp * error + Ki * errorI + Kd * dErrorFilt;

                float dutyMax = modePar ? 0.85f : 0.95f;
                if (dutyPID_calc > dutyMax) dutyPID_calc = dutyMax;
                if (dutyPID_calc < 0.14f) dutyPID_calc = 0.14f;

                dutyPID = dutyPID_calc;
            }

            estatFase = (estatFase + 1) % 6;
            activatePhase(estatFase, 20000, dutyPID);

            GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
            GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

            GPIOIntTypeSet(GPIO_PORTC_BASE, fasesGPIO[estatFase], flancGPIO[estatFase]);
            GPIOIntEnable(GPIO_PORTC_BASE, fasesGPIO[estatFase]);

            canviFase = 0;
        }
    }
}
