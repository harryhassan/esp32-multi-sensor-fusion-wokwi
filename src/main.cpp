#include <Arduino.h>

//Ultrasonic Pin Definitions
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

//Visual Indicator Pin Definitions
const int LED_GREEN = 19;
const int LED_YELLOW = 21;
const int LED_RED = 22;

//Audio Indicator Pin & PWM Setup
const int BUZZER_PIN = 23;
const int BUZZER_CHANNEL = 0;

//Roll number: 512606 -> D_stop = 15 + (512606 % 10) = 21 cm
const float D_STOP = 21.0;


void playBuzzer(int frequency) {
  if (frequency > 0) {
    ledcWriteTone(BUZZER_CHANNEL, frequency);
  } else {
    ledcWriteTone(BUZZER_CHANNEL, 0);
  }
}

void stopBuzzer() {
  ledcWriteTone(BUZZER_CHANNEL, 0);
}

float readUltrasonicDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return 400.0; // Timeout / out of range
  }
  return duration * 0.0343 / 2.0;
}

void setLEDs(bool green, bool yellow, bool red) {
  digitalWrite(LED_GREEN, green ? HIGH : LOW);
  digitalWrite(LED_YELLOW, yellow ? HIGH : LOW);
  digitalWrite(LED_RED, red ? HIGH : LOW);
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  //Initialize LEDC PWM channel for Buzzer
  ledcSetup(BUZZER_CHANNEL, 2000, 8);
  ledcAttachPin(BUZZER_PIN, BUZZER_CHANNEL);
  stopBuzzer();

  setLEDs(false, false, false);

  Serial.println(" Task 3: Distance-Based Parking Assistant         ");
  Serial.printf (" Roll Number: 512606 | D_stop: %.1f cm\n", D_STOP);
 
}

void loop() {
  float distance = readUltrasonicDistance(TRIG_PIN, ECHO_PIN);

  if (distance > (D_STOP + 30.0)) {
    // SAFE State (> 51 cm): Green ON, Audio OFF
    setLEDs(true, false, false);
    stopBuzzer();
    printf("Dist: %5.1f cm | State: SAFE          | Green ON  | Audio: OFF\n", distance);
    delay(200);
  }
  else if (distance > (D_STOP + 15.0) && distance <= (D_STOP + 30.0)) {
    //CAUTION State (36 cm - 51 cm): Yellow ON, Slow Beep (1 Hz)
    setLEDs(false, true, false);
    printf("Dist: %5.1f cm | State: CAUTION       | Yellow ON | Audio: Slow Beep (1Hz)\n", distance);
    playBuzzer(1000);
    delay(250);
    stopBuzzer();
    delay(250);
  }
  else if (distance > D_STOP && distance <= (D_STOP + 15.0)) {
    //WARNING State (21 cm - 36 cm): Red ON, Fast Beep (5 Hz)
    setLEDs(false, false, true);
    printf("Dist: %5.1f cm | State: WARNING       | Red ON    | Audio: Fast Beep (5Hz)\n", distance);
    playBuzzer(1500);
    delay(50);
    stopBuzzer();
    delay(50);
  }
  else {
    //CRITICAL STOP State (<= 21 cm): All LEDs Flashing, Continuous 2 kHz Alarm
    printf("Dist: %5.1f cm | State: CRITICAL STOP | Flashing  | Audio: Continuous (2kHz)\n", distance);
    playBuzzer(2000);
    setLEDs(true, true, true);
    delay(100);
    setLEDs(false, false, false);
    delay(100);
  }
}