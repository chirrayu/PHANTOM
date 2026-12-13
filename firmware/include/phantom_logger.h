
#ifndef PHANTOM_LOGGER_H
#define PHANTOM_LOGGER_H

#include <Arduino.h>

namespace Phantom {

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

class Logger {
public:
    static void begin(unsigned long baud = 115200);

    static void log(LogLevel level, const char* message);
};

}

#endif
