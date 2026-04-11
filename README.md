<div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=28&duration=3000&pause=1000&color=00A86B&center=true&vCenter=true&width=700&lines=🌱+Smart+Irrigation+System;IoT+%7C+ESP8266+%7C+Blynk+%7C+OpenWeatherMap;Automated+%7C+Efficient+%7C+Intelligent" alt="Typing SVG" />

<br/>

[![IoT](https://img.shields.io/badge/Project-IoT_Embedded_System-0090FF?style=for-the-badge&logo=internet-explorer&logoColor=white)](https://github.com/)
[![ESP8266](https://img.shields.io/badge/MCU-ESP8266_NodeMCU-00A86B?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Blynk](https://img.shields.io/badge/Platform-Blynk_IoT_v2-23C244?style=for-the-badge)](https://blynk.io/)
[![OpenWeather](https://img.shields.io/badge/API-OpenWeatherMap-EB6E4B?style=for-the-badge)](https://openweathermap.org/)
[![Arduino IDE](https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/en/software)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

<br/>

> **An IoT-based smart irrigation system** that automates plant watering using real-time soil moisture readings, rain sensor input, and live weather forecasts — making irrigation smarter, more efficient, and completely hands-free.

<br/>

![Status](https://img.shields.io/badge/Status-✅_Complete-brightgreen?style=flat-square)
![Course](https://img.shields.io/badge/Course-IA3_Embedded_Systems-blueviolet?style=flat-square)
![College](https://img.shields.io/badge/Institution-Karunya_Institute_of_Technology_and_Sciences-orange?style=flat-square)

</div>

---

## 📌 Overview

This project presents a **Smart Irrigation System** built on the **ESP8266 NodeMCU** microcontroller. It reads soil moisture and environmental data from on-board sensors, fetches live weather conditions from the **OpenWeatherMap API**, and streams everything to a **Blynk IoT dashboard** for real-time remote monitoring and manual override.

The system operates in two modes:

| Mode | Description |
|:---:|---|
| 🔵 **Manual** | User controls the water pump directly via the Blynk mobile/web app |
| 🟢 **Auto** | System autonomously decides when to irrigate based on sensor data + weather forecast |

---

## 🎯 Key Features

| # | Feature | Description |
|---|---|---|
| 1 | 🌱 Soil Moisture Monitoring | Reads ADC value and maps to a 0–100% scale |
| 2 | 🌧️ Rain Detection | Digital rain sensor prevents over-irrigation during rainfall |
| 3 | ☁️ Weather Forecast Integration | Fetches live conditions from OpenWeatherMap REST API |
| 4 | 🔁 Automatic Irrigation Logic | Multi-condition decision engine manages pump autonomously |
| 5 | 📱 Remote Manual Control | Override and control pump via Blynk mobile/web app |
| 6 | 📊 Real-Time Dashboard | Live gauges and displays for all sensor + weather data |
| 7 | 🌡️ Temperature & Humidity | DHT11 readings streamed to dashboard every second |

---

## 🖼️ Project Showcase

### 📐 Circuit Diagram
<div align="center">
<img src="docs/smart_irrigation_circuit.png" alt="Smart Irrigation Circuit Diagram" width="860"/>
</div>

<br/>

### 🏗️ System Architecture &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; 🔀 System Flowchart
<div align="center">
<img src="docs/smart_irrigation_iot_architecture.svg" alt="IoT System Architecture" width="420"/>
&nbsp;&nbsp;&nbsp;&nbsp;
<img src="docs/smart_irrigation_flowchart.svg" alt="System Flowchart" width="380"/>
</div>

<br/>

### 💻 Code Snippet &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; 🌐 Blynk Web Dashboard
<div align="center">
<img src="images/code_snippet.png" alt="Arduino Code Snippet" width="420"/>
&nbsp;&nbsp;&nbsp;&nbsp;
<img src="images/desktop_web_ui.png" alt="Blynk Web UI Dashboard" width="420"/>
</div>

---

## 🧩 Hardware & Software

### 🔌 Hardware Components

| Component | Specification | Purpose |
|---|---|---|
| ESP8266 NodeMCU | V3 (ESP-12E) | Main microcontroller + built-in WiFi |
| Soil Moisture Sensor | Resistive / Capacitive | Measures soil water content (analog) |
| Rain Sensor Module | YL-83 / FC-37 | Detects active rainfall (digital) |
| DHT11 Sensor | ±2°C / ±5% RH | Ambient temperature & humidity |
| Relay Module | 5V, Single Channel, Active-Low | Switches the water pump on/off |
| DC Water Pump | 5V / 12V | Delivers water to plants |
| Jumper Wires & Breadboard | — | Prototyping connections |
| USB / 5V Power Supply | — | Powers NodeMCU and sensors |

### 🌐 Software & Services

| Tool / Service | Version | Purpose |
|---|---|---|
| Arduino IDE | 2.x | Code development and firmware upload |
| Blynk IoT | v2.0+ | Cloud dashboard + mobile/web app |
| OpenWeatherMap API | Current Weather | Live weather forecast queries |
| ArduinoJson | 6.21.5 | JSON parsing of API response |
| ESP8266 Board Package | 3.1.2 | ESP8266 hardware support for Arduino IDE |

---

## 🔗 Pin Configuration

```
ESP8266 NodeMCU    →    Component               Signal Type
──────────────────────────────────────────────────────────────
A0                 →    Soil Moisture Sensor    Analog Input
D5  (GPIO14)       →    Rain Sensor             Digital Input
D4  (GPIO2)        →    DHT11 Data Pin          Digital (1-Wire)
D2  (GPIO4)        →    Relay Module (IN)       Digital Output
3.3V / 5V, GND    →    All sensors & relay     Power
```

---

## ⚙️ How It Works

### Decision Engine (Auto Mode)

```
                 ┌──────────────────────┐
                 │   ESP8266 NodeMCU    │◄─── WiFi / Internet
                 └──────────┬───────────┘
                            │
         ┌──────────────────┼─────────────────┐
         ▼                  ▼                  ▼
   [Soil Moisture]    [Rain Sensor]         [DHT11]
   Sensor  (A0)      Sensor (D5)          Sensor (D4)
         │                  │                  │
         └──────────────────┼──────────────────┘
                            │ every 1s
                   ┌────────▼────────┐
                   │  Decision Logic │◄──── OpenWeatherMap API
                   │   (Auto Mode)   │      (every 30s)
                   └────────┬────────┘
                            │
               ┌────────────┴────────────┐
               ▼                         ▼
        [Relay → Pump]            [Blynk Dashboard]
         Actuator                  Web + Mobile App
```

### Auto Mode Logic

```python
IF rain_sensor == DETECTED:
    pump = OFF                   # Active rainfall → no watering needed

ELSE IF soil_moisture < 40%  AND  weather_condition != "Rain":
    pump = ON                    # Dry soil + no rain forecast → irrigate

ELSE:
    pump = OFF                   # Soil is moist or rain coming → hold
```

---

## 📊 Blynk Virtual Pin Mapping

| Virtual Pin | Signal | Direction | Widget Suggestion |
|---|---|---|---|
| V0 | Soil Moisture (%) | ESP → Blynk | Gauge |
| V1 | Temperature (°C) | ESP → Blynk | Value Display |
| V2 | Humidity (%) | ESP → Blynk | Value Display |
| V3 | Rain Status (0/1) | ESP → Blynk | LED Indicator |
| V4 | Pump Control (Manual) | Blynk → ESP | Button |
| V5 | Mode Switch (0=Manual, 1=Auto) | Blynk → ESP | Switch |
| V6 | Weather Temperature (°C) | ESP → Blynk | Value Display |
| V7 | Weather Condition (text) | ESP → Blynk | Label |

---

## ⏱️ System Parameters

| Parameter | Value |
|---|---|
| Soil Moisture Threshold | **40%** (below → pump ON in auto) |
| Sensor Update Interval | **1 second** |
| Weather API Fetch Interval | **30 seconds** |
| Serial Baud Rate | **9600 bps** |
| Relay Logic | **Active-LOW** (HIGH = OFF, LOW = ON) |

---

## 🚀 Getting Started

### Step 1 — Install Libraries

In **Arduino IDE → Sketch → Include Library → Manage Libraries**, search and install:

```
BlynkSimpleEsp8266    (Blynk by Volodymyr Shymanskyy  v1.3.2)
DHT sensor library    (Adafruit                        v1.4.6)
Adafruit Unified Sensor (Adafruit                     v1.1.14)
ArduinoJson           (by Benoit Blanchon              v6.21.5)
```

> The `ESP8266WiFi`, `ESP8266HTTPClient`, and `WiFiClient` libraries are bundled with the ESP8266 board package — no separate install needed.

### Step 2 — Install ESP8266 Board Package

Go to **File → Preferences → Additional Board Manager URLs** and add:

```
http://arduino.esp8266.com/stable/package_esp8266com_index.json
```

Then **Tools → Board → Boards Manager** → search **ESP8266** → Install.

Select: **Tools → Board → NodeMCU 1.0 (ESP-12E Module)**

### Step 3 — Configure Credentials

Open `code/smart_irrigation.ino` and replace all placeholders:

```cpp
// WiFi credentials
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Blynk
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

// OpenWeatherMap
String apiKey = "YOUR_OPENWEATHER_API_KEY";
String city   = "YourCity";
```

### Step 4 — Set Up Blynk Dashboard

1. Go to [blynk.cloud](https://blynk.cloud/) and create a new **Template**
2. Add widgets linked to the virtual pins in the table above
3. Copy your **Auth Token** into the sketch

### Step 5 — Upload & Monitor

```
1. Connect NodeMCU to PC via USB
2. Select correct COM port: Tools → Port → COMx
3. Click Upload ▶
4. Open Serial Monitor at 9600 baud to view live logs
5. Open Blynk app / web dashboard to monitor and control
```

---

## 🔘 Operating Modes

### 🔵 Manual Mode (`V5 = 0`)
The user directly controls the water pump via the **Pump Control button (V4)** in the Blynk app. All automatic logic is fully bypassed. Ideal for testing and overrides.

### 🟢 Auto Mode (`V5 = 1`)
The ESP8266 autonomously makes irrigation decisions every second based on:
1. **Real-time soil moisture** from the ADC sensor
2. **Rain sensor state** — active rain immediately stops the pump
3. **Live weather condition** from OpenWeatherMap — prevents watering if rain is forecast

---

## 📁 Project Structure

```
Smart-Irrigation-System/
│
├── code/
│   └── smart_irrigation.ino          ← Main Arduino sketch (ESP8266)
│
├── docs/
│   ├── smart_irrigation_circuit.png  ← Full wiring & circuit diagram
│   ├── smart_irrigation_iot_architecture.svg  ← IoT system architecture
│   └── smart_irrigation_flowchart.svg         ← Decision flow diagram
│
├── images/
│   ├── code_snippet.png              ← Arduino code screenshot
│   └── desktop_web_ui.png            ← Blynk web dashboard screenshot
│
├── README.md                         ← Project documentation (this file)
├── requirements.txt                  ← Library & board dependencies
└── LICENSE                           ← MIT License
```

---

## 🌍 Applications

- 🌾 **Smart Agriculture** — Autonomous crop field irrigation
- 🏡 **Home Garden Automation** — Hands-free lawn and garden watering
- 🏛️ **Greenhouse Management** — Precision humidity and watering control
- 💧 **Water Conservation** — Prevents over-watering and runoff waste
- 🌱 **Urban / Vertical Farming** — Space-efficient automated grow systems

---

## ⚠️ Known Limitations

- Requires a **stable WiFi connection** for Blynk communication and weather API calls
- **DHT11 accuracy**: ±2°C temperature, ±5% relative humidity
- Resistive soil sensors **degrade over time** — use capacitive sensors for long-term deployment
- **OpenWeatherMap free tier**: 1,000 API calls/day limit (~every 86 seconds minimum prudently)

---

## 🚀 Future Enhancements

- [ ] 🤖 AI/ML-based irrigation prediction using historical soil & weather data
- [ ] 🔔 Push notifications for critical soil moisture alerts
- [ ] ☀️ Solar-powered deployment for off-grid usage
- [ ] 📈 Long-term data logging to Google Sheets or Firebase
- [ ] 🗓️ Scheduled irrigation time slots (morning/evening)
- [ ] 📍 Multi-zone irrigation with independent relay control per zone
- [ ] 🌊 Water flow sensor for usage monitoring

---

## 👨‍💻 Team

<div align="center">

| Member | Role |
|:---:|:---:|
| **Abin Shaji Thomas** | Hardware Design · Firmware Development · IoT Integration |
| **Rohith Zacharias** | Circuit Design · System Architecture · Testing |

**IA3 Embedded Systems Project**  
Department of Computer Science and Engineering  
**Karunya Institute of Technology and Sciences**

</div>

---

## 📜 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for full details.

---

<div align="center">

**⭐ Star this repo if you found it useful! ⭐**

<br/>

![IoT](https://img.shields.io/badge/IoT-ESP8266-00A86B?style=flat-square&logo=arduino)
![Blynk](https://img.shields.io/badge/Cloud-Blynk_v2-23C244?style=flat-square)
![OpenWeather](https://img.shields.io/badge/API-OpenWeatherMap-EB6E4B?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)

<br/>

*Made with ❤️ at Karunya Institute of Technology and Sciences*

</div>
