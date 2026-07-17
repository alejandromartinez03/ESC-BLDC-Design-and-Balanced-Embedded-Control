# Balancer Control Board

This folder contains the central controller subsystem for the BLDC balancing platform.

## What It Does

The central board estimates the platform angle from an IMU and computes differential speed commands for two BLDC ESCs. It runs an outer angle-control loop and delegates the inner speed loops to the ESC firmware.

## Main Features

- TI MSP432E401Y firmware.
- TI-RTOS / SYS/BIOS task architecture.
- IMU acquisition over I2C.
- Complementary filter for angle estimation.
- Outer PID controller with feed-forward.
- Differential motor mixing.
- SPI master communication to both ESCs.
- UART command/debug interface.
- KiCad PCB design and manufacturing files.

## Folder Structure

```text
balancer-control-board/
├── firmware/                 # TI-RTOS firmware project
└── hardware/
    ├── kicad/                # Editable KiCad project
    └── manufacturing/        # Gerbers and drill files
```

