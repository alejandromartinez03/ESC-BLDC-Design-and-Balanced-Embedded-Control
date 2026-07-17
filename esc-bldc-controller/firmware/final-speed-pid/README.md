# Final ESC Firmware: Speed PID Version

This is the final ESC firmware variant used by the balancing system.

## Control Flow

1. Configure MCU peripherals, GPIOs, PWM outputs and SPI slave interface.
2. Start the BLDC motor with an open-loop ramp.
3. Transition to sensorless closed-loop commutation.
4. Measure electrical revolution timing through BEMF events.
5. Convert the SPI command into a target revolution period.
6. Run the speed PID and update PWM duty cycle.

## Integration With the Central Board

The ESC receives one-byte SPI commands from the central controller. The command is mapped to a speed reference. The central board sends different values to the left and right ESCs to generate the torque difference required to balance the platform.

## Important Parameters

- PWM output controls the high-side MOSFETs.
- Low-side MOSFETs are switched according to the six-step state.
- Duty cycle is limited to protect the motor and power supply.
- Open-loop startup is used before BEMF-based closed-loop operation is reliable.

