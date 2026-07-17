#include <ti/drivers/I2C.h>
#include "ti_drivers_config.h"
#include "i2c_driver.h"
#include <string.h>

#define MPU_ADDR 0x68

static I2C_Handle i2c;

/* ================================
   INIT
   ================================ */

void I2C_driverInit(void)
{
    I2C_Params params;
    I2C_Params_init(&params);
    i2c = I2C_open(CONFIG_I2C_0, &params);
    if(i2c == NULL)
    {
        while(1);
    }
}

/* ================================
   WRITE REGISTER
   ================================ */

bool I2C_writeRegister(uint8_t reg, uint8_t value)
{
    I2C_Transaction t;
    uint8_t txBuf[2];
    memset(&t, 0, sizeof(t));   // Importante
    txBuf[0] = reg;
    txBuf[1] = value;

    t.slaveAddress = MPU_ADDR;
    t.writeBuf = txBuf;
    t.writeCount = 2;

    return I2C_transfer(i2c, &t);
}

/* ================================
   READ BYTES
   ================================ */

bool I2C_readBytes(uint8_t reg, uint8_t *data, uint8_t len)
{
    I2C_Transaction t;
    uint8_t txBuf[1];
    memset(&t, 0, sizeof(t));
    txBuf[0] = reg;

    t.slaveAddress = MPU_ADDR;
    t.writeBuf = txBuf;
    t.writeCount = 1;
    t.readBuf = data;
    t.readCount = len;

    return I2C_transfer(i2c, &t);
}
