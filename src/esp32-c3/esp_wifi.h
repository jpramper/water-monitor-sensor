// Copyright 2026 Juan Pablo Ramirez
// SPDX-License-Identifier: MIT

/**
 * @file esp_wifi.h
 * @brief Defines Network implementation EspWifi.
 */

#pragma once

#include <stdint.h>
#include <string>
#include <WiFi.h>

#include "network.h"


/**
 * @class EspWifi
 * @brief Implements Network to control the esp32-c3 wifi module.
 */
class EspWifi : public Network {
public:
  /**
   * Optionally allows defining network ip values to skip DHCP negotiation 
   * (speeds up connection to network).
   * 
   * @param [in] led_pin pin number for led to show wifi activity
   * (-1 to deactivate led signaling)
   */
  EspWifi (
    const int8_t led_pin,
    char const * const ssid, 
    char const * const password,
    char const * const collector_url,
    IPAddress const & localIP = IPAddress(),
    IPAddress const & gateway = IPAddress(),
    IPAddress const & subnet = IPAddress(),
    IPAddress const & primaryDNS = IPAddress());

  /**
   * @param [in] timeout Milliseconds to attempt connection before aborting.
   */
  void connect (uint16_t timeout = 10000) override;

  void sendMeasurement (
    char const * const device,
    uint16_t const distance) override;

private:
  /// @brief Whether there is an active connection.
  bool connected_;

  /// @brief Whether or not to show wifi activity through led blinking.
  bool activity_led_;
  /// @brief Arduino pin controlling onboard led.
  uint8_t led_pin_;

  /// @brief Network name to connect to.
  char const * ssid_;
  /// @brief Password for ssid_.
  char const * password_;

  /// @brief Data collector ip address.
  char const * server_url_;

  /// @brief This device's ip address within the network.
  IPAddress localIP_ ;
  /// @brief Network's default gateway.
  IPAddress gateway_;
  /// @brief Network's subnet mask.
  IPAddress subnet_;
  /// @brief Network's primary DNS address.
  IPAddress primaryDNS_;
};
