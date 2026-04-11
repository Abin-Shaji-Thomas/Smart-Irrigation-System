/*
 * ============================================================
 *  Smart Irrigation System using IoT
 * ============================================================
 *  Authors  : Abin Shaji Thomas
 *             Rohith Zacharias
 *  Course   : IA3 Embedded Systems
 *  Institute: Karunya Institute of Technology and Sciences
 *  Platform : ESP8266 NodeMCU
 *  IDE      : Arduino IDE
 *  Version  : 1.0.0
 * ============================================================
 *
 *  HARDWARE CONNECTIONS
 *  ─────────────────────────────────────────
 *  Soil Moisture Sensor → A0
 *  Rain Sensor          → D5
 *  DHT11 Sensor         → D4
 *  Relay Module         → D2
 *
 *  BLYNK VIRTUAL PINS
 *  ─────────────────────────────────────────
 *  V0  → Soil Moisture (%)
 *  V1  → Temperature (°C)
 *  V2  → Humidity (%)
 *  V3  → Rain Status
 *  V4  → Pump Control (Manual)
 *  V5  → Mode Switch (0=Manual, 1=Auto)
 *  V6  → Weather Temperature
 *  V7  → Weather Condition
 *
 *  DECISION LOGIC (Auto Mode)
 *  ─────────────────────────────────────────
 *  IF rain_detected:
 *      pump = OFF
 *  ELSE:
 *      IF soil_moisture < 40% AND no rain forecast:
 *          pump = ON
 *      ELSE:
 *          pump = OFF
 * ============================================================
 */

// ── Blynk Credentials ─────────────────────────────────────
// ⚠️  Replace with your own credentials from blynk.cloud
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

// ── Libraries ─────────────────────────────────────────────
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>

// ── WiFi Credentials ──────────────────────────────────────
// ⚠️  Replace with your own WiFi SSID and Password
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ── Pin Definitions ───────────────────────────────────────
#define SOIL_PIN  A0
#define RAIN_PIN  D5
#define RELAY_PIN D2
#define DHTPIN    D4
#define DHTTYPE   DHT11

DHT dht(DHTPIN, DHTTYPE);

// ── Operational State ─────────────────────────────────────
int pumpState = 0;   // 0 = OFF, 1 = ON
int mode      = 0;   // 0 = Manual, 1 = Auto

// ── OpenWeather API ───────────────────────────────────────
// ⚠️  Replace with your own API Key from openweathermap.org
String apiKey          = "YOUR_OPENWEATHER_API_KEY";
String city            = "Coimbatore";     // Change to your city
float  weatherTemp     = 0;
String weatherCondition = "Clear";

// ── Timing ────────────────────────────────────────────────
unsigned long lastSensorUpdate  = 0;
unsigned long lastWeatherUpdate = 0;

const unsigned long SENSOR_INTERVAL  = 1000;   // 1 second
const unsigned long WEATHER_INTERVAL = 30000;  // 30 seconds

// ── Soil Moisture Threshold ───────────────────────────────
const int MOISTURE_THRESHOLD = 40;  // percent

// ==========================================================
//  SETUP
// ==========================================================
void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);  // Relay OFF (active-low)

  pinMode(RAIN_PIN, INPUT);

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("=== Smart Irrigation System Started ===");
}

// ==========================================================
//  BLYNK CALLBACKS
// ==========================================================

// V4 → Manual pump toggle
BLYNK_WRITE(V4) {
  pumpState = param.asInt();
}

// V5 → Mode selection (0 = Manual, 1 = Auto)
BLYNK_WRITE(V5) {
  mode = param.asInt();
  Serial.print("Mode: ");
  Serial.println(mode == 1 ? "AUTO" : "MANUAL");
}

// ==========================================================
//  MAIN LOOP
// ==========================================================
void loop() {
  Blynk.run();

  // ── Sensor Read Every 1 Second ─────────────────────────
  if (millis() - lastSensorUpdate >= SENSOR_INTERVAL) {
    lastSensorUpdate = millis();

    // Soil moisture (raw ADC → percentage)
    int soilRaw     = analogRead(SOIL_PIN);
    int soilPercent = map(soilRaw, 1024, 370, 0, 100);
    soilPercent     = constrain(soilPercent, 0, 100);

    // Rain sensor (LOW = rain detected)
    int rain       = digitalRead(RAIN_PIN);
    int rainStatus = (rain == LOW) ? 1 : 0;

    // DHT11 readings
    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    // ── Auto Mode Decision Logic ─────────────────────────
    if (mode == 1) {
      if (rainStatus == 1) {
        // Rain detected → pump OFF
        pumpState = 0;
      } else {
        // No rain → check soil moisture + weather forecast
        if (soilPercent < MOISTURE_THRESHOLD && weatherCondition != "Rain") {
          pumpState = 1;  // Pump ON
        } else {
          pumpState = 0;  // Pump OFF
        }
      }
    }

    // Drive relay (active-low)
    digitalWrite(RELAY_PIN, pumpState ? LOW : HIGH);

    // ── Send to Blynk Dashboard ─────────────────────────
    Blynk.virtualWrite(V0, soilPercent);
    Blynk.virtualWrite(V1, temp);
    Blynk.virtualWrite(V2, hum);
    Blynk.virtualWrite(V3, rainStatus);

    // ── Serial Debug ─────────────────────────────────────
    Serial.print("[SENSOR] Soil: ");
    Serial.print(soilPercent);
    Serial.print("% | Temp: ");
    Serial.print(temp);
    Serial.print("°C | Hum: ");
    Serial.print(hum);
    Serial.print("% | Rain: ");
    Serial.print(rainStatus ? "YES" : "NO");
    Serial.print(" | Pump: ");
    Serial.println(pumpState ? "ON" : "OFF");
  }

  // ── Weather Fetch Every 30 Seconds ─────────────────────
  if (millis() - lastWeatherUpdate >= WEATHER_INTERVAL) {
    lastWeatherUpdate = millis();
    getWeather();
  }
}

// ==========================================================
//  WEATHER FETCH (OpenWeatherMap API)
// ==========================================================
void getWeather() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[WEATHER] WiFi not connected, skipping.");
    return;
  }

  WiFiClient client;
  HTTPClient http;

  String url = "http://api.openweathermap.org/data/2.5/weather?q=" +
               city + "&appid=" + apiKey + "&units=metric";

  Serial.println("[WEATHER] Fetching data...");

  http.begin(client, url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    String payload = http.getString();

    StaticJsonDocument<1024> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      weatherTemp      = doc["main"]["temp"].as<float>();
      weatherCondition = doc["weather"][0]["main"].as<String>();

      Blynk.virtualWrite(V6, weatherTemp);
      Blynk.virtualWrite(V7, weatherCondition);

      Serial.print("[WEATHER] Temp: ");
      Serial.print(weatherTemp);
      Serial.print("°C | Condition: ");
      Serial.println(weatherCondition);
    } else {
      Serial.println("[WEATHER] JSON parse error.");
    }
  } else {
    Serial.print("[WEATHER] HTTP Error: ");
    Serial.println(httpCode);
  }

  http.end();
}
