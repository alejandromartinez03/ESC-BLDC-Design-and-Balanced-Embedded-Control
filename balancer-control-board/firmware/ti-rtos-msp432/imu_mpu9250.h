#ifndef IMU_MPU9250_H
#define IMU_MPU9250_H

#include <stdint.h>

/* estructura de datos IMU */
typedef struct
{
    /* valores RAW */
    int16_t ax;
    int16_t ay;
    int16_t az;

    int16_t gx;
    int16_t gy;
    int16_t gz;

    /* valores convertidos */
    float ax_g;
    float ay_g;
    float az_g;

    float gx_dps;
    float gy_dps;
    float gz_dps;

} IMU_Data;


/* inicialización */
void IMU_init(void);

/* calibración (IMU quieta) */
void IMU_calibrate(void);

/* lectura completa */
void IMU_readAll(IMU_Data *imu);

/* fusión y cálculo de ángulo */
void IMU_updateFusion(IMU_Data *imu);

/* getters de ángulo */
float IMU_getAngleX(void);
float IMU_getAngleY(void);
float IMU_getAngleZ(void);

#endif
