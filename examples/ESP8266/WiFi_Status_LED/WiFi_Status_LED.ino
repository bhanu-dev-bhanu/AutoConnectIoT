#include <AutoConnectIoT.h>
AutoConnectIoT wifi;
AutoConnectConfig config;
const uint8_t STATUS_LED = D2; // External LED with suitable series resistor.
unsigned long lastBlink = 0;
bool ledState = false;
void setup() {
  Serial.begin(115200); pinMode(STATUS_LED, OUTPUT); digitalWrite(STATUS_LED, LOW);
  config.deviceName = "ESP8266-StatusLED";
  config.setupPassword = "ChooseUnique123";
  config.autoReconnect = true; config.startPortalOnFailure = true; config.keepPortalActive = true;
  wifi.begin(config);
}
void loop() {
  wifi.loop();
  if (wifi.isConnected()) digitalWrite(STATUS_LED, HIGH); // Solid ON = connected.
  else if (millis() - lastBlink >= 300) { lastBlink = millis(); ledState = !ledState; digitalWrite(STATUS_LED, ledState ? HIGH : LOW); }
}
