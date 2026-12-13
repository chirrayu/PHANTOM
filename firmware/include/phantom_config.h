
#ifndef PHANTOM_CONFIG_H
#define PHANTOM_CONFIG_H

#include <Arduino.h>

namespace Phantom {

struct DeviceConfig {
    const char* deviceName;
    const char* firmwareVersion;
    bool passiveMode;
    uint8_t displayBrightness;
};

class ConfigManager {
public:
    static bool begin();
    static const DeviceConfig& get();
    static bool validate(const DeviceConfig& config);
    static void print();
};

}

#endif
