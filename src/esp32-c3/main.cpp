// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file main.cpp
 * @brief Main entrypoint for esp32-c3 platform.
 */

#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "measurement.h"
#include "esp_wifi.h"
#include "jsnsr04t.h"


// ===== wifi config =====

EspWifi board_wifi(
  8, 
  water_level::SSID, 
  water_level::PASSWORD, 
  water_level::DEVICE_NAME,
  water_level::URL_DEVICE_NAME,
  water_level::URL_TELEMETRY_UPLOAD,
  IPAddress (water_level::DEVICE_IP),
  IPAddress (water_level::NETWK_GATEWAY),
  IPAddress (water_level::NETWK_SUBNET),
  IPAddress (water_level::NETWK_PRIMARY_DNS)
);


// ===== sensor configs =====

/// Attempts to measure until good reading.
uint8_t ATTEMPTS = 2;

Jsnsr04t sensor1(0, 1);
Jsnsr04t sensor2(2, 3);


// ===== esp32-c3 deep sleep configs =====

/// Seconds in deep sleep between measurements
uint64_t SLEEP_TIME = 30;
/// Conversion from microseconds to seconds
uint64_t MICRO_SECONDS = 1000000;


// ===== main entrypoints =====

/// One-time hardware and display initialization.
void setup() {
  board_wifi.connect();

  // this allows configuring device name after installing on remote location.
  if (water_level::POLL_DEVICE_NAME)
    board_wifi.pollDeviceName();

  sensor1.init();
  sensor2.init();

  // skip measurements if connection failed (no point).
  if (board_wifi.connected()) {
    sensor1.measureWithAttempts(ATTEMPTS);
    sensor2.measureWithAttempts(ATTEMPTS);

    Measurement measurements[2] = {
      { board_wifi.getDeviceName(), 1, sensor1.getDistance() },
      { board_wifi.getDeviceName(), 2, sensor2.getDistance() }
    };

    board_wifi.sendMeasurements(measurements, 2);
  }

  uint64_t sleepTime = SLEEP_TIME * MICRO_SECONDS;
  esp_sleep_enable_timer_wakeup(sleepTime);
  esp_deep_sleep_start();
}

/// Main loop 
void loop() {
  // unused
}
