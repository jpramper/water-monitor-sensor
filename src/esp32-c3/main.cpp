// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file main.cpp
 * @brief Main entrypoint for esp32-c3 platform.
 */

#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "esp_wifi.h"
#include "jsnsr04t.h"

EspWifi board_wifi(
  8, 
  water_level::SSID, 
  water_level::PASSWORD, 
  water_level::SERVER_URL,
  IPAddress (192, 168, 1, 201),
  IPAddress (192, 168, 1, 254),
  IPAddress (255, 255, 255, 0),
  IPAddress (192, 168, 1, 253));

Jsnsr04t sensor1(1, 0);
Jsnsr04t sensor2(3, 2);

/// One-time hardware and display initialization.
void setup() {
  board_wifi.connect();
  sensor1.init();
  sensor2.init();
}

/// Main loop 
void loop() {
  sensor1.measure();
  board_wifi.sendMeasurement("sensor-1", sensor1.getDistance());
  delay(500);
  sensor2.measure();
  board_wifi.sendMeasurement("sensor-2", sensor2.getDistance());
  delay(2000);
}
