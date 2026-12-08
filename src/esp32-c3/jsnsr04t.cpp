// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT


#include <Arduino.h>
#include <stdint.h>

#include "jsnsr04t.h"


/** 
 * Used in Jsnsr04t::measureWithAttempts, defines delay between measurement
 * attempts.
 */
uint16_t const ATTEMPT_DELAY = 300;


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

int16_t Jsnsr04t::singleMeasure () {
  unsigned long duration;
  
  // send sensor pulse, read echo and calculate distance
  digitalWrite(trig_pin_, LOW);
  delayMicroseconds(10);

  digitalWrite(trig_pin_, HIGH);
  delayMicroseconds(pulse_duration_);
  digitalWrite(trig_pin_, LOW);

  duration = pulseIn(echo_pin_, HIGH, 30000UL);
  if (duration == 0) {
    return -1; // timeout / no echo
  }

  float distanceCm = (duration * 0.0343f) / 2.0f;

  if (distanceCm < MIN_DISTANCE_ || distanceCm > MAX_DISTANCE_) {
    return -1; // out of range / false close reading
  }

  return (int16_t) distanceCm;
}

void Jsnsr04t::measure () {
  int16_t readings[pulses_per_measure_];
  uint8_t valid_readings = 0;

  for (int i = 0; i < pulses_per_measure_; i++) {
    int16_t dist = singleMeasure();
    
    if (dist > 0) readings[valid_readings++] = dist;
    
    delay(100);
  }

  if (valid_readings > 0) {
    for (uint8_t i = 0; i < valid_readings - 1; i++) {
      for (uint8_t j = i + 1; j < valid_readings; j++) {
        if (readings[j] < readings[i]) {
          int16_t temp = readings[i];
          readings[i] = readings[j];
          readings[j] = temp;
        }
      }
    }

    distance_ = readings[valid_readings / 2];
  }
  else distance_ = -1;
}

void Jsnsr04t::measureWithAttempts (uint8_t attempts) {

  uint8_t current_attempt = 0;
  do {
    measure();
    delay(ATTEMPT_DELAY);
  } while (++current_attempt < attempts && distance_ < 0);
}

int32_t Jsnsr04t::getDistance () {
  return distance_;
}
