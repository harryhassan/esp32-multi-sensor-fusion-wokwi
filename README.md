# ESP32 Ultrasonic Distance Parking Assistant

> Part of the **ESP32 Multi-Sensor Fusion & Intelligent Control** repository (see `main` for the full sensor-fusion system).

## Problem Statement
Develop a distance-based parking assistant using the **HC-SR04** ultrasonic sensor on the ESP32. Classify proximity into four zones (**SAFE**, **CAUTION**, **WARNING**, **CRITICAL STOP**) around a configurable stopping threshold and generate graduated LED and PWM buzzer alerts.

## Simulation Outputs
![Safe Zone](docs/images/state-safe.png)
![Caution Zone](docs/images/state-caution.png)
![Warning Zone](docs/images/state-warning.png)
![Critical Stop](docs/images/state-critical-stop.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
