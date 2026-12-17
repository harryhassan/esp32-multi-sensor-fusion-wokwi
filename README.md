# ESP32 Multi-Sensor Fusion & Intelligent Control (Wokwi)

A suite of ESP32 embedded sensing, ADC calibration, PWM actuation, and multi-sensor fusion systems built with **PlatformIO** and simulated in **Wokwi**.

> **Branch Overview:** This repository uses dedicated branches for progressive sensor-control implementations:
> - `main` — **Multi-Sensor Fusion Intrusion Detection System** (PIR + IR + HC-SR04 + I2C OLED + LEDs + Buzzer)
> - [`variant/tank-level-adc-alarm`](../../tree/variant/tank-level-adc-alarm) — **Analog Fluid Tank-Level Monitor** (12-bit ADC + Threshold Alarm)
> - [`variant/smart-room-pwm-control`](../../tree/variant/smart-room-pwm-control) — **Smart Room Climate & Lighting Controller** (DHT22 + LDR + PIR + PWM)
> - [`variant/ultrasonic-parking-assistant`](../../tree/variant/ultrasonic-parking-assistant) — **Ultrasonic Distance Parking Assistant** (HC-SR04 + Multi-Tier Audio/Visual Alerts)

---

## Problem Statement
Single sensors are prone to false positives (e.g., PIR motion sensors triggered by warm air currents, or IR obstacle sensors triggered by dust). Design and implement a **multi-sensor fusion intrusion-detection system** on the ESP32 that combines passive infrared motion (`PIR`), optical beam-break (`IR`), and spatial distance (`HC-SR04`) telemetry to classify the perimeter into **SECURE**, **POSSIBLE INTRUSION**, and **CONFIRMED INTRUSION** states, with real-time I2C OLED status reporting, LED indicators, and PWM siren alerts.

---

## Fusion State Machine

| System State | Sensor Fusion Logic | Actuation Response |
| :--- | :--- | :--- |
| **SECURE** | `PIR == LOW` AND `IR == HIGH` AND `Distance > 100 cm` | Green LED ON; OLED: `PERIMETER SECURE` |
| **POSSIBLE INTRUSION** | `PIR == HIGH` OR `IR == LOW` (partial trigger) | Yellow LED Flashing; Intermittent Buzzer |
| **CONFIRMED INTRUSION** | `PIR == HIGH` AND `IR == LOW` AND `Distance <= 100 cm` | Red LED Strobe; Continuous Dual-Tone Siren; OLED: `ALERT!` |

---

## Hardware & Pinout

| Component | ESP32 Pin | Purpose |
| :--- | :--- | :--- |
| HC-SR04 Ultrasonic | `GPIO 5` (TRIG), `GPIO 18` (ECHO) | Spatial distance measurement (`0.0343 cm/us`) |
| PIR Motion Sensor | `GPIO 13` | Human motion detection (`HIGH` = motion) |
| IR Obstacle Sensor | `GPIO 12` | Optical beam-break (`LOW` = obstacle) |
| SSD1306 OLED (128x64) | `GPIO 21` (SDA), `GPIO 22` (SCL) | Real-time telemetry & alert display (`0x3C`) |
| Status LEDs | `GPIO 19` (Green), `GPIO 2` (Yellow), `GPIO 4` (Red) | Visual perimeter state indicators |
| Piezo Buzzer (LEDC PWM) | `GPIO 23` | Dual-tone alarm & warning beeps |

---

## Simulation Screenshots

### Wokwi Circuit & Idle State
![Wokwi Circuit](docs/images/circuit-wokwi-idle.png)

### Perimeter Secure State
![Perimeter Secure](docs/images/state-secure.png)

### Possible Intrusion (Single-Sensor Trigger)
![Possible Intrusion](docs/images/state-possible-intrusion.png)

### Confirmed Intrusion (All Sensors Triggered)
![Confirmed Intrusion](docs/images/state-confirmed-intrusion.png)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)

---

## Build & Simulate
```bash
# Build firmware with PlatformIO
pio run

# Open in VS Code with Wokwi extension and start simulation via wokwi.toml
```
