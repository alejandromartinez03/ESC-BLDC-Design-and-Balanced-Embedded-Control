#include <ti/drivers/SPI.h>
#include <ti/drivers/GPIO.h>
#include <xdc/runtime/System.h>
#include <ti/sysbios/knl/Task.h>

#include "ti_drivers_config.h"
#include "spi_driver.h"

#define SPI_BITRATE_HZ 3000000U

static SPI_Handle spi;
static uint8_t txBuf[1];

void SPI_driverInit(void)
{
    SPI_Params params;

    SPI_Params_init(&params);
    params.transferMode = SPI_MODE_BLOCKING;
    params.bitRate = SPI_BITRATE_HZ;

    spi = SPI_open(CONFIG_SPI_0, &params);

    if (spi == NULL)
    {
        System_printf("ERROR: SPI_open failed\n");
        System_flush();
        while(1);
    }

    GPIO_write(ESC_LEFT_CS, 1);

    System_printf("SPI init OK\n");
    System_flush();
}

bool SPI_sendByte(uint8_t data)
{
    SPI_Transaction transaction;

    txBuf[0] = data;

    transaction.count  = 1;
    transaction.txBuf  = (void *)txBuf;
    transaction.rxBuf  = NULL;        /* Master TX Only */

    Task_sleep(1);

    GPIO_write(ESC_LEFT_CS, 0);

    bool success = SPI_transfer(spi, &transaction);

    GPIO_write(ESC_LEFT_CS, 1);

    return success;
}

bool SPI_sendSpeed(uint8_t left, uint8_t right)
{
    SPI_Transaction transaction;

    /* ---------- MOTOR IZQUIERDO ---------- */
    txBuf[0] = left;

    transaction.count = 1;
    transaction.txBuf = (void *)txBuf;
    transaction.rxBuf = NULL;

    GPIO_write(ESC_LEFT_CS, 0);
    bool ok1 = SPI_transfer(spi, &transaction);
    GPIO_write(ESC_LEFT_CS, 1);

    //Task_sleep(1);

    /* ---------- MOTOR DERECHO ---------- */
    txBuf[0] = right;

    GPIO_write(ESC_RIGHT_CS, 0);
    bool ok2 = SPI_transfer(spi, &transaction);
    GPIO_write(ESC_RIGHT_CS, 1);

    return (ok1 && ok2);
}
