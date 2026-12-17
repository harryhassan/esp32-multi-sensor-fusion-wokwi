# ESP32 Analog Fluid Tank-Level Monitor (ADC & Threshold Alarm)

> Part of the **ESP32 Multi-Sensor Fusion & Intelligent Control** repository (see `main` for the full sensor-fusion system).

## Problem Statement
Interface a potentiometer with the ESP32 12-bit ADC (`0-4095`, `0-3.3 V`) to simulate a continuous industrial fluid tank-level sensor. Calibrate the raw ADC reading into voltage and percentage level, and trigger a visual/audio alarm when the tank level crosses a configurable threshold.

## Simulation Outputs
![Tank Normal State](docs/images/tank-normal-state.png)
![Tank Alarm Triggered](docs/images/tank-alarm-triggered.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
