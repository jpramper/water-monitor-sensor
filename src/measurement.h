// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file measurement.h
 * @brief Defines struct Measurement.
 */

#pragma once

#include <stdint.h>

/**
 * Structure to store a water level measurement data.
 */
struct Measurement {
  char const * const device; ///< Device or series name
  uint8_t const sensor; ///< Sensor number within device
  int32_t const distance; ///< Centimeters (0-65535)
};
