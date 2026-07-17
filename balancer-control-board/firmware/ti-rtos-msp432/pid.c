/*
 * pid.c
 *
 *  Created on: 7 abr. 2026
 *      Author: alemartinez
 */

#include <math.h>
#include "pid.h"

#define PID_DEADBAND_DEG        0.15f
#define PID_INTEGRAL_ZONE_DEG   10.0f
#define PID_INTEGRAL_LIMIT      8.0f
#define PID_DERIVATIVE_ALPHA    0.20f
#define PID_OUTPUT_LIMIT        100.0f

/* inicializacion del controlador */
void PID_init(PID_Controller *pid, float Kp, float Ki, float Kd)
{
    pid->Kp = Kp;
    pid->Ki = Ki;
    pid->Kd = Kd;

    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->prev_measurement = 0.0f;
    pid->derivative_filtered = 0.0f;
    pid->initialized = 0;

    pid->last_error = 0.0f;
    pid->last_p = 0.0f;
    pid->last_i = 0.0f;
    pid->last_d = 0.0f;
    pid->last_output = 0.0f;
}


/* actualizacion del PID */
float PID_update(PID_Controller *pid, float setpoint, float measurement, float dt)
{
    float error = setpoint - measurement;

    if (fabsf(error) < PID_DEADBAND_DEG) {
        error = 0.0f;
    }

    /* proporcional */
    float P = pid->Kp * error;

    /* derivativo sobre medida para amortiguar sin salto por cambio de setpoint */
    float derivative = 0.0f;
    if (pid->initialized) {
        derivative = -(measurement - pid->prev_measurement) / dt;
    } else {
        pid->initialized = 1;
    }

    pid->prev_measurement = measurement;
    pid->derivative_filtered = PID_DERIVATIVE_ALPHA * derivative +
            (1.0f - PID_DERIVATIVE_ALPHA) * pid->derivative_filtered;
    float D = pid->Kd * pid->derivative_filtered;

    /* integral limitada: solo corrige deriva lenta cerca del equilibrio */
    if (fabsf(error) < PID_INTEGRAL_ZONE_DEG) {
        pid->integral += error * dt;
    } else {
        pid->integral *= 0.995f;
    }

    if (pid->integral > PID_INTEGRAL_LIMIT) {
        pid->integral = PID_INTEGRAL_LIMIT;
    }

    if (pid->integral < -PID_INTEGRAL_LIMIT) {
        pid->integral = -PID_INTEGRAL_LIMIT;
    }

    float I = pid->Ki * pid->integral;

    pid->prev_error = error;

    float output = P + I + D;

    if(output > PID_OUTPUT_LIMIT)  output = PID_OUTPUT_LIMIT;
    if(output < -PID_OUTPUT_LIMIT) output = -PID_OUTPUT_LIMIT;

    pid->last_error = error;
    pid->last_p = P;
    pid->last_i = I;
    pid->last_d = D;
    pid->last_output = output;

    return output;
}
