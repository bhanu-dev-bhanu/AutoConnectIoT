// Standalone LED blink for Arduino Uno/Nano/Mega. Does NOT use AutoConnectIoT or Wi-Fi.
const uint8_t LED_PIN = LED_BUILTIN;
unsigned long previousMillis = 0;
bool ledState = false;
void setup() { pinMode(LED_PIN, OUTPUT); }
void loop() {
  if (millis() - previousMillis >= 500) {
    previousMillis = millis(); ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }
}
