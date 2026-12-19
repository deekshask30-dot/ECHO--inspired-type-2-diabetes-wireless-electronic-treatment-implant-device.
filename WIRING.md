# Wiring Guide

**Disconnect USB power before changing any wiring.** Check the ESP32 board pin labels; board layouts can differ.

| Part | Connection |
|---|---|
| Potentiometer outer pin 1 | ESP32 3V3 |
| Potentiometer outer pin 2 | ESP32 GND |
| Potentiometer middle pin (wiper) | GPIO 34 |
| OLED GND | ESP32 GND |
| OLED VDD/VCC | ESP32 3V3 (only if supported by the module) |
| OLED SDA | GPIO 21 |
| OLED SCK/SCL | GPIO 22 |
| Red LED anode (long leg) | GPIO 25 through a 220 Ω resistor |
| Red LED cathode (short leg) | GND |
| Green LED anode (long leg) | GPIO 26 through a 220 Ω resistor |
| Green LED cathode (short leg) | GND |

All grounds must be common. Each LED must have its own current-limiting resistor. Do not connect an LED directly between a GPIO and ground without a resistor.

The example sketch expects an OLED I2C address of `0x3C` and an SSD1306 128×64 display. If your screen is a different size/controller/address, adjust the display configuration in the sketch.
