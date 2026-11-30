// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT


#include <Arduino.h>
#include <stdint.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "esp_wifi.h"


EspWifi::EspWifi (
    int8_t const led_pin,
    char const * const ssid, 
    char const * const password,
    char const * const collector_url,
    IPAddress const & local_ip,
    IPAddress const & gateway,
    IPAddress const & subnet_mask,
    IPAddress const & primary_dns) 
    : led_pin_(led_pin),
    ssid_(ssid),
    password_(password),
    server_url_(collector_url),
    local_ip_(local_ip),
    gateway_(gateway),
    subnet_(subnet_mask),
    primary_dns_(primary_dns) {
      activity_led_ = led_pin >= 0;
    }

void EspWifi::connect (uint16_t const timeout) {
  if (activity_led_) pinMode(led_pin_, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.config(local_ip_, gateway_, subnet_, primary_dns_);
  WiFi.begin(ssid_, password_);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  int8_t attempts = timeout / 500;
  while (WiFi.status() != WL_CONNECTED && attempts-- > 0) {
    // short flash while connecting if activity led enabled
    if (activity_led_) {
      digitalWrite(led_pin_, LOW);
      delay(250);
      digitalWrite(led_pin_, HIGH);
      delay(250);
    }
    else delay(500);
  }

  // store success or failure
  if (WiFi.status() == WL_CONNECTED) connected_ = true;
  else {
    WiFi.disconnect(true); // cleanup
    connected_ = false;
  }
}

void EspWifi::sendMeasurement (
    char const * const device,
    int32_t const distance) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(server_url_); 
  http.addHeader("Content-Type", "application/json");
  String jsonBody = 
    "{\"device\":\"" + String(device) + 
    "\",\"distance\":" + String(distance) + "}";

  int httpResponseCode = http.POST(jsonBody);

  if (httpResponseCode == 201) {
    if (activity_led_) {
      for (int i = 0; i < 3; i++) {
        // rapid flash to indicate success
        digitalWrite(led_pin_, LOW);
        delay(100);
        digitalWrite(led_pin_, HIGH);
        delay(100);
      }
    }
  } else {
    if (activity_led_) {
      digitalWrite(led_pin_, LOW); // long-on for error
      delay(600);
      digitalWrite(led_pin_, HIGH);
    }
  }

  http.end();
}
