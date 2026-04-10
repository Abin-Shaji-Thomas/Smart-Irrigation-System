#define BLYNK_TEMPLATE_ID "TMPL3js8ESKrI"
#define BLYNK_TEMPLATE_NAME "Smart Irrigation System Based on Soil Moisture and"
#define BLYNK_AUTH_TOKEN "yb3cyHAqOPM00otae9eQFmYa4vvNA-Pi"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>

// WiFi
char ssid[] = "redmi";
char pass[] = "09876543210";

// Pins
#define SOIL_PIN A0
#define RAIN_PIN D5
#define RELAY_PIN D2
#define DHTPIN D4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// Control
int pumpState = 0;
int mode = 0;

// ✅ CORRECT API KEY
String apiKey = "6ba7b11e0136bba7931d08bce3869d60";
String city = "Coimbatore";

float weatherTemp = 0;
String weatherCondition = "Clear";

// Timers
unsigned long lastSensorUpdate = 0;
unsigned long lastWeatherUpdate = 0;

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  pinMode(RAIN_PIN, INPUT);

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

// Manual control
BLYNK_WRITE(V4) {
  pumpState = param.asInt();
}

// Mode
BLYNK_WRITE(V5) {
  mode = param.asInt();
}

void loop() {
  Blynk.run();

  // SENSOR EVERY 1 SECOND
  if (millis() - lastSensorUpdate >= 1000) {
    lastSensorUpdate = millis();

    int soilRaw = analogRead(SOIL_PIN);
    int soilPercent = map(soilRaw, 1024, 370, 0, 100);
    soilPercent = constrain(soilPercent, 0, 100);

    int rain = digitalRead(RAIN_PIN);
    int rainStatus = (rain == LOW) ? 1 : 0;

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    // AUTO LOGIC
    if (mode == 1) {
      if (rainStatus == 1) {
        pumpState = 0;
      } else {
        if (soilPercent < 40 && weatherCondition != "Rain") {
          pumpState = 1;
        } else {
          pumpState = 0;
        }
      }
    }

    digitalWrite(RELAY_PIN, pumpState ? LOW : HIGH);

    // Blynk update
    Blynk.virtualWrite(V0, soilPercent);
    Blynk.virtualWrite(V1, temp);
    Blynk.virtualWrite(V2, hum);
    Blynk.virtualWrite(V3, rainStatus);

    // Debug
    Serial.print("Soil: ");
    Serial.print(soilPercent);
    Serial.print(" | Temp: ");
    Serial.print(temp);
    Serial.print(" | Hum: ");
    Serial.println(hum);
  }

  // ✅ WEATHER EVERY 30 SEC
  if (millis() - lastWeatherUpdate >= 30000) {
    lastWeatherUpdate = millis();
    getWeather();
  }
}

// 🌐 WEATHER FUNCTION (ROBUST)
void getWeather() {
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient client;
    HTTPClient http;

    String url = "http://api.openweathermap.org/data/2.5/weather?q=" + city + "&appid=" + apiKey + "&units=metric";

    Serial.println("Fetching weather...");

    http.begin(client, url);
    int httpCode = http.GET();

    if (httpCode > 0) {
      String payload = http.getString();

      StaticJsonDocument<1024> doc;
      DeserializationError error = deserializeJson(doc, payload);

      if (!error) {
        weatherTemp = doc["main"]["temp"].as<float>();
        weatherCondition = doc["weather"][0]["main"].as<String>();

        Blynk.virtualWrite(V6, weatherTemp);
        Blynk.virtualWrite(V7, weatherCondition);

        Serial.print("Weather Temp: ");
        Serial.println(weatherTemp);

        Serial.print("Condition: ");
        Serial.println(weatherCondition);
      } else {
        Serial.println("JSON parse error");
      }

    } else {
      Serial.print("HTTP Error: ");
      Serial.println(httpCode);
    }

    http.end();
  } else {
    Serial.println("WiFi not connected");
  }
}