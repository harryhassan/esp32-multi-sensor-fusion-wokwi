#include <Arduino.h>
#include <DHT.h>
#include <ESP32Servo.h>

#define DHTPIN 15
#define PIRPIN 13
#define ldra 35

//actuator Pin Definitions
#define LIGHT_PWM_PIN 19
#define SERVO_PIN 18

#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
Servo servo;


const float T_THRESHOLD = 28.0;
const int PWM_CHANNEL = 0;

void setupPWM(int pin, int freq = 5000, int resolution = 8) {
  ledcSetup(PWM_CHANNEL, freq, resolution);
  ledcAttachPin(pin, PWM_CHANNEL);
}

void setupServo(int pin) {
  servo.attach(pin);
}

void setActuatorPower(int pin, int powerPercent) {
  int dutyCycle = map(powerPercent, 0, 100, 0, 255);
  ledcWrite(PWM_CHANNEL, dutyCycle);
}

void setServoAngle(int angle) {
  servo.write(angle);
}

float readRT() {
  return dht.readTemperature();
}

float readRH() {
  return dht.readHumidity();
}

int readLDR(int ldrpin) {
  return analogRead(ldrpin);
}

bool motionDetected(int p_pin) {
  return digitalRead(p_pin) == HIGH;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);

  pinMode(PIRPIN, INPUT);
  pinMode(ldra, INPUT);

  setupPWM(LIGHT_PWM_PIN, 5000, 8);
  setupServo(SERVO_PIN);

  dht.begin();

  setServoAngle(0);
  setActuatorPower(LIGHT_PWM_PIN, 0);
}

void loop() {
  bool occupied = motionDetected(PIRPIN);
  float temp = readRT();
  int rawLDR = readLDR(ldra);
  float lightPercent = (rawLDR / 4095.0f) * 100.0f;

  int servoAngle = 0;
  int lightOutputPercent = 0;

  if (!occupied) {
    servoAngle = 0;
    lightOutputPercent = 0;
  } else {
    // Cooling Output (Servo angle mapped from percentage: 20% or 100%)
    if (temp < T_THRESHOLD) {
      servoAngle = map(20, 0, 100, 0, 180);
    } else {
      servoAngle = map(100, 0, 100, 0, 180);
    }

    // Lighting Output (10% or 100%)
    if (lightPercent >= 50.0f) {
      lightOutputPercent = 10;
    } else {
      lightOutputPercent = 100;
    }
  }

  setServoAngle(servoAngle);
  setActuatorPower(LIGHT_PWM_PIN, lightOutputPercent);

  // Single-line formatted C debug output
  printf("Occ: %s | Temp: %.1fC | Light: %.1f%% -> Servo: %d deg | Light: %d%%\n",
         occupied ? "YES" : "NO ",
         temp,
         lightPercent,
         servoAngle,
         lightOutputPercent);

  delay(1000);
}