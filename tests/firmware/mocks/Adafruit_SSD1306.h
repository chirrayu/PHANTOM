#ifndef PHANTOM_TEST_ADAFRUIT_SSD1306_H
#define PHANTOM_TEST_ADAFRUIT_SSD1306_H

#include "Wire.h"

constexpr uint8_t SSD1306_WHITE = 1;
constexpr uint8_t SSD1306_BLACK = 0;
constexpr uint8_t SSD1306_SWITCHCAPVCC = 2;

class Adafruit_SSD1306 {
public:
    Adafruit_SSD1306(int, int, TwoWire*, int) {}

    bool begin(uint8_t, uint8_t) {
        ++beginCalls;
        return true;
    }

    void clearDisplay() {}
    void setTextColor(uint8_t) {}
    void setTextSize(uint8_t) {}
    void setCursor(int, int) {}
    void drawRect(int, int, int, int, uint8_t) {}
    void drawLine(int, int, int, int, uint8_t) {}
    void fillRect(int, int, int, int, uint8_t) {}

    template <typename T>
    void print(const T&) {}

    template <typename T>
    void println(const T&) {}

    void println() {}

    void display() {
        ++displayCalls;
    }

    unsigned int beginCalls = 0;
    unsigned int displayCalls = 0;
};

#endif
