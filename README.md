# ESP32 Smart Room Climate & Lighting PWM Controller

> Part of the **ESP32 Multi-Sensor Fusion & Intelligent Control** repository (see `main` for the full sensor-fusion system).

## Problem Statement
Design a smart room automation controller using a **DHT22** temperature/humidity sensor, **LDR** ambient light sensor, and **PIR** occupancy sensor. Modulate cooling fan speed and room lighting intensity using **ESP32 LEDC PWM** based on occupancy, temperature thresholds, and ambient light levels.

## Simulation Outputs
![Wokwi Circuit](docs/images/circuit-wokwi.png)
![Unoccupied State](docs/images/case-unoccupied.png)
![Hot and Dark State](docs/images/case-hot-dark.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)
