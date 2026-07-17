# BLDC Balancer Embedded Control System

Portfolio repository for a two-stage embedded project built around custom BLDC motor control and an RTOS-based balancing platform.

The project is split into two hardware/firmware subsystems:

- `esc-bldc-controller`: custom BLDC ESC board with MOSFET power stage, sensorless six-step commutation, BEMF detection, open-loop startup and closed-loop speed control.
- `balancer-control-board`: central control board running TI-RTOS, reading an IMU, estimating the platform angle and sending differential speed commands to two ESCs.

## System Overview

The final system uses two BLDC motors with propellers mounted on a balancing platform. Each motor is driven by an independent ESC. A central board reads the platform angle from an IMU, computes the correction with an outer angle controller, and sends speed references to both ESCs over SPI.

```text
IMU angle -> complementary filter -> angle PID/feed-forward
          -> differential speed commands -> SPI -> ESC speed loops
          -> BLDC motors -> platform angle feedback
```

## Hardware and Firmware Stack

| Subsystem | Main device | Firmware | Main interfaces |
| --- | --- | --- | --- |
| BLDC ESC | TI Tiva C / TM4C123 | Bare-metal C | PWM, GPIO, ADC/comparator/BEMF, SPI slave, UART debug |
| Central controller | TI MSP432E401Y | TI-RTOS / SYS/BIOS | I2C IMU, SPI master, UART debug |
| Sensor | MPU-9250 IMU | Driver in C | I2C |
| PCBs | KiCad | Schematics, layout and manufacturing files | Gerbers and drill files included |

## Repository Layout

```text
.
├── esc-bldc-controller/      # ESC firmware and KiCad PCB design
├── balancer-control-board/   # RTOS controller firmware and KiCad PCB design
├── docs/                     # Reports, figures, presentations and data
└── tools/                    # MATLAB analysis and synthetic response plots
```

## Key Engineering Work

- Designed and implemented a custom BLDC ESC firmware stack.
- Implemented open-loop startup and transition to closed-loop operation.
- Used BEMF zero-crossing information for sensorless commutation.
- Added an inner speed PID on each ESC.
- Built an RTOS task architecture for the central balancing controller.
- Implemented IMU acquisition, complementary filtering, outer angle PID, feed-forward and differential motor mixing.
- Integrated SPI communication between the central controller and both ESCs.
- Designed KiCad PCBs for the ESC and central connectivity/control board.
- Validated the firmware on physical hardware and tuned the control loops experimentally.

## Build Notes

The firmware projects are Code Composer Studio projects. Vendor SDKs, compiler installations and TI driver libraries are not committed to this repository. To build the projects, import the relevant firmware folder into CCS and configure the matching TI SDK/TivaWare/TI-RTOS environment.

## Status

This repository is intended as a clean portfolio snapshot of the full project: firmware, PCB design files, documentation, generated figures and analysis scripts. Build artifacts and IDE cache directories have intentionally been excluded.
