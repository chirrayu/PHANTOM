
#include "phantom_module_manager.h"
#include "phantom_logger.h"

namespace Phantom {

namespace {

constexpr uint8_t MAX_MODULES = 10;
Module modules[MAX_MODULES];
uint8_t moduleCount = 0;
bool initialized = false;

}

bool ModuleManager::begin() {
    if (initialized) {
        return true;
    }

    moduleCount = 0;
    initialized = true;
    Logger::log(LogLevel::INFO, "Module Manager initialized.");
    return true;
}

bool ModuleManager::registerModule(const char* name) {
    if (!initialized || name == nullptr || name[0] == '\0' ||
        moduleCount >= MAX_MODULES) {
        Logger::log(LogLevel::ERROR, "Module registration failed.");
        return false;
    }

    modules[moduleCount].name = name;
    modules[moduleCount].status = ModuleStatus::READY;

    moduleCount++;

    Logger::log(LogLevel::INFO, "Module registered.");

    return true;
}

void ModuleManager::listModules() {
    Serial.println("===== PHANTOM MODULES =====");

    for (uint8_t i = 0; i < moduleCount; i++) {
        Serial.print(i + 1);
        Serial.print(". ");
        Serial.println(modules[i].name);
    }

    Serial.println("===========================");
}

}