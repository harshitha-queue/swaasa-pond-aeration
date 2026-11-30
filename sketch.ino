#include <WiFi.h>
#include <HTTPClient.h>

// Wokwi virtual Wi-Fi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Replace with your software backend's ingest endpoint
const char* serverUrl = "https://aerator-watch--3542fhuy.preview.emergentagent.com/api/readings";

// ADC1 pins (safe to use alongside Wi-Fi)
const int PIN_DO   = 34;
const int PIN_PH   = 35;
const int PIN_TDS  = 32;
const int PIN_TEMP = 33;

const int PIN_RELAY  = 26;
const int PIN_BUZZER = 27;

// Hysteresis thresholds (mg/L)
const float DO_ON_THRESHOLD  = 4.5;
const float DO_OFF_THRESHOLD = 6.0;
const float DO_CRITICAL      = 3.5;

bool aeratorOn = false;

float mapFloat(int raw, float outMin, float outMax) {
  return outMin + (raw / 4095.0) * (outMax - outMin);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_RELAY, LOW);
  digitalWrite(PIN_BUZZER, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nConnected! Starting Pond Simulation...");
}

void loop() {
  // 1. Read simulated sensors
  float doVal   = mapFloat(analogRead(PIN_DO),   0.0, 12.0);   // 0–12 mg/L
  float phVal   = mapFloat(analogRead(PIN_PH),   4.0, 10.0);   // 4–10 pH
  float tdsVal  = mapFloat(analogRead(PIN_TDS),  0.0, 1000.0); // 0–1000 ppm
  float tempVal = mapFloat(analogRead(PIN_TEMP), 15.0, 40.0);  // 15–40 °C

  // 2. Smart aeration logic (hysteresis + high-temp safeguard)
  if (doVal < DO_ON_THRESHOLD || (tempVal > 32.0 && doVal < 5.2)) {
    aeratorOn = true;
  } else if (doVal >= DO_OFF_THRESHOLD) {
    aeratorOn = false;
  }

  digitalWrite(PIN_RELAY, aeratorOn ? HIGH : LOW);
  digitalWrite(PIN_BUZZER, (doVal < DO_CRITICAL) ? HIGH : LOW);

  // 3. Log to Serial Monitor
  Serial.printf("DO: %.2f mg/L | Temp: %.1f C | pH: %.2f | TDS: %.0f ppm | Aerator: %s\n",
                doVal, tempVal, phVal, tdsVal, aeratorOn ? "ON" : "OFF");

  // 4. Push live JSON payload to your software app
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"dissolved_oxygen\":" + String(doVal, 2) +
                     ",\"temperature\":" + String(tempVal, 1) +
                     ",\"ph\":" + String(phVal, 2) +
                     ",\"tds\":" + String(tdsVal, 0) +
                     ",\"aerator_status\":" + String(aeratorOn ? "true" : "false") + "}";

    int httpCode = http.POST(payload);
    Serial.printf("Sync HTTP status: %d\n", httpCode);
    http.end();
  }

  delay(3000);
}