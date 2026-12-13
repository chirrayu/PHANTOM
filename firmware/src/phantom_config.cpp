
#include "phantom_config.h"
#include "phantom_logger.h"

namespace Phantom {

namespace {

const DeviceConfig safeDefaults = {
    "PHANTOM",
    PHANTOM_VERSION,
    true,
    100
};

DeviceConfig deviceConfig = safeDefaults;
bool initialized = false;

}

bool ConfigManager::validate(const DeviceConfig& config) {
    return config.deviceName != nullptr &&
        config.deviceName[0] != '\0' &&
        config.firmwareVersion != nullptr &&
        config.firmwareVersion[0] != '\0' &&
        config.displayBrightness <= 100;
}

bool ConfigManager::begin() {
    if (initialized) {
        return true;
    }

    if (!validate(deviceConfig)) {
        deviceConfig = safeDefaults;
        if (!validate(deviceConfig)) {
            Logger::log(LogLevel::CRITICAL, "Safe configuration defaults are invalid.");
            return false;
        }
        Logger::log(LogLevel::WARNING, "Invalid configuration; safe defaults restored.");
    }

    initialized = true;
    Logger::log(LogLevel::INFO, "Configuration Manager initialized.");
    return true;
}

const DeviceConfig& ConfigManager::get() {
    return deviceConfig;
}

void ConfigManager::print() {
    Serial.println("===== PHANTOM CONFIG =====");

    Serial.print("Device: ");
    Serial.println(deviceConfig.deviceName);

    Serial.print("Firmware: ");
    Serial.println(deviceConfig.firmwareVersion);

    Serial.print("Passive Mode: ");
    Serial.println(deviceConfig.passiveMode ? "ON" : "OFF");

    Serial.print("Display Brightness: ");
    Serial.println(deviceConfig.displayBrightness);

    Serial.println("==========================");
}

}
