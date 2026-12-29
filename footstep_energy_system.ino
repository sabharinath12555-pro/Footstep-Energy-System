#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Sensor connection
const int sensorPin = A0;

// Voltage settings
const float VREF = 5.0;

// Step detection settings
const int PRESS_THRESHOLD = 350;
const int RELEASE_THRESHOLD = 250;

int steps = 0;
int sensorValue = 0;

bool stepLocked = false;

float voltage = 0;
float peakVoltage = 0;

unsigned long lastStepTime = 0;
unsigned long lastDisplayTime = 0;

const unsigned long debounceTime = 700;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("FOOTSTEP ENERGY");

  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);
  lcd.clear();
}

void loop() {
  // Read sensor
  sensorValue = analogRead(sensorPin);

  // Convert ADC to voltage
  voltage = sensorValue * (VREF / 1023.0);

  // Detect footstep
  if (!stepLocked &&
      sensorValue >= PRESS_THRESHOLD &&
      millis() - lastStepTime >= debounceTime) {
    steps++;

    stepLocked = true;
    lastStepTime = millis();

    // Save peak voltage
    peakVoltage = voltage;
  }

  // Update peak while pressed
  if (stepLocked && voltage > peakVoltage) {
    peakVoltage = voltage;
  }

  // Release detection
  if (stepLocked &&
      sensorValue <= RELEASE_THRESHOLD &&
      millis() - lastStepTime >= 150) {
    stepLocked = false;
  }

  // LCD update
  if (millis() - lastDisplayTime >= 200) {
    lastDisplayTime = millis();

    lcd.setCursor(0, 0);
    lcd.print("Steps: ");
    lcd.print(steps);
    lcd.print("       ");

    lcd.setCursor(0, 1);
    lcd.print("Volt: ");
    lcd.print(voltage, 2);
    lcd.print(" V   ");

    Serial.print("Steps: ");
    Serial.print(steps);

    Serial.print(" | Voltage: ");
    Serial.print(voltage, 2);

    Serial.print(" V | Peak: ");
    Serial.println(peakVoltage, 2);
  }
}
