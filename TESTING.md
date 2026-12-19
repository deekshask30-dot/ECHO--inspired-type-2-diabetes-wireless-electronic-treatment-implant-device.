# Testing and Validation

The table below records the intended demonstration checks. Replace or supplement these entries with measured observations from your own final demonstration if you recorded them. Do not report an expected result as an observed result.

| No. | Test condition | Expected result | Actual result / evidence |
|---:|---|---|---|
| 1 | Power the ESP32 with the OLED connected | Startup message appears on OLED | Add your observed result |
| 2 | Turn potentiometer to a low simulated value | Input value changes; intervention remains OFF | Add your observed result |
| 3 | Raise simulated input above 140 mg/dL | Intervention turns ON; red LED indicates active state | Add your observed result |
| 4 | Keep the intervention running | Simulated output decreases toward 100 mg/dL | Add your observed result |
| 5 | Simulated output reaches target | Intervention turns OFF; green LED indicates inactive/regulated state | Add your observed result |
| 6 | Observe Serial Monitor | Input, output, and intervention state are printed | Add your observed result |

## Evidence to add

- A short video showing the potentiometer being adjusted and the OLED response.
- A clear close-up of the ESP32, OLED, potentiometer, and LEDs.
- Serial Monitor screenshots at low input, intervention ON, and target reached.

The photographs in `MEDIA/` document the team and hardware setup; add any additional close-up or test evidence if available.
