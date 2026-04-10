<div align="center">

# 🌱 Smart Irrigation System using IoT

[![IoT](https://img.shields.io/badge/Project-IoT-0090FF?style=for-the-badge&logo=internet-explorer)](https://github.com/)
[![ESP8266](https://img.shields.io/badge/Controller-ESP8266-00A86B?style=for-the-badge&logo=arduino)](https://www.arduino.cc/)
[![Blynk](https://img.shields.io/badge/Platform-Blynk-23C244?style=for-the-badge)](https://blynk.io/)
[![OpenWeather](https://img.shields.io/badge/API-OpenWeather-EB6E4B?style=for-the-badge)](https://openweathermap.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)
[![Arduino IDE](https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino)](https://www.arduino.cc/en/software)

> An IoT-based smart irrigation system that automates watering using real-time sensor data, rain detection, and cloud weather forecasts — ensuring efficient water usage through intelligent decision-making.

</div>

---

## 📌 Overview

This project presents a **Smart Irrigation System** built on the **ESP8266 NodeMCU** microcontroller. It reads soil moisture and environmental data from sensors, fetches live weather conditions from the **OpenWeatherMap API**, and sends everything to a **Blynk IoT dashboard** for real-time monitoring and remote control.

The system operates in two modes:
- **Manual Mode** — User controls the water pump directly via the mobile app
- **Auto Mode** — The system autonomously decides when to irrigate based on sensor readings and weather data

---

## 🎯 Features

| Feature | Description |
|---|---|
| 🌱 Soil Moisture Monitoring | Reads ADC value and maps to percentage |
| 🌧️ Rain Detection | Digital rain sensor prevents over-irrigation |
| ☁️ Weather Forecast Integration | Fetches live weather from OpenWeatherMap API |
| 🔁 Automatic Irrigation Control | Smart logic decides pump state in Auto Mode |
| 📱 Remote Manual Control | Control pump via Blynk mobile app |
| 📊 Real-Time Dashboard | Live display of all sensor and weather data |
| 🌡️ Temp & Humidity Monitoring | DHT11 readings sent to dashboard |

---

## 🧩 Components Used

### 🔌 Hardware

| Component | Specification | Purpose |
|---|---|---|
| ESP8266 NodeMCU | V3 | Main microcontroller + WiFi |
| Soil Moisture Sensor | Capacitive / Resistive | Measures soil water content |
| Rain Sensor Module | YL-83 / FC-37 | Detects rainfall |
| DHT11 Sensor | Temperature & Humidity | Environmental monitoring |
| Relay Module | 5V, Single Channel | Controls water pump |
| Water Pump | DC 5V/12V | Irrigation pump |
| Jumper Wires & Breadboard | — | Connections |

### 🌐 Software & Services

| Tool | Purpose |
|---|---|
| Arduino IDE | Code development and upload |
| Blynk IoT (v2.0+) | Dashboard + Mobile App |
| OpenWeatherMap API | Live weather forecast |
| ArduinoJson Library | JSON parsing |

---

## 🔗 Pin Configuration

```
ESP8266 NodeMCU    →    Component
──────────────────────────────────
A0                 →    Soil Moisture Sensor (Analog OUT)
D5 (GPIO14)        →    Rain Sensor (Digital OUT)
D4 (GPIO2)         →    DHT11 Data Pin
D2 (GPIO4)         →    Relay Module (IN)
3.3V / 5V, GND    →    Power to all sensors
```

---

## ⚙️ Working Principle

```
                ┌─────────────────┐
                │  ESP8266 NodeMCU │
                └────────┬────────┘
                         │
         ┌───────────────┼───────────────┐
         ▼               ▼               ▼
   [Soil Moisture]  [Rain Sensor]    [DHT11]
   [Sensor - A0]   [Sensor - D5]   [Sensor - D4]
         │               │               │
         └───────────────┼───────────────┘
                         │
                  ┌──────▼──────┐
                  │  Decision   │◄──── OpenWeather API
                  │   Logic     │      (Rain Forecast)
                  └──────┬──────┘
                         │
               ┌─────────┴──────────┐
               ▼                    ▼
          [Relay → Pump]     [Blynk Dashboard]
          (Actuator)         (Mobile App)
```

### Decision Logic (Auto Mode)

```python
IF rain_detected:
    pump = OFF
ELSE:
    IF soil_moisture < 40% AND weather_condition != "Rain":
        pump = ON
    ELSE:
        pump = OFF
```

---

## 📊 Blynk Virtual Pin Mapping

| Virtual Pin | Data | Direction |
|---|---|---|
| V0 | Soil Moisture (%) | ESP → Blynk |
| V1 | Temperature (°C) | ESP → Blynk |
| V2 | Humidity (%) | ESP → Blynk |
| V3 | Rain Status (0/1) | ESP → Blynk |
| V4 | Pump Control (Manual) | Blynk → ESP |
| V5 | Mode Switch (0=Manual, 1=Auto) | Blynk → ESP |
| V6 | Weather Temperature | ESP → Blynk |
| V7 | Weather Condition | ESP → Blynk |

---

## ⏱️ System Parameters

| Parameter | Value |
|---|---|
| Soil Moisture Threshold | 40% |
| Sensor Update Interval | 1 second |
| Weather API Update Interval | 30 seconds |
| Serial Baud Rate | 9600 |

---

## 🚀 Getting Started

### 1. Prerequisites

Install these Arduino libraries via **Sketch → Include Library → Manage Libraries**:

```
- ESP8266WiFi        (bundled with ESP8266 Board Package)
- BlynkSimpleEsp8266 (Blynk by Volodymyr Shymanskyy)
- DHT sensor library (by Adafruit)
- ESP8266HTTPClient  (bundled with ESP8266 Board Package)
- ArduinoJson        (by Benoit Blanchon)
```

### 2. Board Setup in Arduino IDE

- Install ESP8266 board: **File → Preferences → Additional Board URLs**
  ```
  http://arduino.esp8266.com/stable/package_esp8266com_index.json
  ```
- Select board: **Tools → Board → NodeMCU 1.0 (ESP-12E Module)**
- Select port: **Tools → Port → COMx**

### 3. Configure Credentials

Open `code/smart_irrigation.ino` and update:

```cpp
// WiFi
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Blynk
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

// OpenWeather
String apiKey = "YOUR_OPENWEATHER_API_KEY";
String city   = "YourCity";
```

### 4. Blynk Dashboard Setup

1. Create a new template in [Blynk Console](https://blynk.cloud/)
2. Add the following widgets:

| Widget | Virtual Pin | Label |
|---|---|---|
| Gauge / Value Display | V0 | Soil Moisture |
| Value Display | V1 | Temperature |
| Value Display | V2 | Humidity |
| LED / Label | V3 | Rain Status |
| Button | V4 | Pump Control |
| Switch | V5 | Mode (Auto/Manual) |
| Value Display | V6 | Weather Temp |
| Value Display | V7 | Weather Condition |

### 5. Upload & Run

1. Connect NodeMCU via USB
2. Click **Upload** in Arduino IDE
3. Open Serial Monitor at `9600 baud` to view logs
4. Open Blynk app to monitor and control

---

## 📸 Project Images

| Circuit Diagram | System Architecture | Flowchart |
|---|---|---|
| ![Circuit Diagram](docs/smart_irrigation_circuit.png) | ![Architecture](docs/smart_irrigation_iot_architecture.svg) | ![Flowchart](docs/smart_irrigation_flowchart.svg) |

| Code Snippet | Web UI Dashboard |
|---|---|
| ![Code Snippet](images/code_snippet.png) | ![Desktop Dashboard](images/desktop_web_ui.png) |

*(Note: Hardware setup and mobile UI screenshots will be added)*

---

## 🔘 Operating Modes

### 🔹 Manual Mode (`V5 = 0`)
The user directly controls the water pump through the Blynk mobile app using the pump button (V4). The auto-logic is bypassed entirely.

### 🔹 Auto Mode (`V5 = 1`)
The ESP8266 automatically decides irrigation based on:
- Real-time soil moisture reading
- Rain sensor input
- OpenWeatherMap weather condition

---

## 🌍 Applications

- 🌾 Smart Farming & Agriculture
- 🏡 Home Garden & Lawn Automation
- 🏛️ Greenhouse Management
- 💧 Water Conservation Projects
- 🌱 Urban Farming

---

## ⚠️ Limitations

- Requires a stable internet connection for weather API and Blynk
- DHT11 accuracy: ±2°C temperature, ±5% humidity
- Resistive soil sensors degrade over time (use capacitive for longevity)
- OpenWeatherMap free tier: 1000 calls/day limit

---

## 🚀 Future Improvements

- [ ] 🤖 AI/ML-based irrigation prediction using historical data
- [ ] 🔔 Push notifications for critical soil moisture levels
- [ ] ☀️ Solar-powered system for off-grid deployment
- [ ] 📈 Data logging to Google Sheets / Firebase
- [ ] 🗓️ Scheduled irrigation time slots
- [ ] 📍 Multi-zone irrigation support

---

## 📁 Project Structure

```
Smart-Irrigation-System/
│
├── code/
│   └── smart_irrigation.ino     ← Main Arduino sketch
│
├── docs/
│   ├── circuit_diagram.png      ← Wiring/circuit diagram
│   └── system_architecture.png  ← System block diagram
│
├── images/
│   ├── setup.jpg                ← Hardware setup photo
│   └── blynk_dashboard.jpg      ← Blynk dashboard screenshot
│
├── README.md                    ← Project documentation
├── requirements.txt             ← Library dependencies
└── LICENSE                      ← MIT License
```

---

## 🧑‍💻 Authors

**Abin Shaji Thomas**  
**Rohith Zacharias**

> IA3 Embedded Systems Project

---

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

<div align="center">

⭐ **Star this repo if you found it helpful!** ⭐

![IoT](https://img.shields.io/badge/Project-IoT-0090FF?style=flat-square)
![ESP8266](https://img.shields.io/badge/Controller-ESP8266-00A86B?style=flat-square)
![Blynk](https://img.shields.io/badge/Platform-Blynk-23C244?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)

</div>
