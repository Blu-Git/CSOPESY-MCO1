#pragma once

#include "Config.h"
#include <string>

/**
 * @file Initializer.h
 * @brief Parses config.txt and validates system initialization parameters.
 * @author Role 1
 */
class Initializer {
public:
  Initializer();

  /**
   * @brief Reads and parses system parameters from the specified config file.
   *
   * Reads space-separated key-value pairs (ignoring comments starting with '#').
   * Validates CPU parameters (MCO1) and memory management parameters (MO2).
   *
   * @param filepath Path to the configuration file (defaults to "config.txt").
   * @return true If the file was successfully opened, all values parsed, and passed validation.
   * @return false If the file could not be opened, has syntax errors, or values violate constraints.
   */
  bool loadConfig(const std::string &filepath = "config.txt");

  /**
   * @brief Retrieves the active validated configuration.
   * @return const SystemConfig& Reference to the loaded configuration struct.
   */
  const SystemConfig &getConfig() const;

  /**
   * @brief Checks whether the system has been successfully initialized via loadConfig().
   * @return true If system is initialized.
   * @return false If "initialize" has not yet been executed successfully.
   */
  bool getIsInitialized() const;

  /**
   * @brief Helper function to check if an unsigned integer is a power of 2.
   * @param n Value to test.
   * @return true If n > 0 and n is a power of 2.
   * @return false Otherwise.
   */
  static bool isPowerOfTwo(uint32_t n);

private:
  SystemConfig config;
  bool isInitialized;

  /**
   * @brief Strips enclosing quotation marks from a token (e.g. "\"rr\"" -> "rr").
   * @param str The raw string token.
   * @return std::string Cleaned token.
   */
  static std::string cleanToken(const std::string &str);
};
