# Smart Home Security System (Wokwi Simulation)

a simple and quick set up for a smart security system. A professional IoT simulation project built using ESP32 on Wokwi and VS Code.

## Overview
This system simulates a smart home security solution that monitors:
- Motion detection using PIR sensor
- Temperature and humidity using DHT22
- Alarm activation via buzzer
- Visual alerts using LEDs
- Real-time environmental display on 16x2 I2C LCD

## Features
### Security
- Detects unauthorized movement
- Activates buzzer alarm
- Red LED warning signal

### Environmental Monitoring
- Displays live temperature
- Displays humidity levels
- Alerts when temperature exceeds threshold

### Smart Status System
- Green LED = Safe
- Red LED = Alert
- LCD shows system status
- Serial monitor logs for debugging

## Components Used
- ESP32 DevKit
- PIR Motion Sensor
- DHT22 Sensor
- 16x2 I2C LCD
- Buzzer
- Red LED
- Green LED
- Resistors
- Breadboard wiring

## Software Stack
- Wokwi Simulator
- VS Code
- PlatformIO
- Arduino Framework
- Git & GitHub

## Project Structure
smart-home-security-system/
│
├── src/
│   └── main.cpp
├── diagram.json
├── wokwi.toml
├── platformio.ini
├── libraries.txt
└── README.md

## How to Run
1. Open in VS Code
2. Launch Wokwi simulation
3. Upload code
4. Monitor output