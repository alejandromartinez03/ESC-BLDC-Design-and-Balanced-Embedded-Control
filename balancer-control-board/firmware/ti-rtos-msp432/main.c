#include <xdc/std.h>
#include <xdc/runtime/System.h>
#include <xdc/runtime/Types.h>

#include <ti/sysbios/BIOS.h>
#include <ti/sysbios/knl/Task.h>
#include <ti/sysbios/knl/Clock.h>
#include <ti/sysbios/knl/Swi.h>
#include <ti/sysbios/knl/Mailbox.h>
#include <ti/sysbios/knl/Semaphore.h>

#include <ti/drivers/Board.h>
#include <ti/drivers/GPIO.h>
#include <ti/drivers/I2C.h>
#include <ti/drivers/SPI.h>
#include <ti/drivers/UART.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ti_drivers_config.h"

#include "i2c_driver.h"
#include "imu_mpu9250.h"
#include "pid.h"
#include "spi_driver.h"
#include "control_motors.h"

/* ========================= */
/* HANDLES RTOS              */
/* ========================= */

extern Semaphore_Handle semInitDone;
extern Semaphore_Handle semIMU;
extern Mailbox_Handle mbxIMU;
extern Mailbox_Handle mbxCTRL;
extern Swi_Handle swiIMU;

/* ========================= */
/* VARIABLES                 */
/* ========================= */

static IMU_Data imu;
static PID_Controller pid;

volatile float setpoint = 0.0f;
volatile float debug_angle = 0.0f;
volatile float debug_control = 0.0f;
volatile float debug_pid_error = 0.0f;
volatile float debug_pid_p = 0.0f;
volatile float debug_pid_i = 0.0f;
volatile float debug_pid_d = 0.0f;
volatile float debug_pid_output = 0.0f;
volatile float debug_feedforward = 0.0f;
volatile float debug_control_filtrado = 0.0f;

UART_Handle uart;

#define DT 0.001f
#define SPI_TIMEOUT 1   // 1 tick ≈ 1 ms
#define SETPOINT_FEEDFORWARD -0.7f
#define CONTROL_FILTER_ALPHA 0.10f
#define CENTER_RECOVERY_SETPOINT_DEG 1.0f
#define CENTER_RECOVERY_ERROR_MIN_DEG 3.0f
#define CENTER_RECOVERY_ASSIST_GAIN 1.0f
#define CENTER_RECOVERY_ASSIST_MAX 0.0f


/* ========================= */
/* PROTOTIPOS                */
/* ========================= */

Void clockIMUFxn(UArg arg);
Void swiIMUFxn(UArg arg0, UArg arg1);
Void taskInitFxn(UArg arg0, UArg arg1);
Void taskIMUFxn(UArg arg0, UArg arg1);
Void taskPIDFxn(UArg arg0, UArg arg1);
Void taskSPIFxn(UArg arg0, UArg arg1);
Void taskDebugFxn(UArg arg0, UArg arg1);
static void Debug_uartWrite(const char *text);
//Void taskInitFxn(UArg arg0, UArg arg1);


/* ========================= */
/* CLOCK → SWI               */
/* ========================= */

void clockIMUFxn(UArg arg)
{
    Swi_post(swiIMU);
}

/* ========================= */
/* SWI (IMU + ANGLE)         */
/* ========================= */

Void swiIMUFxn(UArg arg0, UArg arg1)
{
    Semaphore_post(semIMU);
}


/* ========================= */
/* TASK INIT                 */
/* ========================= */

Void taskInitFxn(UArg arg0, UArg arg1)
{
    IMU_init();
    Task_sleep(100);
    IMU_calibrate();

    PID_init(&pid, 1.55f, 1.4f, 0.12f);

    System_printf("INIT DONE\n");
    System_flush();
    Semaphore_post(semInitDone);
    Semaphore_post(semInitDone);

    Task_exit();   // eliminamos la task ya que solo se ejecutará una vez
}


/* ========================= */
/* TASK IMU                  */
/* ========================= */
Void taskIMUFxn(UArg arg0, UArg arg1)
{
    float angle;

    Semaphore_pend(semInitDone, BIOS_WAIT_FOREVER);

    while(1)
    {
        Semaphore_pend(semIMU, BIOS_WAIT_FOREVER);

        IMU_readAll(&imu);
        IMU_updateFusion(&imu);

        angle = IMU_getAngleX();
        debug_angle = angle;

        Mailbox_post(mbxIMU, &angle, BIOS_WAIT_FOREVER);
    }
}


/* ========================= */
/* TASK PID                  */
/* ========================= */

Void taskPIDFxn(UArg arg0, UArg arg1)
{
    float angle;
    float control;

    while (1)
    {
        Mailbox_pend(mbxIMU, &angle, BIOS_WAIT_FOREVER);

        control = PID_update(&pid, setpoint, angle, DT);
        debug_feedforward = SETPOINT_FEEDFORWARD * setpoint;
        control += debug_feedforward;


        debug_pid_error = pid.last_error;
        debug_pid_p = pid.last_p;
        debug_pid_i = pid.last_i;
        debug_pid_d = pid.last_d;
        debug_pid_output = pid.last_output;

        if (control > 32.0f) control = 32.0f;
        if (control < -32.0f) control = -32.0f;

        debug_control = control;

        Mailbox_post(mbxCTRL, &control, BIOS_WAIT_FOREVER);
    }
}

