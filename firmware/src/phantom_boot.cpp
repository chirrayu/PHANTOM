#include "phantom_boot.h"
#include "phantom_config.h"
#include "phantom_hal.h"
#include "phantom_logger.h"
#include "phantom_module_manager.h"

namespace Phantom {

namespace {

BootStatus bootStatus = BootStatus::NOT_STARTED;

bool failBoot(const char* reason) {
    bootStatus = BootStatus::FAILED;
    Logger::log(LogLevel::ERROR, reason);
    return false;
}

}

bool BootManager::begin(UiInitializer initializeUi) {
    if (bootStatus == BootStatus::READY) {
        Logger::log(LogLevel::WARNING, "Boot initialization was already completed.");
        return false;
    }
    if (bootStatus != BootStatus::NOT_STARTED) {
        return false;
    }

    bootStatus = BootStatus::INITIALIZING;
    Logger::begin();
    Logger::log(LogLevel::INFO, "PHANTOM system starting.");

    if (!HAL::begin()) {
        return failBoot("Hardware initialization failed.");
    }
    if (!ConfigManager::begin()) {
        return failBoot("Configuration initialization failed.");
    }
    if (!ModuleManager::begin()) {
        return failBoot("Module Manager initialization failed.");
    }

    const char* const moduleNames[] = {
        "Dashboard",
        "Wi-Fi Diagnostics",
        "Bluetooth",
        "NFC Lab",
        "RF Lab",
        "Settings"
    };
    for (unsigned int i = 0; i < sizeof(moduleNames) / sizeof(moduleNames[0]); ++i) {
        if (!ModuleManager::registerModule(moduleNames[i])) {
            return failBoot("Module registration failed.");
        }
    }
    ModuleManager::listModules();
    ConfigManager::print();

    if (initializeUi == nullptr || !initializeUi()) {
        return failBoot("User interface initialization failed.");
    }

    bootStatus = BootStatus::READY;
    Logger::log(LogLevel::INFO, "PHANTOM system ready.");
    return true;
}

BootStatus BootManager::status() {
    return bootStatus;
}

}
