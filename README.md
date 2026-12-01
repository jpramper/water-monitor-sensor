# water-monitor-sensor

An ESP32-based ultrasound sensor controller and telemetry transmitter over wifi for water level in cisterns. 


## Main Loop

Revolves around ESP3's deep sleep ability. On powerup:

- Configures wifi and connects.
- Queries telemetry reciever for a device name.
- Reads sensor 1 (2 attempts, configurable).
- Transmits sensor 1 values.
- Reads sensor 2 (2 attempts, configurable).
- Transmits sensor 2 values.
- Configures and begins deep sleep until next cycle (30s default).


## Telemetry format

Header: 
- Content-Type: application/json

Body:
```
{
  "device":"device-name",
  "sensor":##,
  "distance":###
}
```
\#\# being sensor number: 0-255 valid, set by board's setup(). 
\#\#\# being distance value: 25-400 cm successful measurements, -1 out-of-bounds.


## Hardware Requirements

- 1x ESP32-C3
- 2x JSN-SR04T sensors
- Sensor mount over cistern water level.


## Local Development Environment Setup

Project is setup for platformio; if on vscode, install platformio extension and init with it.

Main project configurations are needed in src/esp32-c3/config.h: create a copy of config.h.example and rename accordingly.


## Design Considerations

Dual JSN-SR04T sensors are intended for redundancy against condensation in sensor faces.
- Sensor limitation of 25-400 centimeters; measurements outside these ranges will be reported as -1 (see telemetry format above).

Wifi transmission of measurements to a telemetry receiver. 
- Wifi connection can be sped up from ~3s to ~1s per wake-up if assigning a static ip to the device and providing network info in program config (see config.h).
- Allows querying the telemetry receiver for a device name, which will be used to sign the telemetry payloads instead of device name configured in config.h.

The intended telemetry receiver counterpart for this project is water-monitor-server.
