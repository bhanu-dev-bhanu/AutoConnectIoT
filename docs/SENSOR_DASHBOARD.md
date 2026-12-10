# AutoConnectIoT Sensor Dashboard (0.4.0 development)

## New generic sensor API

Register sensors once during `setup()`:

```cpp
wifi.addSensor("dht_temp", "DHT22 Temperature", "°C");
```

Publish readings when they are available:

```cpp
wifi.updateSensor("dht_temp", temperature, !isnan(temperature));
```

Configure dashboard polling interval:

```cpp
wifi.setDashboardRefreshMs(2000);
```

The library supports up to 12 registered sensor entries. Only registered sensors appear. `valid=false` makes the card display a waiting/unavailable state. The local JSON endpoint is `GET /api/sensors`.

## Included combined example

`examples/Sensor_Dashboard_DHT22_DS18B20_MQ2/`

Default pins:
- ESP32: DHT22 data GPIO 4, DS18B20 data GPIO 5, MQ-2 analog GPIO 34.
- ESP8266: DHT22 data D4, DS18B20 data D2, MQ-2 analog A0.

Use the appropriate pull-up resistor for the DS18B20 data line (commonly 4.7 kΩ between data and 3.3 V). DHT22 modules often include a pull-up; a bare sensor generally needs one.

**ESP8266 analog warning:** A0 input range depends on the exact board. Many NodeMCU/Wemos boards scale A0 to approximately 3.2–3.3 V at the board pin, while a bare ESP8266 ADC is 0–1.0 V. Check your board documentation and MQ-2 module output voltage before connecting. Never exceed the ADC input rating.

**MQ-2 interpretation:** This example displays raw ADC counts only. It does not calculate ppm or identify a specific gas. MQ-2 requires heater warm-up, calibration, and an appropriate analog front end before any gas concentration estimate can be meaningful.

## Refresh behavior

The example reads sensors every 2 seconds. The browser polls `/api/sensors` every 2 seconds. Sensor polling is independent of the Wi-Fi connection status; the dashboard is hosted by the device's local setup portal while that portal is active.

## Dependencies

Install these libraries through Arduino IDE Library Manager:
- DHT sensor library (Adafruit)
- Adafruit Unified Sensor
- OneWire
- DallasTemperature

The Wi-Fi setup library itself does not include or automatically install sensor dependencies.
