# AutoConnectIoT 0.4.0 — development package

AutoConnectIoT combines local Wi-Fi provisioning with a generic live sensor dashboard for supported ESP32 and ESP8266 boards.

## What's new in 0.4.0
- Keeps the 0.3.0 Wi-Fi setup portal and API routes.
- Adds navigation between **Wi-Fi Setup** and **Sensor Dashboard**.
- Adds a generic sensor registry (up to 12 entries).
- Adds a JSON endpoint at `/api/sensors`.
- Includes a combined DHT22 + DS18B20 + MQ-2 example configured for 2-second sensor reads and 2-second dashboard refresh.

## Install
1. Close Arduino IDE.
2. Back up or rename the existing `AutoConnectIoT` library folder. Do not merge folders.
3. Extract this ZIP.
4. Copy the extracted `AutoConnectIoT-0.4.0-development` folder into your Arduino sketchbook `libraries` directory and rename that copied folder to `AutoConnectIoT` if desired.
5. Restart Arduino IDE.
6. Open the example `Sensor_Dashboard_DHT22_DS18B20_MQ2`.

## Example dependencies
Install via Arduino IDE Library Manager:
- DHT sensor library by Adafruit
- Adafruit Unified Sensor
- OneWire
- DallasTemperature

## Sensor API
```cpp
wifi.addSensor("temperature", "Temperature", "°C");
wifi.updateSensor("temperature", 24.5, true);
wifi.setDashboardRefreshMs(2000);
```
Call `addSensor()` during setup. Call `updateSensor()` whenever your application has a new reading. A `false` validity flag marks the reading unavailable. The dashboard does not fabricate values.

## Example pins
| Sensor | ESP32 | ESP8266 |
|---|---:|---:|
| DHT22 data | GPIO 4 | D4 |
| DS18B20 data | GPIO 5 | D2 |
| MQ-2 analog | GPIO 34 | A0 |

Check the board's ADC input limit before connecting MQ-2. ESP8266 A0 voltage range varies by board. MQ-2 output is shown as raw ADC counts only, not ppm. The MQ-2 needs warm-up and calibration for gas concentration measurements.

## Portal
1. Upload the example.
2. Open Serial Monitor at 115200 baud.
3. Join the setup SSID printed in Serial Monitor.
4. Open `http://192.168.4.1`.
5. Use Wi-Fi Setup to connect to your router.
6. Select Sensor Dashboard to view readings.

The portal is a local device page. On this development build, it is not a cloud dashboard. Keep `wifi.loop()` running frequently.

## Important limitations
- Hardware target remains ESP32 and ESP8266. Arduino Uno/Nano/Mega with external Wi-Fi modules are not supported by this implementation.
- The example has not been compiled or hardware-tested in this environment. Verify pin assignments, library versions, and voltage levels on your actual board before deployment.
- MQ-2 raw ADC values are not calibrated gas concentrations.
- Existing 0.3.0 credential storage and local HTTP security limitations remain. Use a unique setup AP password and do not deploy a shared password.
