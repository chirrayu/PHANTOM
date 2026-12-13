
#include "phantom_hal.h"
#include "phantom_logger.h"

namespace Phantom {

bool HAL::begin() {
    static bool initialized = false;
    if (initialized) {
        return true;
    }

    pinMode(4, INPUT_PULLUP);
    pinMode(5, INPUT_PULLUP);
    pinMode(6, INPUT_PULLUP);

    initialized = true;
    Logger::log(LogLevel::INFO, "Hardware initialized.");
    return true;
}

bool HAL::readButton(uint8_t pin) {
    return digitalRead(pin) == LOW;
}

void HAL::setPinOutput(uint8_t pin, bool state) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, state ? HIGH : LOW);
}

bool HAL::readPin(uint8_t pin) {
    return digitalRead(pin) == HIGH;
}

}
