#include <AutoConnectIoT.h>
AutoConnectIoT wifi;
AutoConnectConfig config;
const uint8_t GREEN_LED = D2;
const uint8_t RED_LED = D1;
unsigned long lastBlink = 0;
bool redState = false;
void setup() {
  Serial.begin(115200); pinMode(GREEN_LED, OUTPUT); pinMode(RED_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW); digitalWrite(RED_LED, LOW);
  config.deviceName = "ESP8266-TwoLED"; config.setupPassword = "ChooseUnique123";
  config.autoReconnect = true; config.startPortalOnFailure = true; config.keepPortalActive = true;
  wifi.begin(config);
}
void loop() {
  wifi.loop();
  if (wifi.isConnected()) { digitalWrite(GREEN_LED, HIGH); digitalWrite(RED_LED, LOW); }
  else { digitalWrite(GREEN_LED, LOW); if (millis() - lastBlink >= 300) { lastBlink = millis(); redState = !redState; digitalWrite(RED_LED, redState ? HIGH : LOW); } }
}
