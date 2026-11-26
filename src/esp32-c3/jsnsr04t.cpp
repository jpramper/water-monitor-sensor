// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT


#include <Arduino.h>
#include <stdint.h>

#include "jsnsr04t.h"


namespace {
  int16_t pulseMeasure (
    const uint8_t trig_pin = 0, 
    const uint8_t echo_pin = 1,
    const uint8_t pulse_duration = 20) {
    long duration;
    
    // send sensor pulse, read echo and calculate distance
    digitalWrite(trig_pin, LOW);
    delayMicroseconds(10);
  
    digitalWrite(trig_pin, HIGH);
    delayMicroseconds(pulse_duration);
    digitalWrite(trig_pin, LOW);
  
    duration = pulseIn(echo_pin, HIGH, 35000UL);
  
    return (int16_t) duration*0.034/2;
  }
}

Jsnsr04t::Jsnsr04t (
    const uint8_t trig_pin, 
    const uint8_t echo_pin,
    const uint8_t pulse_duration,
    const uint8_t pulses_per_measure)
    : trig_pin_(trig_pin),
    echo_pin_(echo_pin),
    pulse_duration_(pulse_duration),
    pulses_per_measure_(pulses_per_measure) {}

void Jsnsr04t::init () {
  pinMode(trig_pin_, OUTPUT);
  pinMode(echo_pin_, INPUT);
}

void Jsnsr04t::measure () {
  uint32_t distance_total = 0;

  for (int i = 0; i < pulses_per_measure_; i++) {
    distance_total += pulseMeasure(trig_pin_, echo_pin_, pulse_duration_);
    delay(70);
  }

  distance_ = distance_total / pulses_per_measure_;
}

uint16_t Jsnsr04t::getDistance () {
  return distance_;
}
