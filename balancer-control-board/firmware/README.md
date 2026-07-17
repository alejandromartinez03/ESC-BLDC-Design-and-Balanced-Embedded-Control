# Balancer Control Firmware

Firmware for the central control board.

## Project

- `ti-rtos-msp432`: Code Composer Studio project for the TI MSP432E401Y running TI-RTOS.

## Runtime Architecture

The firmware is organized around RTOS tasks and message passing:

- IMU task: reads the MPU-9250 through I2C.
- PID task: computes the outer angle correction.
- SPI task: sends left/right speed commands to the ESCs.
- UART/debug task: handles runtime commands and state reporting.
- Initialization task: configures drivers, synchronization primitives and PID parameters.

## Interfaces

| Interface | Purpose |
| --- | --- |
| I2C | IMU register access |
| SPI | Speed commands to ESCs |
| UART | Debugging, setpoint changes and runtime status |

