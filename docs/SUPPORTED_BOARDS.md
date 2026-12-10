# Supported boards and adapter plan

| Board family | Provisioning in this version | Notes |
|---|---|---|
| ESP32 | Implemented; must be tested on selected board/core | 2.4 GHz; WiFi.h, WebServer, Preferences |
| ESP8266 | Implemented; must be tested on selected board/core | 2.4 GHz; ESP8266WiFi, ESP8266WebServer, EEPROM |
| Arduino Uno/Nano/Mega + ESP-01 | Not implemented | Needs a dedicated serial/AT adapter and compatible AP/scan implementation |
| Arduino + WiFiNINA | Not implemented | Needs a separate WiFiNINA backend and memory/portal design |

A classic Uno without a Wi-Fi module cannot scan or connect to Wi-Fi. Not every external module supports scanning or AP+STA mode.

A future backend must implement: AP startup, station connection, network scan, connection/IP status, credential persistence, and portal servicing. Do not claim support based only on compiling an LED sketch.
