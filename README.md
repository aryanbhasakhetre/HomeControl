# 🏠 IoT Smart Home Control & Sensor Suite

A multi-sensor IoT system for home automation and environment monitoring, built on Arduino. Monitors **gas levels** and **temperature/humidity** in real-time, triggers automated alerts and appliance control, and includes a **bat swing speed sensor** module for sports analytics.

---

## 📸 Demo

> *Add photos of your hardware setup here*

---

## 🧠 System Overview

```
┌─────────────────────────────────────────┐
│           Arduino Uno / Nano            │
│                                         │
│  MQ-135 (Gas) ──────────► Alert Buzzer  │
│  DHT11 (Temp/Humidity) ─► Relay Module  │
│  MPU6050 (Swing Speed) ─► Serial Log    │
│                                         │
│  Serial Monitor / Bluetooth ──► Phone   │
└─────────────────────────────────────────┘
```

---

## 🛠️ Components

| Component | Purpose |
|-----------|---------|
| Arduino Uno | Main microcontroller |
| MQ-135 Gas Sensor | Detects LPG, smoke, CO2 |
| DHT11 | Temperature & Humidity |
| MPU6050 | Swing speed (acceleration magnitude) |
| Relay Module (5V) | Controls fan/light automatically |
| Active Buzzer | Gas alert alarm |
| 16x2 LCD (I2C) | Display readings |

---

## 📂 Project Structure

```
iot-home-control/
├── home_monitor/
│   └── home_monitor.ino      # Gas + Temp monitoring + relay control
├── bat_swing_sensor/
│   └── bat_swing.ino         # Swing speed logger using MPU6050
└── README.md
```

---

## ⚡ Getting Started

### Prerequisites
- Arduino IDE
- Libraries: `DHT sensor library` by Adafruit, `LiquidCrystal_I2C`, `Wire.h`, `MPU6050`

### Upload
1. Open `home_monitor/home_monitor.ino`
2. Install required libraries via Library Manager
3. Upload to Arduino Uno
4. Open Serial Monitor at 9600 baud to see live readings

---

## 📌 Key Features
- Real-time gas level monitoring with buzzer alert above threshold
- Temperature-based automatic fan control via relay
- LCD display of all sensor readings
- Bat swing speed logging via IMU — peak G-force recorded per swing

---

## 🔮 Future Improvements
- Add ESP8266 for WiFi and ThingSpeak cloud dashboard
- Push notifications to phone via Telegram Bot API
- Add flame sensor for fire detection
- Log swing data to SD card for performance analysis

---

## 👤 Author

**Aryan Bhasakhetre**
B.E. EXTC — Atharva College of Engineering, Mumbai
[LinkedIn](https://linkedin.com/in/aryanbhasakhetre) | [GitHub](https://github.com/aryanbhasakhetre)

---

## 📄 License
MIT License
