/*
  ECHO-X: Closed-Loop Glucose Regulation Simulation
  Educational ESP32 demonstration only — NOT a medical device.

  Input: potentiometer on GPIO34, mapped to 50–200 mg/dL (simulated)
  OLED: I2C SDA GPIO21, SCL GPIO22, address 0x3C
  Red LED: GPIO25
  Green LED: GPIO26

  Libraries: Adafruit GFX Library, Adafruit SSD1306
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

const int POT_PIN = 34;
const int RED_LED = 25;
const int GREEN_LED = 26;

const int HIGH_THRESHOLD = 140;
const int TARGET_GLUCOSE = 100;
const unsigned long RESPONSE_INTERVAL_MS = 300;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int simulatedInput = 100;
int simulatedOutput = 100;
bool interventionActive = false;
bool waitingForInputToNormalize = false;
unsigned long lastResponseTime = 0;

void showStatus() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ECHO-X SIMULATION");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 17);
  display.print("Input : ");
  display.print(simulatedInput);
  display.println(" mg/dL");

  display.setCursor(0, 30);
  display.print("Output: ");
  display.print(simulatedOutput);
  display.println(" mg/dL");

  display.setCursor(0, 45);
  display.print("Status: ");
  display.println(interventionActive ? "INTERVENTION ON" : "INTERVENTION OFF");

  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed. Check wiring/address.");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("ECHO-X starting...");
  display.println("Simulation only");
  display.display();
  delay(1200);
}

void loop() {
  int rawValue = analogRead(POT_PIN);
  simulatedInput = map(rawValue, 0, 4095, 50, 200);

  // Start a simulated intervention when the input crosses the threshold.
  if (simulatedInput <= HIGH_THRESHOLD) {
    waitingForInputToNormalize = false;
  }

  if (!interventionActive && !waitingForInputToNormalize &&
      simulatedInput > HIGH_THRESHOLD) {
    simulatedOutput = simulatedInput;
    interventionActive = true;
    lastResponseTime = millis();
  }

  // Simulate a gradual response toward the target value.
  if (interventionActive && millis() - lastResponseTime >= RESPONSE_INTERVAL_MS) {
    if (simulatedOutput > TARGET_GLUCOSE) {
      simulatedOutput--;
    }
    lastResponseTime = millis();

    if (simulatedOutput <= TARGET_GLUCOSE) {
      simulatedOutput = TARGET_GLUCOSE;
      interventionActive = false;
      waitingForInputToNormalize = true;
    }
  }

  digitalWrite(RED_LED, interventionActive ? HIGH : LOW);
  digitalWrite(GREEN_LED, interventionActive ? LOW : HIGH);

  showStatus();

  Serial.print("Input: ");
  Serial.print(simulatedInput);
  Serial.print(" mg/dL | Simulated output: ");
  Serial.print(simulatedOutput);
  Serial.print(" mg/dL | Intervention: ");
  Serial.println(interventionActive ? "ON" : "OFF");

  delay(100);
}
