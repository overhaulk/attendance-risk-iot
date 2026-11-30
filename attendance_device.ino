#include <WiFi.h>
#include <HTTPClient.h>
#include <SoftwareSerial.h>
#include <GT5X.h>

// DeepVision attendance device:
// 1. Connects ESP32 to WiFi.
// 2. Searches the GT5X fingerprint database.
// 3. Sends matched attendance events to Google Apps Script / Google Sheets.

#include "device_config.h"

// GT5X fingerprint sensor serial connection: ESP32 RX=16, TX=17.
SoftwareSerial fserial(16, 17);
GT5X finger(&fserial);
GT5X_DeviceInfo ginfo;

struct FingerData {
  int id;
  const char* name;
};

// ✅ Local fingerprint ID-to-name mapping
FingerData fingerData[] = {
  {1, "Demo Student 01"},
  {2, "Demo Student 02"}
};

const int dataSize = sizeof(fingerData) / sizeof(fingerData[0]);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  fserial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected!");

  if (finger.begin(&ginfo)) {
    Serial.println("Found fingerprint sensor!");
    Serial.print("Firmware Version: ");
    Serial.println(ginfo.fwversion);
  } else {
    Serial.println("Fingerprint sensor not found!");
    while (1) yield();
  }

  Serial.println("Place a finger to search.");
  finger.set_led(true);
}

void loop() {
  if (!finger.is_pressed()) return;

  uint16_t rc = finger.capture_finger();
  if (rc != GT5X_OK) return;

  uint16_t fid;
  rc = finger.search_database(&fid);
  if (rc != GT5X_OK) {
    blinkLED(1);
    Serial.println("Unauthorized fingerprint!");
    return;
  }

  String name = getFingerprintNameFromArray(fid);
  blinkLED(1);

  Serial.print("Fingerprint ID: ");
  Serial.println(fid);
  Serial.print("Name: ");
  Serial.println(name);

  sendToGoogleSheets(fid, name);
  delay(1000);
}

String getFingerprintNameFromArray(int id) {
  for (int i = 0; i < dataSize; i++) {
    if (fingerData[i].id == id) {
      return String(fingerData[i].name);
    }
  }
  return "unknown";
}

void sendToGoogleSheets(int id, String name) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(postUrl);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"id\":" + String(id) + ", \"name\":\"" + name + "\"}";
    int httpResponseCode = http.POST(jsonPayload);

    Serial.print("Response Code: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode == 302 || httpResponseCode == 200) {
      Serial.println("✅ Data sent successfully!");
      blinkLED(3);
    } else {
      Serial.println("❌ Failed to send data.");
    }

    http.end();
  } else {
    Serial.println("WiFi Disconnected. Data not sent.");
  }
}

void blinkLED(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(200);
    digitalWrite(LED_BUILTIN, LOW);
    delay(200);
  }
}
