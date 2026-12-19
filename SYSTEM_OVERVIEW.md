# System Overview

## Functional blocks

1. **Input generation:** The potentiometer produces an analog voltage. The ESP32 ADC reads this voltage and maps it to a simulated value between 50 and 200 mg/dL.
2. **Decision logic:** The program checks whether the simulated input is above 140 mg/dL.
3. **Simulated intervention:** If the threshold is crossed, the program starts a software-only response. The simulated output decreases by 1 mg/dL at each 300 ms response interval until it reaches 100 mg/dL.
4. **User feedback:** The OLED displays input, simulated output, and intervention state. The red and green LEDs indicate intervention and non-intervention states in the example sketch.

## Control flow

```text
Potentiometer
     |
     v
ESP32 ADC --> Convert to simulated glucose value
     |
     v
Compare with threshold (> 140 mg/dL)
     |
     +---- No ----> Intervention OFF / normal indicator
     |
    Yes
     |
     v
Intervention ON --> Simulated output decreases toward 100 mg/dL
     |
     v
Target reached --> Intervention OFF
     |
     v
OLED + LEDs + Serial Monitor update
```

## Demonstrated engineering concepts

- Analog input acquisition using an ESP32 ADC pin
- Mapping raw ADC values into an application-level range
- Threshold comparison and conditional control
- Timed state updates using `millis()`
- I2C communication with an OLED display
- GPIO-based LED status indication
