# BLDC ESC Controller

This folder contains the custom ESC subsystem used to drive one BLDC motor through a MOSFET power stage.

## What It Does

The ESC firmware controls a sensorless BLDC motor using six-step commutation. It starts the motor in open loop, detects BEMF zero crossings, switches to closed-loop commutation and regulates motor speed with a PID loop. In the final integration, the speed reference is received from the central balancing board over SPI.

## Main Features

- TI Tiva C / TM4C123 firmware.
- Three-phase BLDC six-step commutation.
- High-side PWM and low-side MOSFET control.
- Open-loop startup ramp.
- Sensorless BEMF zero-crossing detection.
- Closed-loop speed PID.
- SPI slave command interface.
- UART/debug support.
- KiCad PCB design and manufacturing files.

## Folder Structure

```text
esc-bldc-controller/
├── firmware/
│   ├── final-speed-pid/       # Main ESC firmware used in the final system
│   └── iterations/            # Earlier firmware versions
└── hardware/
    ├── kicad/                 # Editable KiCad project
    └── manufacturing/         # Gerbers and drill files
```

## Notes

The final firmware is the recommended entry point. The iteration folders are kept to document the development path from open-loop motor control to closed-loop speed control.

