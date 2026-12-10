/*
  AutoConnectIoT 0.4.0 - Combined Wi-Fi setup + sensor dashboard

  Required Arduino libraries:
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor
    - OneWire
    - DallasTemperature

  MQ-2 note: this example displays the raw analog reading, NOT calibrated
  ppm. MQ-2 needs a suitable warm-up period and calibration for gas estimates.
*/
#include <AutoConnectIoT.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#if defined(ARDUINO_ARCH_ESP32)
  #define DHT_PIN 4
  #define ONE_WIRE_PIN 5
  #define MQ2_PIN 34
#elif defined(ESP8266)
  #define DHT_PIN D4
  #define ONE_WIRE_PIN D2
  #define MQ2_PIN A0
#else
  #error "This example is for ESP32 or ESP8266."
#endif

#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);
OneWire oneWire(ONE_WIRE_PIN);
DallasTemperature ds18b20(&oneWire);
AutoConnectIoT wifi;

const unsigned long SENSOR_INTERVAL_MS = 2000;
unsigned long lastSensorRead = 0;

void setup() {
  Serial.begin(115200);
  delay(200);

  AutoConnectConfig config;
  config.deviceName = "AutoConnectIoT-Sensors";
  config.setupSSIDPrefix = "AutoConnectIoT-";
  config.setupPassword = "ChangeThis123"; // Change before deployment.
  config.autoReconnect = true;
  config.startPortalOnFailure = true;
  config.keepPortalActive = true;

  wifi.setDashboardRefreshMs(2000);\n\n  // Register the sensors that this sketch actually provides.
  wifi.addSensor("dht_temp", "DHT22 Temperature", "°C");
  wifi.addSensor("dht_humidity", "DHT22 Humidity", "%");
  wifi.addSensor("ds18b20_temp", "DS18B20 Temperature", "°C");
  wifi.addSensor("mq2_raw", "MQ-2 Gas Sensor (raw)", "ADC");

  dht.begin();
  ds18b20.begin();
  pinMode(MQ2_PIN, INPUT);

  if (!wifi.begin(config)) {
    Serial.println("AutoConnectIoT failed to start. Check setup password (8+ chars).");
  } else {
    Serial.print("Join setup Wi-Fi: ");
    Serial.println(wifi.getSetupSSID());
    Serial.print("Open: http://");
    Serial.println(wifi.getSetupIP());
  }
}

void loop() {
  wifi.loop();

  if (millis() - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = millis();

    float humidity = dht.readHumidity();
    float dhtTemp = dht.readTemperature();
    wifi.updateSensor("dht_temp", dhtTemp, !isnan(dhtTemp));
    wifi.updateSensor("dht_humidity", humidity, !isnan(humidity));

    ds18b20.requestTemperatures();
    float dsTemp = ds18b20.getTempCByIndex(0);
    bool dsValid = (dsTemp != DEVICE_DISCONNECTED_C && dsTemp > -55.0f && dsTemp < 125.0f);
    wifi.updateSensor("ds18b20_temp", dsTemp, dsValid);

    int mq2Raw = analogRead(MQ2_PIN);
    wifi.updateSensor("mq2_raw", (float)mq2Raw, true);

    Serial.println("Sensor values sent to local dashboard.");
  }
}
