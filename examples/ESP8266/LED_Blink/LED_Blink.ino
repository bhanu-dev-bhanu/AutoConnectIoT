// NodeMCU onboard LED is commonly LED_BUILTIN (D4/GPIO2), active LOW.
const uint8_t LED_PIN = LED_BUILTIN;
unsigned long previousMillis = 0;
bool ledOn = false;
void setup() { pinMode(LED_PIN, OUTPUT); digitalWrite(LED_PIN, HIGH); }
void loop() {
  if (millis() - previousMillis >= 500) {
    previousMillis = millis(); ledOn = !ledOn;
    digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
  }
}
