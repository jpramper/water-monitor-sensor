// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file main.cpp
 * @brief Main entrypoint for esp32-c3 platform.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

#include "config.h"

const int ledPin = 8; // onboard led

#define trigPin 3
#define echoPin 2

long duration;
int distance;

/// One-time hardware and display initialization.
void setup() {
  pinMode(ledPin, OUTPUT); // onboard led

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(water_level::SSID, water_level::PASSWORD);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  while (WiFi.status() != WL_CONNECTED) {
    // short flash while connecting
    digitalWrite(ledPin, LOW);
    delay(250);
    digitalWrite(ledPin, HIGH);
    delay(250);
  }
}

/// Main loop 
void loop() {
  digitalWrite(ledPin, LOW); // on; inverted logic
  delay(1000);
  digitalWrite(ledPin, HIGH);
  delay(1000);

  // send sensor pulse, read echo and calculate distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);
 
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(20);
  digitalWrite(trigPin, LOW);
 
  duration = pulseIn(echoPin, HIGH);
 
  distance = duration*0.034/2;

  // upload result
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    http.begin(water_level::SERVER_URL); // Specify the URL
    http.addHeader("Content-Type", "application/json");
    String jsonBody = "{\"distance\":" + String(distance) + "}";

    int httpResponseCode = http.POST(jsonBody);

    if (httpResponseCode == 200) {
      for (int i = 0; i < 10; i++) {
        // flash to indicate success
        digitalWrite(ledPin, LOW);
        delay(100);
        digitalWrite(ledPin, HIGH);
        delay(100);
      }
    } else {
      digitalWrite(ledPin, LOW); // long-on for error
      delay(10000);
    }

    http.end();
  }
}
