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

#include "spi_slave.h"


// ==============================
// Secuencia closed loop
// ==============================
uint8_t flagCambioFase = 0;
uint8_t faseActual = 0;
uint32_t tiempoTimerAnterior = 0;
volatile bool modePar = false;

const uint32_t pinesZeroCrossing[6] = {
    GPIO_PIN_6,
    GPIO_PIN_5,
    GPIO_PIN_4,
    GPIO_PIN_6,
    GPIO_PIN_5,
    GPIO_PIN_4
};

const uint32_t flancosZeroCrossing[6] = {
    GPIO_RISING_EDGE,
    GPIO_FALLING_EDGE,
    GPIO_RISING_EDGE,
    GPIO_FALLING_EDGE,
    GPIO_RISING_EDGE,
    GPIO_FALLING_EDGE
};

// ==============================
// Control PID
// ==============================
float dutyControlPID = 0.20f;
float kpPID = 0.00080f;
float kiPID = 0.0f;
float kdPID = 0.0f;
float errorIntegral = 0.0f;
float limiteErrorIntegral = 3.0f;
float errorAnteriorPID = 0.0f;
float derivadaErrorFiltrada = 0.0f;
float alphaFiltroDerivada = 0.2f;
float incrementoMaximoDutyPID = 0.50f;

uint32_t contadorZeroCrossings = 0;

// Variables de debug para observar el lazo de velocidad desde CCS.
float debugTiempoVueltaMedidoUs = 0.0f;
float debugTiempoVueltaConsignaUs = 0.0f;
float debugErrorVelocidad = 0.0f;
float debugDutyCalculadoPID = 0.0f;
float debugDutyLimitadoPID = 0.0f;
float debugIncrementoDuty = 0.0f;

// ==============================
// Consigna de velocidad
// ==============================
uint32_t sumaPeriodosZeroCrossing = 0;
uint32_t consignaTicksRapida = 50 * 50;
uint32_t consignaTicksLenta  = 2000 * 50;
uint32_t tiempoVueltaConsignaTicks = 0;
uint8_t consignaSpiMinima = 0;
uint8_t consignaSpiMaxima = 75;
float tiempoVueltaMinimoUs = 1450.0f;
float tiempoVueltaMaximoUs = 3800.0f;

uint8_t consignaSpi = 60;


// ISR de GPIO: solo marca que se ha detectado un zero crossing.
void GPIOCIntHandler(void) {
    GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
    flagCambioFase = 1;
}


