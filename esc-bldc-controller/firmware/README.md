# ESC Firmware

Firmware for the BLDC ESC board.

## Variants

- `final-speed-pid`: final cleaned firmware version with SPI speed command input and closed-loop speed PID.
- `iterations/open-loop-baseline`: early version focused on basic commutation and open-loop operation.
- `iterations/speed-pid-original`: original PID-enabled version before the final cleanup/reorganization.

## Main Source Files

| File | Purpose |
| --- | --- |
| `main.c` | Startup sequence, open-loop ramp, closed-loop control and main loop |
| `OpenLoopTransition.c/.h` | Six-step commutation and open-loop transition logic |
| `PWM_HighMOSFETs.c/.h` | PWM generation for high-side MOSFETs |
| `LowMOSFETs.c/.h` | Low-side MOSFET phase control |
| `Init_Periferics.c/.h` | MCU peripheral initialization |
| `spi_slave.c/.h` | SPI command reception from the central controller |
| `Delay.c/.h` | Timing utilities |

## Build Environment

Import the desired variant into Code Composer Studio and configure the TM4C123/TivaWare toolchain. Generated build outputs are intentionally not versioned.

