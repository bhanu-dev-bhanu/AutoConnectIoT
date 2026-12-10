# Changelog
## 0.3.0 (development)
- Added organized beginner examples for ESP32 and ESP8266.
- Added standalone Arduino LED blink example and clarified external Wi-Fi adapter limitations.
- Added support matrix, hardware test plan, and security documentation.
- Retained the 0.2.0 development provisioning implementation as the core; this package has not been hardware-verified across all listed boards.


## 0.4.0-development
- Added a two-page local web UI: Wi-Fi Setup and Sensor Dashboard.
- Added a generic sensor registry and `addSensor`, `updateSensor`, and `setDashboardRefreshMs` APIs.
- Added `GET /api/sensors` JSON endpoint.
- Added a combined ESP32/ESP8266 example for DHT22, DS18B20, and MQ-2.
- Dashboard cards show only registered sensors and distinguish unavailable readings.
