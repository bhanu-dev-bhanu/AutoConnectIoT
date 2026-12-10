// ESP32 DevKit: GPIO 2 is common for the onboard LED; check your board pinout.
const uint8_t LED_PIN = 2;
unsigned long previousMillis = 0;
bool ledState = false;
void setup() { pinMode(LED_PIN, OUTPUT); digitalWrite(LED_PIN, LOW); }
void loop() {
  if (millis() - previousMillis >= 500) {
    previousMillis = millis(); ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }
}
