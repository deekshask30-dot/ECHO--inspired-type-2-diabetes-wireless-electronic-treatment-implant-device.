# Components Used

| Component | Role |
|---|---|
| ESP32 development board | Reads the analog input, executes the control logic, and communicates with the OLED |
| Potentiometer | Provides a manually adjustable simulated glucose input |
| I2C OLED display | Displays simulated input, output, and intervention status |
| Red LED + 220 Ω resistor | High/intervention status indicator (GPIO 25 in the example) |
| Green LED + 220 Ω resistor | Normal/regulated status indicator (GPIO 26 in the example) |
| Breadboard and jumper wires | Temporary circuit assembly |
| USB cable and computer | Programming and serial monitoring |

Confirm the actual components and pin labels on your assembled board before powering it. The pin assignments below match the documented project configuration and example sketch.
