/*
 * control_motors.c
 *
 *  Created on: 8 abr. 2026
 *      Author: alemartinez
 */

#include <stdint.h>
#include "control_motors.h"
#include "spi_driver.h"

/* valores SPI directos compatibles con el receptor BLDC */
#define BASE_SPI 35.0f
#define MAX_SPI  75.0f
#define MIN_SPI  0.0f
#define MOTOR_TRIM 0.0f

/* función de saturación */
static float saturate(float value, float min, float max)
{
    if(value > max) return max;
    if(value < min) return min;
    return value;
}

/* función principal de control de motores */
void Motors_update(float control)
{
    float motor_left;
    float motor_right;

    /* mezcla diferencial en unidades SPI reales */
    motor_left  = BASE_SPI + control + MOTOR_TRIM;
    motor_right = BASE_SPI - control - MOTOR_TRIM;

    /* saturación dentro de una zona alcanzable con duty máximo limitado */
    motor_left  = saturate(motor_left,  MIN_SPI, MAX_SPI);
    motor_right = saturate(motor_right, MIN_SPI, MAX_SPI);

    /* envío por SPI */
    uint8_t left_byte  = (uint8_t)motor_left;
    uint8_t right_byte = (uint8_t)motor_right;

    SPI_sendSpeed(left_byte, right_byte);
}