int main(void) {

    // Inicializacion de perifericos del motor.
    initPeriferics();
    initADC_Potenciometre();

    // El control de velocidad llega por SPI desde la placa de la IMU.
    SPI_Slave_Init();

    uint32_t frecuenciaSistema = SysCtlClockGet();
    (void)frecuenciaSistema;

    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
    delayMs(2000);
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, 0);

    // Arranque en open loop antes de pasar a la conmutacion por zero crossing.
    rampaArrencada();
    maintainOpenLoop(1.20f, 1000, 0.25f);

    faseActual = (FaseOL + 1) % 6;
    dutyControlPID = 0.25f;
    activatePhase(faseActual, 20000, dutyControlPID);

    configClosedLoopInterrupts();

    GPIOIntTypeSet(GPIO_PORTC_BASE, pinesZeroCrossing[faseActual], flancosZeroCrossing[faseActual]);
    GPIOIntEnable(GPIO_PORTC_BASE, pinesZeroCrossing[faseActual]);
    IntMasterEnable();

    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_1, GPIO_PIN_1);
    GPIOPinWrite(GPIO_PORTF_BASE, GPIO_PIN_3, 0);

    flagCambioFase = 0;

    initTimerRetard();

    while (1) {

        gestionarCanviMode();

        // Lectura SPI: sustituye la consigna que antes venia del potenciometro.
        uint32_t datoSpiRecibido;
        uint32_t lecturasSpi = 0;

        while(SSIDataGetNonBlocking(SSI3_BASE, &datoSpiRecibido))
        {
            consignaSpi = (uint8_t)datoSpiRecibido;
            lecturasSpi++;

            if(lecturasSpi > 4) break;
        }

        if (flagCambioFase == 1) {

            contadorZeroCrossings++;

            uint32_t tiempoTimerActual = TimerValueGet(TIMER1_BASE, TIMER_A);
            uint32_t deltaTimer;

            if (tiempoTimerActual < tiempoTimerAnterior) {
                deltaTimer = (0xFFFFFFFF - tiempoTimerAnterior) + tiempoTimerActual;
            } else {
                deltaTimer = tiempoTimerActual - tiempoTimerAnterior;
            }
            tiempoTimerAnterior = tiempoTimerActual;

            sumaPeriodosZeroCrossing += deltaTimer;

            uint32_t retardo30GradosTicks = deltaTimer / 2;
            uint32_t retardo30GradosUs    = retardo30GradosTicks / 50;

            if (modePar) {
                delayUs(retardo30GradosUs);
            }

            if (contadorZeroCrossings >= 6) {
                contadorZeroCrossings = 0;

                float tiempoVueltaMedidoUs = (float)(sumaPeriodosZeroCrossing / 50);
                sumaPeriodosZeroCrossing = 0;

                /* -------------------------------------------------- */
                /* ABANS: CONTROL PER POTENCIÒMETRE                  */
                /* -------------------------------------------------- */
                /*
                uint32_t adc = llegirADC_Potenciometre();
                float pot = (float)adc / 4095.0f;
                 */

                /* -------------------------------------------------- */
                /* ARA: CONTROL PER SPI                              */
                /* consignaSpi - [0,255]                             */
                /* -------------------------------------------------- */

                uint8_t consignaSpiLimitada = consignaSpi;
                if (consignaSpiLimitada < consignaSpiMinima) {
                    consignaSpiLimitada = consignaSpiMinima;
                }

                if (consignaSpiLimitada > consignaSpiMaxima) {
                    consignaSpiLimitada = consignaSpiMaxima;
                }

                float consignaNormalizada = (float)(consignaSpiLimitada - consignaSpiMinima) /
                        (float)(consignaSpiMaxima - consignaSpiMinima);

                float tiempoVueltaConsignaUs = tiempoVueltaMaximoUs -
                        (consignaNormalizada * (tiempoVueltaMaximoUs - tiempoVueltaMinimoUs));

                tiempoVueltaConsignaTicks = (uint32_t)(tiempoVueltaConsignaUs * 50.0f);

                float error = tiempoVueltaMedidoUs - tiempoVueltaConsignaUs;
                float Ts = 0.002f;

                debugTiempoVueltaMedidoUs = tiempoVueltaMedidoUs;
                debugTiempoVueltaConsignaUs = tiempoVueltaConsignaUs;
                debugErrorVelocidad = error;

                float derivadaError = (error - errorAnteriorPID) / Ts;
                derivadaErrorFiltrada = alphaFiltroDerivada * derivadaError +
                        (1.0f - alphaFiltroDerivada) * derivadaErrorFiltrada;
                errorAnteriorPID = error;

                if (fabsf(error) < 5000.0f) {
                    errorIntegral += error * Ts;
                    if (errorIntegral >  limiteErrorIntegral) errorIntegral =  limiteErrorIntegral;
                    if (errorIntegral < -limiteErrorIntegral) errorIntegral = -limiteErrorIntegral;
                }

                float dutyCalculadoPID = kpPID * error + kiPID * errorIntegral +
                        kdPID * derivadaErrorFiltrada;
                debugDutyCalculadoPID = dutyCalculadoPID;

                float dutyMaximo = 0.60f;
                if (dutyCalculadoPID > dutyMaximo) dutyCalculadoPID = dutyMaximo;
                if (dutyCalculadoPID < 0.14f) dutyCalculadoPID = 0.14f;
                debugDutyLimitadoPID = dutyCalculadoPID;

                float incrementoDuty = dutyCalculadoPID - dutyControlPID;

                if (incrementoDuty > incrementoMaximoDutyPID) {
                    incrementoDuty = incrementoMaximoDutyPID;
                }

                if (incrementoDuty < -incrementoMaximoDutyPID) {
                    incrementoDuty = -incrementoMaximoDutyPID;
                }

                debugIncrementoDuty = incrementoDuty;
                dutyControlPID += incrementoDuty;
            }

            faseActual = (faseActual + 1) % 6;
            activatePhase(faseActual, 20000, dutyControlPID);

            GPIOIntDisable(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);
            GPIOIntClear(GPIO_PORTC_BASE, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6);

            GPIOIntTypeSet(GPIO_PORTC_BASE, pinesZeroCrossing[faseActual], flancosZeroCrossing[faseActual]);
            GPIOIntEnable(GPIO_PORTC_BASE, pinesZeroCrossing[faseActual]);

            flagCambioFase = 0;
        }
    }
}
