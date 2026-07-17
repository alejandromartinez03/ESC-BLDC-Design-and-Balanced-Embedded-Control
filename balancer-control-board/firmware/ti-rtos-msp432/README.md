# TI-RTOS MSP432 Firmware

This Code Composer Studio project implements the central balancing controller.

## Main Modules

| File | Purpose |
| --- | --- |
| `main.c` | RTOS task creation, control loop flow, UART command handling |
| `imu_mpu9250.c/.h` | MPU-9250 setup and angle estimation support |
| `i2c_driver.c/.h` | I2C abstraction for IMU register access |
| `spi_driver.c/.h` | SPI master interface to the ESCs |
| `pid.c/.h` | PID controller with derivative filtering and integral limiting |
| `control_motors.c/.h` | Differential mixing and SPI command saturation |
| `rtos.cfg` | TI-RTOS/SYSBIOS task and clock configuration |
| `msp432_myBoard.syscfg` | TI SysConfig board/peripheral configuration |

## Control Concept

The firmware runs an outer angle loop. The measured angle is filtered, compared against the setpoint and converted into a correction value. That correction is mixed around a base SPI command:

```text
left_command  = base + control
right_command = base - control
```

The ESCs then close their own speed loops locally.

## Build Notes

Import this folder into Code Composer Studio with the MSP432E401Y/TI-RTOS environment installed. Generated `Debug/`, `configPkg/` and SYSBIOS build artifacts are intentionally excluded from the repository.

