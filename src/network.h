// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file network.h
 * @brief Defines abstract class Network.
 */

#pragma once

#include "measurement.h"


/**
 * @class Network
 * @brief Abstract class representing an information transmitter.
 */
class Network {
public:
  /**
   * @brief Standard virtual destructor.
   */
  virtual ~Network () = default;

  /**
   * @brief Network initialization routine.
   * 
   * @param [in] timeout Connection timeout in milliseconds (abort after this).
   */
  virtual void connect (uint16_t const timeout) = 0;

  /**
   * @brief Polls device name and sleep cycle duration from data collector.
   */
  virtual void pollConfig (uint8_t & sleepDuration) = 0;

  /**
   * @brief Sends a measurement to the data collector.
   * 
   * @param [in] measurementArr Array of measurements to upload
   * @param [in] count Number of measurements to upload (size: measurementArr)
   */
  virtual void sendMeasurements (
    Measurement const measurementArr [],
    uint8_t const count
  ) = 0;
};