/* ========================= */
/* TASK SPI                  */
/* ========================= */

Void taskSPIFxn(UArg arg0, UArg arg1)
{
    float control_actual = 0.0f;
    float control_filtrado = 0.0f;
    float control_nuevo;

    while (1)
    {
        if (Mailbox_pend(mbxCTRL, &control_nuevo, SPI_TIMEOUT))
        {
            control_actual = control_nuevo;
        }

        control_filtrado += CONTROL_FILTER_ALPHA * (control_actual - control_filtrado);
        debug_control_filtrado = control_filtrado;

        Motors_update(control_filtrado);
        //System_printf("\nControl enviado %f\n", control_filtrado);

        Task_sleep(1);
    }
}


/* ========================= */
/* TASK DEBUG                */
/* ========================= */

static void Debug_uartWrite(const char *text)
{
    int retries = 3;

    if (uart != NULL)
    {
        while (retries-- > 0)
        {
            if (UART_write(uart, text, strlen(text)) >= 0)
            {
                return;
            }

            Task_sleep(1);
        }
    }
}

Void taskDebugFxn(UArg arg0, UArg arg1)
{
    Semaphore_pend(semInitDone, BIOS_WAIT_FOREVER);

    char c;
    char buffer[16];
    char response[64];
    int idx = 0;

    enum {
        STATE_MENU,
        STATE_SETPOINT
    } state = STATE_MENU;

    const char *menu =
        "\r\n1: Nuevo setpoint\r\n"
        "2: Ver estado\r\n"
        "> ";

    Debug_uartWrite(menu);

    while(1)
    {
        int bytes = UART_read(uart, &c, 1);

        if(bytes <= 0)
        {
            continue;
        }

        switch(state)
        {
            case STATE_MENU:

                if(c == '\r' || c == '\n')
                {
                    if(idx > 0)
                    {
                        buffer[idx] = '\0';

                        if(strcmp(buffer, "1") == 0)
                        {
                            idx = 0;
                            memset(buffer, 0, sizeof(buffer));

                            Debug_uartWrite("\r\nSetpoint: ");
                            state = STATE_SETPOINT;
                        }
                        else if(strcmp(buffer, "2") == 0)
                        {
                            const int setpoint_snapshot = (int)setpoint;
                            const int angle_snapshot = (int)debug_angle;
                            const int control_snapshot = (int)debug_control;

                            snprintf(response, sizeof(response),
                                     "\r\nSP:%d ANG:%d CTRL:%d\r\n> ",
                                     setpoint_snapshot,
                                     angle_snapshot,
                                     control_snapshot);
                            Debug_uartWrite(response);
                        }

                        idx = 0;
                        memset(buffer, 0, sizeof(buffer));
                    }
                }
                else
                {
                    if(idx < sizeof(buffer)-1)
                    {
                        buffer[idx++] = c;
                    }
                }

                break;

            case STATE_SETPOINT:

                if(c == '\r' || c == '\n')
                {
                    /* Ignora el LF residual cuando el terminal envia CRLF. */
                    if(idx > 0)
                    {
                        buffer[idx] = '\0';
                        setpoint = atof(buffer);

                        snprintf(response, sizeof(response),
                                 "\r\nOK SP:%d\r\n> ", (int)setpoint);
                        Debug_uartWrite(response);

                        idx = 0;
                        memset(buffer, 0, sizeof(buffer));
                        state = STATE_MENU;
                    }
                }
                else if((c >= '0' && c <= '9') || c == '-' || c == '.')
                {
                    if(idx < sizeof(buffer)-1)
                    {
                        buffer[idx++] = c;
                    }
                }
                break;
        }

    }
}

/* ========================= */
/* MAIN                      */
/* ========================= */

int main(void){
    Board_init();
    GPIO_init();
    I2C_init();
    SPI_init();
    UART_init();

    I2C_driverInit();
    SPI_driverInit();

    /* UART OPEN */
    UART_Params params;
    UART_Params_init(&params);

    params.baudRate = 115200;
    params.readMode = UART_MODE_BLOCKING;
    params.writeMode = UART_MODE_BLOCKING;
    params.readTimeout = 10;   // pequeno timeout
    params.readDataMode = UART_DATA_BINARY;
    params.writeDataMode = UART_DATA_BINARY;
    params.readEcho = UART_ECHO_OFF;

    uart = UART_open(CONFIG_UART_0, &params);
    if (uart == NULL) {

        System_printf("ERROR: UART no se ha abierto\n");

        System_flush();

        while(1);   // detener ejecución
    }

    System_printf("System ready\n");
    System_flush();
    BIOS_start();

    return 0;
}
