#ifndef PHANTOM_TEST_WIRE_H
#define PHANTOM_TEST_WIRE_H

#include <stdint.h>

class TwoWire {
public:
    void begin(uint8_t, uint8_t) {}
};

extern TwoWire Wire;

#endif
