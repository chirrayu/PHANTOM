
#include "phantom_logger.h"

namespace Phantom {

void Logger::begin(unsigned long baud) {
    static bool initialized = false;
    if (initialized) {
        return;
    }

    Serial.begin(baud);
    delay(100);

    initialized = true;
    log(LogLevel::INFO, "PHANTOM Logger initialized.");
}

void Logger::log(LogLevel level, const char* message) {
    const char* prefix = "";

    switch (level) {
        case LogLevel::DEBUG:
            prefix = "[DEBUG]";
            break;

        case LogLevel::INFO:
            prefix = "[INFO]";
            break;

        case LogLevel::WARNING:
            prefix = "[WARNING]";
            break;

        case LogLevel::ERROR:
            prefix = "[ERROR]";
            break;

        case LogLevel::CRITICAL:
            prefix = "[CRITICAL]";
            break;
    }

    Serial.print(prefix);
    Serial.print(" ");
    Serial.println(message);
}

}
