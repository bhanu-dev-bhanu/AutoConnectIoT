// Install Adafruit DHT sensor library and Adafruit Unified Sensor first.
#include <AutoConnectIoT.h>
#include <DHT.h>
AutoConnectIoT wifi;
AutoConnectConfig config;
#define DHT_PIN D5
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastRead = 0;
void setup() {
  Serial.begin(115200); dht.begin();
  config.deviceName = "ESP8266-DHT22"; config.setupPassword = "ChooseUnique123";
  config.autoReconnect = true; config.startPortalOnFailure = true; config.keepPortalActive = true;
  wifi.begin(config);
}
void loop() {
  wifi.loop();
  if (millis() - lastRead >= 2500) {
    lastRead = millis(); float h = dht.readHumidity(); float t = dht.readTemperature();
    if (isnan(h) || isnan(t)) Serial.println("DHT22 read failed; check wiring.");
    else { Serial.print("Temperature: "); Serial.print(t, 1); Serial.print(" C | Humidity: "); Serial.print(h, 1); Serial.println(" %"); }
  }
}
