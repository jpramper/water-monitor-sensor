// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT


#include <Arduino.h>
#include <stdint.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

#include "esp_wifi.h"


/** 
 * Defines http request timeout used throughout the EspWifi implementation.
 */
uint16_t const HTTP_TIMEOUT = 2500;


EspWifi::EspWifi (
    int8_t const led_pin,
    char const * const ssid, 
    char const * const password,
    String device_name,
    char const * const url_device_name,
    char const * const url_upload,
    IPAddress const & local_ip,
    IPAddress const & gateway,
    IPAddress const & subnet_mask,
    IPAddress const & primary_dns) 
    : led_pin_(led_pin),
    ssid_(ssid),
    password_(password),
    device_name_(device_name),
    url_device_name_(url_device_name),
    url_upload_(url_upload),
    local_ip_(local_ip),
    gateway_(gateway),
    subnet_(subnet_mask),
    primary_dns_(primary_dns) {
      activity_led_ = led_pin >= 0;
      connected_ = false;
    }

void EspWifi::connect (uint16_t const timeout) {
  if (activity_led_) pinMode(led_pin_, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.config(local_ip_, gateway_, subnet_, primary_dns_);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.begin(ssid_, password_);

  int8_t attempts = timeout >= 500 ? timeout / 500 : 1;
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

/**
 * No device metadata is attached to the request, so the telemetry receiver 
 * must filter by IP.
 */
void EspWifi::pollConfig (uint8_t & sleepDuration) {
  if (!connected()) return;

  HTTPClient http;
  http.begin(url_device_name_); 
  http.setTimeout(HTTP_TIMEOUT);
  http.addHeader("Connection", "close");

  int httpResponseCode = http.GET();

  if (httpResponseCode == 200) {
    String payload = http.getString();
    JsonDocument jsonDoc;
    DeserializationError error = deserializeJson(jsonDoc, payload);

    if (!error) {
      String parsed_name = jsonDoc["device_name"].as<String>();
      parsed_name.trim();

      if (!parsed_name.isEmpty())
        device_name_ = parsed_name;

      uint8_t parsed_duration = jsonDoc["sleep_duration"].as<uint8_t>();

      if (parsed_duration > 0) 
        sleepDuration = parsed_duration;

      if (activity_led_) {
        for (int i = 0; i < 3; i++) {
          // rapid flash to indicate success
          digitalWrite(led_pin_, LOW);
          delay(100);
          digitalWrite(led_pin_, HIGH);
          delay(100);
        }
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
  delay(100);
}

void EspWifi::sendMeasurements (
    Measurement const measurementArr [],
    uint8_t const count
  ) {
  if (!connected()) return;

  HTTPClient http;
  http.begin(url_upload_); 
  http.setTimeout(HTTP_TIMEOUT);
  http.addHeader("Connection", "close");
  http.addHeader("Content-Type", "application/json");
  
  String jsonBody = "[";
  for (uint8_t i = 0; i < count; i++) {
    jsonBody += "{\"device\":\"" + String(measurementArr[i].device) +
    "\",\"sensor\":" + String(measurementArr[i].sensor) +
    ",\"distance\":" + String(measurementArr[i].distance) + "}";
    
    if (i + 1 < count)
      jsonBody += ",";
  }
  jsonBody += "]";

  int httpResponseCode = http.POST(jsonBody);

  if (httpResponseCode == 200 || httpResponseCode == 201) {
    if (activity_led_) {
      for (uint8_t i = 0; i < 3; i++) {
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
  delay(100);
}

char const * EspWifi::getDeviceName () {
  return device_name_.c_str();
}

bool EspWifi::connected () {
  return connected_;
}
