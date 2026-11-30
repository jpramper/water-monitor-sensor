// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file jsnsr04t.h
 * @brief Defines Sensor implementation Jsnsr04t.
 */

#pragma once

#include <stdint.h>

#include "sensor.h"


/**
 * @class Jsnsr04t
 * @brief Implements Sensor to control a JSN-SR04T ultrasound sensor.
 */
class Jsnsr04t : public Sensor {
public:
  /**
   * @param [in] trig_pin Esp32 pin dedicated to drive the sensor's trigger pin.
   * @param [in] echo_pin Esp32 pin dedicated to drive the sensor's echo pin.
   * @param [in] pulse_duration Duration in milliseconds for a sensor pulse.
   * @param [in] pulses_per_measure Number of reads (pulse) per measure attempt.
   */
  Jsnsr04t (
    const uint8_t trig_pin = 0, 
    const uint8_t echo_pin = 1,
    const uint8_t pulse_duration = 25,
    const uint8_t pulses_per_measure = 5);

  void init () override;

  void measure () override;

  void measureWithAttempts (uint8_t attempts = 2) override;

  /**
   * @brief Getter for the last measured distance.
   * @return last measured distance in cm
   */ 
  int32_t getDistance ();

  /**
   * @brief Single-sample measurement function.
   * @return -1 if invalid distance, distance in cm otherwise.
   */
  int16_t singleMeasure ();

private:
  /// @brief Arduino pin controlling the sensor's pulse trigger.
  uint8_t trig_pin_;

  /// @brief Arduino pin controlling the sensor's echo pulse output.
  uint8_t echo_pin_;

  /// @brief Duration in microseconds of ultrasound pulse during measurement.
  uint8_t pulse_duration_;

  /** 
   * @brief Number of pulse measurements to be averaged on each measurement 
   * trigger.
  */
  uint8_t pulses_per_measure_;

  /// @brief Last distance measured. -1 if invalid.
  int32_t distance_ = -1;

  /// @brief Minimum sensor distance for a valid reading, in centimeters.
  uint8_t const MIN_DISTANCE_ = 25;

  /// @brief Maximum sensor distance for a valid reading, in centimeters.
  uint16_t const MAX_DISTANCE_ = 400;
};