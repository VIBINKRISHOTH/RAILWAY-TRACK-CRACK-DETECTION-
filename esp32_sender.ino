/*
 * Example code: ESP32 crack-location sender.
 *
 * Simplified example for illustration, not the exact project code.
 *
 * Flow:
 *   1. The main controller (Raspberry Pi Pico) detects a crack and reads the GPS.
 *   2. The Pico sends one text line to the ESP32 over UART:
 *          TYPE,latitude,longitude
 *      for example:  INNER,11.016800,76.955800
 *      TYPE is INNER (internal crack) or OUTER (surface crack).
 *   3. The ESP32 forwards it to the receiving app over WiFi as JSON.
 */
#include <WiFi.h>
#include <HTTPClient.h>

// ---------- Settings ----------
const char *WIFI_SSID  = "YOUR_WIFI_NAME";
const char *WIFI_PASS  = "YOUR_WIFI_PASSWORD";
const char *SERVER_URL = "http://192.168.1.50:5000/api/crack";  // receiving app

const int  CTRL_RX_PIN = 16;    // Pico TX -> ESP32 pin 16
const int  CTRL_TX_PIN = 17;
const long CTRL_BAUD   = 115200;

// ---------- Globals ----------
HardwareSerial ctrlSerial(2);   // UART2 connected to the Pico

// ---------- Helpers ----------
void connectWifi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
}

void sendCrack(const char *type, double lat, double lon) {
  char body[128];
  snprintf(body, sizeof(body),
           "{\"type\":\"%s\",\"lat\":%.6f,\"lon\":%.6f}", type, lat, lon);

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  int status = http.POST(body);
  http.end();

  Serial.printf("Sent %s (HTTP %d)\n", body, status);
}

// Read one "TYPE,lat,lon" line from the Pico and forward it
void handleControllerLine(const String &line) {
  char   type[8];
  double lat, lon;

  if (sscanf(line.c_str(), "%7[^,],%lf,%lf", type, &lat, &lon) != 3) {
    Serial.println("Bad message from controller, ignored");
    return;
  }
  if (strcmp(type, "INNER") != 0 && strcmp(type, "OUTER") != 0) {
    Serial.println("Unknown crack type, ignored");
    return;
  }
  sendCrack(type, lat, lon);
}

// ---------- Arduino entry points ----------
void setup() {
  Serial.begin(115200);
  ctrlSerial.begin(CTRL_BAUD, SERIAL_8N1, CTRL_RX_PIN, CTRL_TX_PIN);
  connectWifi();
}

void loop() {
  if (ctrlSerial.available()) {
    String line = ctrlSerial.readStringUntil('\n');
    line.trim();
    if (line.length() > 0) {
      handleControllerLine(line);
    }
  }
}
