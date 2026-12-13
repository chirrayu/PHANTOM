
#ifndef PHANTOM_HAL_H
#define PHANTOM_HAL_H

#include <Arduino.h>

namespace Phantom {

class HAL {
public:
    static bool begin();

    static bool readButton(uint8_t pin);

    static void setPinOutput(uint8_t pin, bool state);

    static bool readPin(uint8_t pin);
};

}

#endif