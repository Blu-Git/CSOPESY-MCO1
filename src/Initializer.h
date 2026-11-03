#pragma once

#include "Config.h"
#include <string>

class Initializer {
public:
  Initializer();

  // Returns false and keeps the previous config
  // if the file is missing or invalid.
  bool loadConfig(const std::string &filepath = "config.txt");

  const SystemConfig &getConfig() const;
  bool getIsInitialized() const;

private:
  SystemConfig config;
  bool isInitialized;

  // Cleans stuff like "\"rr\"" -> "rr"
  static std::string cleanToken(const std::string &str);
};
