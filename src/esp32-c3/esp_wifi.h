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
#include "measurement.h"


/**
 * @class EspWifi
 * @brief Implements Network to control the esp32-c3 wifi module.
 */
class EspWifi : public Network {
public:
  /**
   * @brief Optionally allows defining device ip and nerwork values to skip 
   * DHCP negotiation - speeds up connection. 
   * 
   * @param [in] led_pin pin number for led to show wifi activity
   * (-1 to deactivate led signaling)
   * @param [in] ssid Network identifier.
   * @param [in] password Password for network.
   * @param [in] device_name Initial device name.
   * @param [in] url_device_name url to get device name from.
   * @param [in] url_upload url to post telemetry data to.
   * @param [in] local_ip Optional for DHCP skip - This device's ip.
   * @param [in] gateway Optional for DHCP skip - Network's gateway.
   * @param [in] subnet_mask Optional for DHCP skip - Network's subnet mask.
   * @param [in] primary_dns Optional for DHCP skip - Network's primary DNS address.
   */
  EspWifi (
    const int8_t led_pin,
    char const * const ssid, 
    char const * const password,
    String device_name,
    char const * const url_device_name,
    char const * const url_upload,
    IPAddress const & local_ip = IPAddress(),
    IPAddress const & gateway = IPAddress(),
    IPAddress const & subnet_mask = IPAddress(),
    IPAddress const & primary_dns = IPAddress());

  /**
   * @param [in] timeout Milliseconds to attempt connection before aborting.
   */
  void connect (uint16_t timeout = 10000) override;

  void pollConfig (uint8_t & sleepDuration) override;

  void sendMeasurements (
    Measurement const measurementArr [],
    uint8_t const count
  ) override;

  /// @brief Getter for device name.
  char const * getDeviceName();

  /// @brief Indicates if wifi is connected, through connected_.
  bool connected ();

private:
  /** 
   * @brief Whether there is an active connection.
   * This is an intended wrapper over Wifi.status().
   */
  bool connected_;

  /// @brief Whether or not to show wifi activity through led blinking.
  bool activity_led_;
  /// @brief Arduino pin controlling onboard led.
  uint8_t led_pin_;

  /// @brief Network name to connect to.
  char const * ssid_;
  /// @brief Password for ssid_.
  char const * password_;

  /// @brief Device name to include in telemetry data.
  String device_name_;

  /// @brief Url to get device name from.
  char const * url_device_name_;
  /// @brief Url to post telemetry data to.
  char const * url_upload_;

  /// @brief This device's ip address within the network.
  IPAddress local_ip_ ;
  /// @brief Network's default gateway.
  IPAddress gateway_;
  /// @brief Network's subnet mask.
  IPAddress subnet_;
  /// @brief Network's primary DNS address.
  IPAddress primary_dns_;
};
