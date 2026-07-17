#include "imu_mpu9250.h"
#include "i2c_driver.h"

#include <ti/drivers/Board.h>
#include <ti/drivers/GPIO.h>
#include "ti_drivers_config.h"

#include <math.h>

/* periodo de ejecución */
#define DT 0.001f   // 1 ms

/* escalas físicas */
#define ACCEL_SCALE 16384.0f   // ±2g
#define GYRO_SCALE  65.5f      // ±500 dps

/* filtro complementario */
#define ALPHA 0.98f

/* solo nos interesa el eje X */
static float gx_offset = 0.0f;
static float angle_x   = 0.0f;


/* inicialización de la IMU */
void IMU_init(void)
{
    /* salir de sleep */
    I2C_writeRegister(0x6B, 0x00);

    /* giroscopio ±500 dps */
    I2C_writeRegister(0x1B, 0x08);

    /* acelerómetro ±2g */
    I2C_writeRegister(0x1C, 0x00);

    /* filtro digital */
    I2C_writeRegister(0x1A, 0x03);

    /* sample rate */
    I2C_writeRegister(0x19, 0x00);
}


/* calibración del giroscopio en X */
/* IMPORTANTE: dejar la IMU totalmente quieta */
void IMU_calibrate(void)
{
    IMU_Data imu;
    int i;

    gx_offset = 0.0f;

    for(i = 0; i < 1000; i++)
    {
        IMU_readAll(&imu);

        gx_offset += imu.gx_dps;
    }

    gx_offset /= 1000.0f;
}


/* lectura completa */
/* aunque luego solo usemos X */
void IMU_readAll(IMU_Data *imu)
{
    uint8_t buffer[14];

    if(!I2C_readBytes(0x3B, buffer, 14))
        return;

    /* acelerómetro */
    imu->ax = (buffer[0] << 8) | buffer[1];
    imu->ay = (buffer[2] << 8) | buffer[3];
    imu->az = (buffer[4] << 8) | buffer[5];

    /* giroscopio */
    imu->gx = (buffer[8] << 8) | buffer[9];

    /* conversión a unidades físicas */
    imu->ax_g = imu->ax / ACCEL_SCALE;
    imu->ay_g = imu->ay / ACCEL_SCALE;
    imu->az_g = imu->az / ACCEL_SCALE;

    /* solo gyro X */
    imu->gx_dps = (imu->gx / GYRO_SCALE) - gx_offset;
}


/* fusión solo para eje X */
void IMU_updateFusion(IMU_Data *imu)
{
    float acc_angle_x;

    /* ángulo por acelerómetro (pitch/roll según montaje) */
    acc_angle_x = atan2f(-imu->ax_g, imu->az_g) * 57.2958f;

    /* filtro complementario */
    angle_x = ALPHA * (angle_x + imu->gx_dps * DT) +
              (1.0f - ALPHA) * acc_angle_x;

    /* normalización -180 a 180 */
    if(angle_x > 180.0f)
        angle_x -= 360.0f;

    if(angle_x < -180.0f)
        angle_x += 360.0f;
}


/* getter principal */
float IMU_getAngleX(void)
{
    return angle_x;
}


/* getters vacíos para no romper el resto del proyecto */
float IMU_getAngleY(void)
{
    return 0.0f;
}

float IMU_getAngleZ(void)
{
    return 0.0f;
}
