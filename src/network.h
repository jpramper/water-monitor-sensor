// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file network.h
 * @brief Defines abstract class Network.
 */

#pragma once

#include <string>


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
   * @brief Polls device name from data collector.
   */
  virtual void pollDeviceName () = 0;

  /**
   * @brief Sends a measurement to the data collector.
   * 
   * @param [in] device Device or series name
   * @param [in] sensor Sensor number
   * @param [in] distance Centimeters (0-65535)
   */
  virtual void sendMeasurement (
    char const * const device,
    uint8_t const sensor,
    int32_t const distance) = 0;
};
