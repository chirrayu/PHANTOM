#include <cassert>
#include <cstring>

#include "Arduino.h"
#include "Adafruit_SSD1306.h"
#include "phantom_boot.h"
#include "phantom_config.h"

MockSerial Serial;
TwoWire Wire;

namespace {

unsigned long currentMillis = 0;
uint8_t digitalInputs[64] = {};
bool inputConfigured[64] = {};
unsigned int duplicateUiInitializationCount = 0;

bool initializeDuplicateUi() {
    ++duplicateUiInitializationCount;
    return true;
}

}

void delay(unsigned long) {}
unsigned long millis() { return currentMillis; }
void pinMode(uint8_t, uint8_t) {}
int digitalRead(uint8_t pin) {
    return pin < 64 && inputConfigured[pin] ? digitalInputs[pin] : HIGH;
}
void digitalWrite(uint8_t, uint8_t) {}

namespace MockArduino {
void setMillis(unsigned long value) {
    currentMillis = value;
}

void setDigitalInput(uint8_t pin, uint8_t value) {
    if (pin < 64) {
        digitalInputs[pin] = value;
        inputConfigured[pin] = true;
    }
}

}

extern Adafruit_SSD1306 display;
extern uint8_t selectedItem;
extern bool menuActive;
extern bool oledReady;
void setup();
void loop();

int main() {
    const Phantom::DeviceConfig& defaults = Phantom::ConfigManager::get();
    assert(defaults.deviceName != nullptr);
    assert(defaults.firmwareVersion != nullptr);
    assert(std::strcmp(defaults.deviceName, "PHANTOM") == 0);
    assert(std::strcmp(defaults.firmwareVersion, "0.2.0") == 0);
    assert(defaults.passiveMode);
    assert(defaults.displayBrightness == 100);
    assert(Phantom::ConfigManager::validate(defaults));

    const Phantom::DeviceConfig minimumBrightness = {"PHANTOM", "0.2.0", true, 0};
    const Phantom::DeviceConfig emptyName = {"", "0.2.0", true, 100};
    const Phantom::DeviceConfig missingVersion = {"PHANTOM", nullptr, true, 100};
    const Phantom::DeviceConfig excessiveBrightness = {"PHANTOM", "0.2.0", true, 101};
    assert(Phantom::ConfigManager::validate(minimumBrightness));
    assert(!Phantom::ConfigManager::validate(emptyName));
    assert(!Phantom::ConfigManager::validate(missingVersion));
    assert(!Phantom::ConfigManager::validate(excessiveBrightness));

    assert(Phantom::ConfigManager::begin());
    const Phantom::DeviceConfig& initialized = Phantom::ConfigManager::get();
    assert(initialized.deviceName != nullptr);
    assert(initialized.firmwareVersion != nullptr);
    assert(initialized.passiveMode);
    assert(initialized.displayBrightness == 100);
    assert(Phantom::BootManager::status() == Phantom::BootStatus::NOT_STARTED);
    setup();
    assert(Phantom::BootManager::status() == Phantom::BootStatus::READY);
    assert(oledReady);
    assert(display.beginCalls == 1);
    assert(display.displayCalls >= 3);
    assert(selectedItem == 0);
    assert(menuActive);

    assert(!Phantom::BootManager::begin(initializeDuplicateUi));
    assert(Phantom::BootManager::status() == Phantom::BootStatus::READY);
    assert(duplicateUiInitializationCount == 0);
    assert(display.beginCalls == 1);

    unsigned int previousRenderCount = display.displayCalls;
    MockArduino::setMillis(200);
    MockArduino::setDigitalInput(4, LOW);
    loop();
    assert(selectedItem == 5);
    assert(display.displayCalls > previousRenderCount);

    MockArduino::setDigitalInput(4, HIGH);
    previousRenderCount = display.displayCalls;
    MockArduino::setMillis(400);
    MockArduino::setDigitalInput(5, LOW);
    loop();
    assert(selectedItem == 0);
    assert(display.displayCalls > previousRenderCount);

    MockArduino::setDigitalInput(5, HIGH);
    previousRenderCount = display.displayCalls;
    MockArduino::setMillis(600);
    MockArduino::setDigitalInput(6, LOW);
    loop();
    assert(!menuActive);
    assert(display.displayCalls > previousRenderCount);

    MockArduino::setDigitalInput(6, HIGH);
    previousRenderCount = display.displayCalls;
    MockArduino::setMillis(800);
    MockArduino::setDigitalInput(6, LOW);
    loop();
    assert(menuActive);
    assert(display.displayCalls > previousRenderCount);
}
