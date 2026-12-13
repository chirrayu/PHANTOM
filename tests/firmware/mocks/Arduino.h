#ifndef PHANTOM_TEST_ARDUINO_H
#define PHANTOM_TEST_ARDUINO_H

#include <stdint.h>

#ifndef PHANTOM_VERSION
#define PHANTOM_VERSION "0.2.0"
#endif

constexpr uint8_t LOW = 0;
constexpr uint8_t HIGH = 1;
constexpr uint8_t INPUT_PULLUP = 2;
constexpr uint8_t OUTPUT = 3;

class MockSerial {
public:
    void begin(unsigned long) {}

    template <typename T>
    void print(const T&) {}

    template <typename T>
    void println(const T&) {}

    void println() {}
};

extern MockSerial Serial;

void delay(unsigned long duration);
unsigned long millis();
void pinMode(uint8_t pin, uint8_t mode);
int digitalRead(uint8_t pin);
void digitalWrite(uint8_t pin, uint8_t value);

namespace MockArduino {
void setMillis(unsigned long value);
void setDigitalInput(uint8_t pin, uint8_t value);
}

#endif
