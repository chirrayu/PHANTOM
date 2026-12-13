# Phase 1 firmware limitations

PHANTOM v0.2.0 establishes the core firmware architecture. It does not provide
functional wireless or protocol testing capabilities.

## Configuration

- Configuration is held in RAM and reset to defaults on reboot.
- The device name, firmware version, passive mode, and brightness are not
  user-adjustable.
- Brightness is validated as a value from 0 to 100, but is not applied to the
  OLED.
- Passive mode defaults to enabled; no active protocol operation is
  implemented in this phase.

## Boot and modules

- Boot initialization is single-shot. A second call after READY is rejected;
  failures remain latched until the device restarts.
- Modules are registered by display name only. They have no identifiers,
  execution lifecycle, enable/disable control, or protocol implementation.
- An OLED initialization failure is logged and leaves the menu unavailable.

## Hardware and interface

- The HAL covers basic GPIO operations and fixed button pins only.
- The host-side UI test verifies that drawing routines are invoked and that
  UP/DOWN/OK navigation changes the application state. It does not verify OLED
  pixels, I2C wiring, or physical button behavior; those still require Wokwi or
  ESP32-S3 verification.
- The 180 ms button debounce is implemented in the UI and is not configurable.

## Host-side core checks

On Windows with MinGW-w64 `g++` and its linker on `PATH` (or from an MSYS2
MinGW64 shell), run from the repository root:

```powershell
g++ -std=c++11 -I tests/firmware/mocks -I firmware/include tests/firmware/test_core.cpp firmware/src/main.cpp firmware/src/phantom_boot.cpp firmware/src/phantom_config.cpp firmware/src/phantom_hal.cpp firmware/src/phantom_logger.cpp firmware/src/phantom_module_manager.cpp -o $env:TEMP\phantom-core-tests.exe
& $env:TEMP\phantom-core-tests.exe
```
