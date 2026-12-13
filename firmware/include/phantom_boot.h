#ifndef PHANTOM_BOOT_H
#define PHANTOM_BOOT_H

namespace Phantom {

enum class BootStatus {
    NOT_STARTED,
    INITIALIZING,
    READY,
    FAILED
};

class BootManager {
public:
    using UiInitializer = bool (*)();

    static bool begin(UiInitializer initializeUi);
    static BootStatus status();
};

}

#endif
