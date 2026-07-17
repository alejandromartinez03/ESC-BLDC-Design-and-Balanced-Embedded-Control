/*
 * pid.h
 *
 *  Created on: 7 abr. 2026
 *      Author: alemartinez
 */

#ifndef PID_H
#define PID_H

typedef struct
{
    float Kp;
    float Ki;
    float Kd;

    float integral;
    float prev_error;
    float prev_measurement;
    float derivative_filtered;
    int initialized;

    float last_error;
    float last_p;
    float last_i;
    float last_d;
    float last_output;

} PID_Controller;

/* inicializar PID */
void PID_init(PID_Controller *pid, float Kp, float Ki, float Kd);

/* actualizar PID */
float PID_update(PID_Controller *pid, float setpoint, float measurement, float dt);

#endif
