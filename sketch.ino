// Task2.1WebHook.ino
// SIT210 - Embedded Systems Development
// Description: Reads temperature (DHT11) and light (analogue LDR) sensor data
// and sends to ThingSpeak every 30 seconds via WiFi using HTTP POST (Webhook).
// Modular programming approach used throughout.

#include <WiFiNINA.h>
#include <DHT.h>
#include <ThingSpeak.h>

// ─── WIFI CREDENTIALS ───────────────────────────────────────────────────────
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ─── THINGSPEAK CONFIG ──────────────────────────────────────────────────────
unsigned long CHANNEL_ID  = 0000000;          // Replace with your channel ID
const char*   WRITE_API   = "YOUR_API_KEY";   // Replace with your Write API key

// ─── SENSOR PIN DEFINITIONS ─────────────────────────────────────────────────
#define DHT_PIN  7
#define DHT_TYPE DHT11
const int LIGHT_PIN = A0;   // Analogue light sensor (LDR)

// ─── TIMING ─────────────────────────────────────────────────────────────────
const unsigned long SEND_INTERVAL = 30000;  // 30 seconds
unsigned long lastSendTime = 0;

// ─── OBJECTS ────────────────────────────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient client;

// ─── SETUP ──────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  dht.begin();
  connectToWiFi();
  ThingSpeak.begin(client);
  Serial.println("Setup complete. Sending data every 30 seconds.");
}

// ─── MAIN LOOP ──────────────────────────────────────────────────────────────
void loop() {
  if (millis() - lastSendTime >= SEND_INTERVAL) {
    float temperature = readTemperature();
    int   lightLevel  = readLightLevel();
    sendToThingSpeak(temperature, lightLevel);
    lastSendTime = millis();
  }
}

// ─── MODULE: WiFi Connection ─────────────────────────────────────────────────
// Handles WiFi connection with retry logic
void connectToWiFi() {
  Serial.print("Connecting to WiFi");
  while (WiFi.begin(WIFI_SSID, WIFI_PASSWORD) != WL_CONNECTED) {
    Serial.print(".");
    delay(3000);
  }
  Serial.println("\nWiFi connected. IP: " + WiFi.localIP().toString());
}

// ─── MODULE: Temperature Reading ────────────────────────────────────────────
// Reads temperature from DHT11 sensor and returns float in Celsius
float readTemperature() {
  float temp = dht.readTemperature();
  if (isnan(temp)) {
    Serial.println("DHT11 read failed — using 0.0");
    return 0.0;
  }
  Serial.println("Temperature: " + String(temp) + " C");
  return temp;
}

// ─── MODULE: Light Level Reading ────────────────────────────────────────────
// Reads raw analogue value from LDR (0–1023)
int readLightLevel() {
  int level = analogRead(LIGHT_PIN);
  Serial.println("Light Level: " + String(level));
  return level;
}

// ─── MODULE: ThingSpeak Upload ───────────────────────────────────────────────
// Packages sensor data into ThingSpeak fields and sends via HTTP POST
// Field 1 = Temperature, Field 2 = Light Level
// This is the Webhook mechanism — ThingSpeak exposes an HTTP endpoint;
// ThingSpeak.writeFields() performs an HTTP POST to that URL with sensor values.
void sendToThingSpeak(float temperature, int lightLevel) {
  ThingSpeak.setField(1, temperature);
  ThingSpeak.setField(2, lightLevel);
  int statusCode = ThingSpeak.writeFields(CHANNEL_ID, WRITE_API);
  if (statusCode == 200) {
    Serial.println("Data sent to ThingSpeak successfully.");
  } else {
    Serial.println("ThingSpeak error: " + String(statusCode));
  }
}
