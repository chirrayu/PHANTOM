
#ifndef PHANTOM_MODULE_MANAGER_H
#define PHANTOM_MODULE_MANAGER_H

#include <Arduino.h>

namespace Phantom {

enum class ModuleStatus {
    INACTIVE,
    READY,
    RUNNING,
    ERROR
};

struct Module {
    const char* name;
    ModuleStatus status;
};

class ModuleManager {
public:
    static bool begin();

    static bool registerModule(const char* name);

    static void listModules();
};

}

#endif