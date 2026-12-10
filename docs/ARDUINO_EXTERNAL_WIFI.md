# Arduino boards with external Wi-Fi modules

The current library core supports ESP32 and ESP8266 only. An Arduino Uno/Nano/Mega requires an external Wi-Fi module and a separate adapter implementation. An ESP-01 running AT firmware and a WiFiNINA module have different APIs and capabilities.

Before selecting a module, verify that its firmware/API supports scanning SSIDs and RSSI, joining a selected network, provisioning AP/local portal (or an alternative provisioning transport), and storing credentials. This package's Arduino LED_Blink example is standalone and does not provide Wi-Fi.
