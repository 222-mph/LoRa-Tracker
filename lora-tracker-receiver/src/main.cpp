// ============================================================
// LoRa Tracker — Receiver
// ESP32 + RYLR998 (LoRa) + WiFi + WebServer
// Sirve un mapa en vivo en http://<esp32-ip>/
// Endpoints: /  /gps  /status
// ============================================================

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HardwareSerial.h>
#include "webpage.h"

// ============================================================
// ===== HARDWARE =====
// ============================================================
HardwareSerial LoRaSerial(1);   // UART1 → RYLR998 (RX=4, TX=5)
WebServer server(80);

const int LED_PIN = 13;         // LED en GPIO 13 (pin seguro, no strapping)

// ============================================================
// ===== WIFI =====
// ============================================================
const char* ssid     = "Megacable_2.4G_1840";
const char* password = "gtG3YKu6";

// ============================================================
// ===== STATE =====
// ============================================================
String gpsData = "WAIT";
unsigned long lastPacketMs = 0;
bool hasPacket = false;
const unsigned long STALE_MS = 30000;
const size_t MAX_BUFFER = 256;

float lastLat = 0.0f, lastLon = 0.0f;
int   lastRssi = 0;
float lastSnr  = 0.0f;
int   packetsOk = 0, packetsBad = 0;

// ============================================================
// ===== PARSER: +RCV=addr,len,lat,lon,rssi,snr =====
// ============================================================
bool parseRcvLine(const String& line, float& lat, float& lon,
                  int& rssi, float& snr) {
  if (!line.startsWith("+RCV=")) return false;

  int commas[8];
  int nCommas = 0;
  for (int i = 5; i < (int)line.length() && nCommas < 8; i++) {
    if (line[i] == ',') commas[nCommas++] = i;
  }
  if (nCommas != 5) return false;

  String latS    = line.substring(commas[1] + 1, commas[2]);
  String lonS    = line.substring(commas[2] + 1, commas[3]);
  String rssiStr = line.substring(commas[3] + 1, commas[4]);
  String snrStr  = line.substring(commas[4] + 1);

  latS.trim(); lonS.trim(); rssiStr.trim(); snrStr.trim();

  lat  = latS.toFloat();
  lon  = lonS.toFloat();
  rssi = rssiStr.toInt();
  snr  = snrStr.toFloat();   // RYLR998 puede enviar SNR decimal

  return (lat >= -90.0f && lat <= 90.0f &&
          lon >= -180.0f && lon <= 180.0f &&
          !(lat == 0.0f && lon == 0.0f));
}

// ============================================================
// ===== HTTP HANDLERS =====
// ============================================================
void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html", WEBPAGE);
}

void handleGPS() {
  server.sendHeader("Cache-Control", "no-store");
  if (!hasPacket || millis() - lastPacketMs > STALE_MS) {
    server.send(200, "text/plain", "STALE");
    return;
  }
  server.send(200, "text/plain", gpsData);
}

void handleStatus() {
  String json = "{";
  json += "\"packetsOk\":"  + String(packetsOk) + ",";
  json += "\"packetsBad\":" + String(packetsBad) + ",";
  json += "\"lastLat\":"    + String(lastLat, 6) + ",";
  json += "\"lastLon\":"    + String(lastLon, 6) + ",";
  json += "\"rssi\":"       + String(lastRssi) + ",";
  json += "\"snr\":"        + String(lastSnr, 1) + ",";
  json += "\"ageMs\":"      + String(hasPacket ? (millis() - lastPacketMs) : 999999);
  json += "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

// ============================================================
// ===== SETUP =====
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // ---- LoRa ----
  LoRaSerial.begin(115200, SERIAL_8N1, 4, 5);
  delay(500);

  Serial.print("Configuring LoRa... ");
  LoRaSerial.println("AT");
  delay(500);
  LoRaSerial.println("AT+ADDRESS=2");        // Dirección del receptor
  delay(500);
  LoRaSerial.println("AT+NETWORKID=5");      // Misma red que el TX
  delay(500);
  LoRaSerial.println("AT+BAND=915000000");   // Misma banda que el TX
  delay(500);
  LoRaSerial.println("AT+PARAMETER=9,7,1,12");
  delay(500);
  Serial.println("Done.");

  // ---- WiFi ----
  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (millis() - wifiStart > 20000) {
      Serial.println("\nWiFi timeout — restarting");
      ESP.restart();
    }
  }
  Serial.println();
  Serial.println("WiFi connected");
  Serial.print("Open: http://");
  Serial.println(WiFi.localIP());

  // ---- Web server ----
  server.on("/",       handleRoot);
  server.on("/gps",    handleGPS);
  server.on("/status", handleStatus);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("Web server ready");
}

// ============================================================
// ===== LOOP =====
// ============================================================
void loop() {
  server.handleClient();

  static String rxBuffer = "";

  while (LoRaSerial.available()) {
    char c = LoRaSerial.read();

    if (rxBuffer.length() > MAX_BUFFER) {
      Serial.println("RX buffer overflow — reset");
      rxBuffer = "";
    }

    if (c == '\n') {
      rxBuffer.trim();

      if (rxBuffer.length() > 0) {
        Serial.print("RX: ");
        Serial.println(rxBuffer);

        float lat, lon, snr;
        int rssi;
        if (parseRcvLine(rxBuffer, lat, lon, rssi, snr)) {
          lastLat = lat; lastLon = lon;
          lastRssi = rssi; lastSnr = snr;
          gpsData  = String(lat, 6) + "," + String(lon, 6);
          lastPacketMs = millis();
          hasPacket = true;
          packetsOk++;
          Serial.printf("  OK  %.6f, %.6f  RSSI=%d SNR=%.1f\n", lat, lon, rssi, snr);

          // Heartbeat LED — blink on each valid packet
          digitalWrite(LED_PIN, HIGH);
          delay(50);
          digitalWrite(LED_PIN, LOW);
        } else if (rxBuffer.startsWith("+RCV=")) {
          packetsBad++;
          Serial.println("  BAD +RCV line");
        }
      }
      rxBuffer = "";
    } else if (c != '\r') {
      rxBuffer += c;
    }
  }
}