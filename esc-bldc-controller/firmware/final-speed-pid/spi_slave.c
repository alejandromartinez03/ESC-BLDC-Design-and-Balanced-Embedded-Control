/*
 * spi_slave.c
 *
 *  Created on: 18 mar. 2026
 *      Author: alemartinez
 *
 *  SPI SLAVE utilitzant SSI3
 *
 *  Pins:
 *      PD0 → CLK
 *      PD1 → FSS (CS)
 *      PD2 → RX (MOSI del master)
 */

#include "spi_slave.h"

#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"

#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/ssi.h"


// Inicialització SPI (SSI3)
void SPI_Slave_Init(void)
{
    // Activem perifèrics
    SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI3);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_SSI3));
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD));

    // Configuració pins (IMPORTANT: mapping correcte del SSI3)
    GPIOPinConfigure(GPIO_PD0_SSI3CLK);
    GPIOPinConfigure(GPIO_PD1_SSI3FSS);
    GPIOPinConfigure(GPIO_PD2_SSI3RX);
    GPIOPinConfigure(GPIO_PD3_SSI3TX);

    GPIOPinTypeSSI(GPIO_PORTD_BASE, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_3);

    // Configuració SPI (mode 0, 8 bits, esclau)
    SSIConfigSetExpClk(SSI3_BASE, SysCtlClockGet(), SSI_FRF_MOTO_MODE_0, SSI_MODE_SLAVE, 1000000, 8);

    // Neteja FIFO
    uint32_t dummy;
    while(SSIDataGetNonBlocking(SSI3_BASE, &dummy));

    // Activem SPI
    SSIEnable(SSI3_BASE);
}


// Lectura no bloquejant
bool SPI_Slave_Read(uint8_t *data)
{
    uint32_t rx;

    if(SSIDataGetNonBlocking(SSI3_BASE, &rx))
    {
        *data = (uint8_t)rx;
        return true;
    }

    return false;
}


// Lectura bloquejant
uint8_t SPI_Slave_ReadBlocking(void)
{
    uint32_t rx;

    SSIDataGet(SSI3_BASE, &rx);

    return (uint8_t)rx;
}
