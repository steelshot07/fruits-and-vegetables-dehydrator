# Automated Food Dehydrator (ESP32)

## Overview
This project implements an intelligent food dehydrator using ESP32 with real-time temperature and humidity monitoring.

## Features
- Tray-level humidity sensing
- Adaptive fan control
- WiFi-based monitoring (SoftAP)
- Low-cost implementation

---

## Hardware Components & Cost

| Component                         | Qty | Cost (₹) | Total (₹) |
|----------------------------------|-----|----------|----------|
| ESP32-S3 Dev Board               | 1   | 1500      | 1500      |
| SHT31 Temperature Sensor         | 2   | 250      | 500      |
| 2-Channel Relay Module (5V)      | 1   | 120      | 120      |
| 12V DC Adapter (2A)              | 1   | 250      | 250      |
| Buck Converter (LM2596)          | 1   | 80       | 80       |
| AMS1117 3.3V Regulator Module    | 1   | 30       | 30       |
| 12V DC Fan                       | 2   | 120      | 240      |
| Breadboard + Jumper Wires        | 1   | 150      | 150      |
| DC Barrel Jack Adapter           | 1   | 40       | 40       |
| **Total Cost**                   |     |          | **₹2960** |

---

## Working
Each tray has a dedicated sensor and fan. The system reads humidity and activates the corresponding fan independently.

- High humidity → Fan ON  
- Low humidity → Fan OFF  
- Independent control for each tray  

---

## System Architecture
- Input: Temperature & Humidity Sensors (SHT31)
- Processing: ESP32 Microcontroller
- Output: Fans (via Relay Module)
- Power: 12V Adapter + Buck Converter + Regulator

---

## Code
See `/main.ino`

---

## Future Scope
- AI-based drying optimization
- Cloud integration
- Mobile app monitoring
- Multi-zone expansion
- PID-based control system
