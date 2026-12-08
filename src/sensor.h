// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file sensor.h
 * @brief Defines abstract class Sensor.
 */

#pragma once

#include <stdint.h>


/**
 * @class Sensor
 * @brief Abstract class representing a sensor.
 */
class Sensor {
public:
  /**
   * @brief Standard virtual destructor.
   */
  virtual ~Sensor () = default;

  /**
   * @brief Sensor initialization routine.
   */
  virtual void init () = 0;

  /**
   * @brief Collects a measure.
   */
  virtual void measure () = 0;

  /**
   * @brief Collects a measure, with a max number of attempts until getting 
   * a good reading.
   * @param [in] attempts Number of times to try the measure.
   */
  virtual void measureWithAttempts (uint8_t attempts) = 0;
};
