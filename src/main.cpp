#include <Arduino.h>

const int POT_PIN = 34;      
const int LED_PIN = 2;  

//roll number: 512606 -> Threshold: 50 + (512606 % 40) = 76%
const float TANK_THRESHOLD = 76.0;

float readPotentiometerVoltage(int pin) {
  int rawADC = analogRead(pin);
  return rawADC * (3.3 / 4095.0);
}

float readTankLevelPercent(int pin) {
  int rawADC = analogRead(pin);
  return (rawADC / 4095.0) * 100.0;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  analogReadResolution(12); //ESP32 SAR ADC 12-bit (0-4095)
}

void loop() {
  int rawADC = analogRead(POT_PIN);
  float voltage = readPotentiometerVoltage(POT_PIN);
  float levelPercent = readTankLevelPercent(POT_PIN);

  Serial.print("Raw ADC: ");
  Serial.print(rawADC);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 2);
  Serial.print("V | Tank Level: ");
  Serial.print(levelPercent, 1);
  Serial.print("% | Threshold: ");
  Serial.print(TANK_THRESHOLD, 1);
  Serial.println("%");

  if (levelPercent >= TANK_THRESHOLD) {
    digitalWrite(LED_PIN, HIGH);
    Serial.println(" ALARM TRIGGERED: Tank level exceeded threshold! ");
  } 
  else {
    digitalWrite(LED_PIN, LOW);
  }

  delay(500);
}