#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Actuator Pin Definitions 
#define gled 19
#define yled 2
#define rled 4
#define buzzer 23

// Ultrasonic Sensor Pins
#define trig 5
#define echo 18

// Digital Detection Sensors
#define pir 13
#define ir  12

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Security distance threshold configured to 100 cm
const float D_security = 100.0;

// LEDC PWM Channel for Buzzer on ESP32
const int BUZZER_CH = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void buzzerTone(int frequency) {
  if (frequency > 0) {
    ledcWriteTone(BUZZER_CH, frequency);
  } else {
    ledcWriteTone(BUZZER_CH, 0);
  }
}

float readUltrasonicDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 400.0;
  }

  return duration * 0.0343 / 2.0;
}

bool motionDetected(int p_pin) {
  return digitalRead(p_pin) == HIGH;
}

bool isObjectDetected(int ir_pin) {
  return digitalRead(ir_pin) == LOW; // Active-LOW optical detection
}

void setLeds(bool g, bool y, bool r) {
  digitalWrite(gled, g ? HIGH : LOW);
  digitalWrite(yled, y ? HIGH : LOW);
  digitalWrite(rled, r ? HIGH : LOW);
}

void updateOLED(const char* stateHeader, const char* stateDetail, float dist) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Header banner
  display.setTextSize(1);
  display.setCursor(4, 2);
  display.print("INTRUSION MONITOR");
  display.drawLine(0, 13, 127, 13, SSD1306_WHITE);

  // Real-time telemetry
  display.setCursor(4, 20);
  display.printf("Range: %.1f cm", dist);

  display.drawLine(0, 34, 127, 34, SSD1306_WHITE);

  // Target status condition
  display.setTextSize(1);
  display.setCursor(4, 40);
  display.print(stateHeader);

  display.setCursor(4, 52);
  display.print(stateDetail);

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(gled, OUTPUT);
  pinMode(yled, OUTPUT);
  pinMode(rled, OUTPUT);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode(pir, INPUT);
  pinMode(ir, INPUT);

  // Initialize LEDC PWM channel for ESP32 buzzer
  ledcSetup(BUZZER_CH, 2000, 8);
  ledcAttachPin(buzzer, BUZZER_CH);
  buzzerTone(0);

  setLeds(false, false, false);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 24);
  display.println(F("SYSTEM BOOTING..."));
  display.display();
  delay(1500);


  Serial.println(" Task 4: Sensor Fusion Intrusion Detection System ");
  Serial.printf (" Threshold: %.1f cm | PIR: GPIO %d | IR: GPIO %d\n", D_security, pir, ir);
 
}

void loop() {
  bool pirState = motionDetected(pir);
  bool irBroken = isObjectDetected(ir); // true when beam is broken (LOW)
  float dist    = readUltrasonicDistance(trig, echo);

  // 1. CONFIRMED INTRUSION: PIR = HIGH AND IR = LOW AND Distance <= D_security
  if (pirState && irBroken && (dist <= D_security)) {
    updateOLED("STATE: CRITICAL", "STATUS: ALERT!", dist);
    printf("State: CONFIRMED | PIR: 1 | IR: 1 | Dist: %5.1f cm -> Siren + Red Strobe\n", dist);

    buzzerTone(2200);
    setLeds(false, false, true);
    delay(100);

    buzzerTone(1800);
    setLeds(false, false, false);
    delay(100);
  }
  // 2. SECURE: PIR = LOW AND IR = HIGH AND Distance > D_security
  else if (!pirState && !irBroken && (dist > D_security)) {
    updateOLED("STATE: NORMAL", "PERIMETER SECURE", dist);
    printf("State: SECURE    | PIR: 0 | IR: 0 | Dist: %5.1f cm -> Green ON\n", dist);

    buzzerTone(0);
    setLeds(true, false, false);
    delay(200);
  }
  // 3. POSSIBLE INTRUSION: PIR = HIGH OR IR = LOW
  else if (pirState || irBroken) {
    updateOLED("STATE: WARNING", "POSSIBLE INTRUSION", dist);
    printf("State: POSSIBLE  | PIR: %d | IR: %d | Dist: %5.1f cm -> Yellow Flash\n",
           pirState, irBroken, dist);

    setLeds(false, true, false);
    buzzerTone(1200);
    delay(150);

    setLeds(false, false, false);
    buzzerTone(0);
    delay(150);
  }
}