// ============================================================
// LoRa Tracker — Transmitter
// ESP32 + RYS352A (GPS) + RYLR998 (LoRa)
// Lee GPS y envía "lat,lon" por LoRa cada 5 segundos.
// Pinout: GPS RX=26, GPS TX=27, LoRa RX=4, LoRa TX=5, LED=13
// ============================================================

#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <HardwareSerial.h>

// ============================================================
// ===== CONFIG =====
// ============================================================
const int GPS_RX_PIN  = 26;   // ESP32 RX  ← TXD del RYS352A
const int GPS_TX_PIN  = 27;   // ESP32 TX  → RXD del RYS352A
const int GPS_PPS_PIN = 14;   // 1PPS (opcional, solo entrada)

const int LORA_RX_PIN = 4;    // ESP32 RX  ← TXD del RYLR998
const int LORA_TX_PIN = 5;    // ESP32 TX  → RXD del RYLR998

const long GPS_BAUD  = 115200;
const long LORA_BAUD = 115200;

const int  LORA_DEST_ADDRESS = 2;
const unsigned long SEND_INTERVAL = 5000;
const unsigned long GPS_FRESH_MS  = 3000;
const int  GPS_MIN_SATS = 4;
const int  GPS_MAX_HDOP_x100 = 500;

const int LED_PIN = 13;       // LED en GPIO 13 (pin seguro)

// ============================================================
// ===== OBJECTS =====
// ============================================================
TinyGPSPlus    gps;
HardwareSerial GPSserial(2);
HardwareSerial LoRaSerial(1);

unsigned long lastSend = 0;
bool  loraReady = false;
bool  ledState = false;

// ============================================================
// ===== LORA HELPERS =====
// ============================================================
bool loraCommand(const String& cmd, unsigned long timeout = 1500) {
  while (LoRaSerial.available()) LoRaSerial.read();

  LoRaSerial.println(cmd);

  String resp = "";
  unsigned long t = millis();
  while (millis() - t < timeout) {
    while (LoRaSerial.available()) {
      char c = LoRaSerial.read();
      resp += c;
      if (resp.indexOf("+OK")  >= 0) return true;
      if (resp.indexOf("+ERR") >= 0) {
        Serial.print("  LoRa ERR: ");
        Serial.println(resp);
        return false;
      }
    }
  }
  Serial.print("  LoRa TIMEOUT: ");
  Serial.println(resp);
  return false;
}

bool sendLoRaPayload(const String& payload) {
  String cmd = "AT+SEND=" + String(LORA_DEST_ADDRESS) + "," +
               String(payload.length()) + "," + payload;
  return loraCommand(cmd);
}

// ============================================================
// ===== SETUP =====
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // 1PPS como entrada (opcional)
  pinMode(GPS_PPS_PIN, INPUT);

  GPSserial.begin(GPS_BAUD, SERIAL_8N1, GPS_RX_PIN, GPS_TX_PIN);
  Serial.println("GPS UART initialized (RX=26, TX=27)");

  LoRaSerial.begin(LORA_BAUD, SERIAL_8N1, LORA_RX_PIN, LORA_TX_PIN);
  delay(500);

  Serial.print("LoRa handshake... ");
  loraReady = loraCommand("AT", 1500);
  Serial.println(loraReady ? "OK" : "FAILED");

  if (loraReady) {
    // Configuración explícita del módulo LoRa
    loraCommand("AT+ADDRESS=1", 800);          // Dirección del transmisor
    loraCommand("AT+NETWORKID=5", 800);        // Misma red que el receptor
    loraCommand("AT+BAND=915000000", 800);     // Banda de 915 MHz (América)
    loraCommand("AT+PARAMETER=9,7,1,12", 800); // Parámetros de radio

    // Consultar para confirmar
    loraCommand("AT+ADDRESS?", 800);
    loraCommand("AT+BAND?", 800);
    loraCommand("AT+NETWORKID?", 800);
  } else {
    Serial.println("LoRa not responding. Check wiring / baud / power.");
  }

  Serial.println("Transmitter ready");
}

// ============================================================
// ===== LOOP =====
// ============================================================
void loop() {
  while (GPSserial.available()) {
    gps.encode(GPSserial.read());
  }

  bool fixOk =
      gps.location.isValid() &&
      gps.location.age() < GPS_FRESH_MS &&
      gps.satellites.isValid() &&
      gps.satellites.value() >= GPS_MIN_SATS &&
      gps.hdop.isValid() &&
      gps.hdop.value() < GPS_MAX_HDOP_x100;

  if (fixOk && (millis() - lastSend > SEND_INTERVAL)) {
    String payload = String(gps.location.lat(), 5) + "," +
                     String(gps.location.lng(), 5);

    Serial.print("Sending: ");
    Serial.print(payload);
    Serial.print("  (sats=");
    Serial.print(gps.satellites.value());
    Serial.print(", hdop=");
    Serial.print(gps.hdop.value() / 100.0, 2);
    Serial.println(")");

    if (sendLoRaPayload(payload)) {
      Serial.println("  → OK");
      lastSend = millis();

      // Heartbeat: un parpadeo por envío exitoso
      digitalWrite(LED_PIN, HIGH);
      delay(50);
      digitalWrite(LED_PIN, LOW);
    } else {
      Serial.println("  → FAILED (will retry next loop)");
    }
  }

  while (LoRaSerial.available()) {
    Serial.write(LoRaSerial.read());
  }

  // Parpadeo lento cuando no hay fix (indicador de vida)
  static unsigned long lastBlink = 0;
  if (!fixOk && millis() - lastBlink > 1000) {
    lastBlink = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }

  // Estado periódico cuando no hay fix
  static unsigned long lastStatus = 0;
  if (millis() - lastStatus > 10000) {
    lastStatus = millis();
    if (!gps.location.isValid()) {
      Serial.print("Waiting for GPS fix... (chars=");
      Serial.print(gps.charsProcessed());
      Serial.print(", sats=");
      Serial.print(gps.satellites.value());
      Serial.println(")");
      if (gps.charsProcessed() < 10) {
        Serial.println("  ⚠️  No GPS data — check wiring & baud rate");
      }
    }
  }
}