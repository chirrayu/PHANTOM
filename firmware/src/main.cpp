
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// PHANTOM OS - Core Interface
// Version: 0.1.0
// Target: ESP32-S3
// ==========================================

#ifndef PHANTOM_VERSION
#define PHANTOM_VERSION "0.1.0"
#endif

// OLED configuration
constexpr uint8_t OLED_SDA = 8;
constexpr uint8_t OLED_SCL = 9;
constexpr uint8_t OLED_ADDRESS = 0x3C;

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;

// Navigation buttons
constexpr uint8_t BTN_UP = 4;
constexpr uint8_t BTN_DOWN = 5;
constexpr uint8_t BTN_OK = 6;

// Button debounce
constexpr unsigned long DEBOUNCE_MS = 180;

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);

// Menu entries
const char* menuItems[] = {
    "Dashboard",
    "Wi-Fi Diagnostics",
    "Bluetooth",
    "NFC Lab",
    "RF Lab",
    "Settings"
};

constexpr uint8_t MENU_COUNT =
    sizeof(menuItems) / sizeof(menuItems[0]);

uint8_t selectedItem = 0;

bool menuActive = true;
bool oledReady = false;

unsigned long lastButtonTime = 0;

// ==========================================
// OLED INITIALIZATION
// ==========================================

bool initializeDisplay() {
    Wire.begin(OLED_SDA, OLED_SCL);

    if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
    )) {
        Serial.println("[ERROR] OLED initialization failed.");
        return false;
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.display();

    Serial.println("[OK] OLED initialized.");

    return true;
}

// ==========================================
// BOOT SCREEN
// ==========================================

void drawBootScreen() {
    display.clearDisplay();

    display.drawRect(0, 0, 128, 64, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(22, 7);
    display.println("PHANTOM");

    display.drawLine(8, 29, 120, 29, SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(18, 35);
    display.println("PORTABLE SECURITY");

    display.setCursor(35, 45);
    display.println("PLATFORM");

    display.setCursor(8, 55);
    display.println("INITIALIZING...");

    display.display();

    delay(1200);
}

// ==========================================
// MAIN MENU
// ==========================================

void drawMenu() {
    display.clearDisplay();

    // Header
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("PHANTOM OS");

    display.setCursor(91, 0);
    display.println("0.1");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    // Show four menu items at a time
    uint8_t firstVisible = 0;

    if (selectedItem >= 4) {
        firstVisible = selectedItem - 3;
    }

    for (uint8_t i = 0; i < 4; i++) {
        uint8_t itemIndex = firstVisible + i;

        if (itemIndex >= MENU_COUNT) {
            break;
        }

        int y = 14 + (i * 12);

        if (itemIndex == selectedItem) {
            display.fillRect(0, y - 1, 128, 11, SSD1306_WHITE);
            display.setTextColor(SSD1306_BLACK);
        } else {
            display.setTextColor(SSD1306_WHITE);
        }

        display.setCursor(3, y);
        display.print(itemIndex == selectedItem ? ">" : " ");
        display.print(menuItems[itemIndex]);

        display.setTextColor(SSD1306_WHITE);
    }

    // Footer
    display.drawLine(0, 59, 127, 59, SSD1306_WHITE);
    display.setCursor(0, 60);
    display.print("UP/DOWN  OK: SELECT");

    display.display();
}

// ==========================================
// MODULE PLACEHOLDER SCREENS
// ==========================================

void drawModuleScreen() {
    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(menuItems[selectedItem]);

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(5, 20);

    switch (selectedItem) {
        case 0:
            display.println("System Dashboard");
            display.println();
            display.println("MCU: ESP32-S3");
            display.println("Status: ONLINE");
            display.println("Mode: PASSIVE");
            break;

        case 1:
            display.println("Wi-Fi Diagnostics");
            display.println();
            display.println("Module: PLANNED");
            display.println("Mode: SIMULATION");
            break;

        case 2:
            display.println("Bluetooth Lab");
            display.println();
            display.println("Module: PLANNED");
            display.println("Mode: SIMULATION");
            break;

        case 3:
            display.println("NFC Research Lab");
            display.println();
            display.println("Module: PLANNED");
            display.println("Mode: SIMULATION");
            break;

        case 4:
            display.println("RF Research Lab");
            display.println();
            display.println("Module: PLANNED");
            display.println("Mode: SIMULATION");
            break;

        case 5:
            display.println("System Settings");
            display.println();
            display.println("Firmware: 0.1.0");
            display.println("Device: ESP32-S3");
            display.println("Mode: Passive");
            break;
    }

    display.drawLine(0, 54, 127, 54, SSD1306_WHITE);

    display.setCursor(0, 56);
    display.println("OK: BACK");

    display.display();
}

// ==========================================
// BUTTON HANDLING
// ==========================================

bool buttonPressed(uint8_t pin) {
    if (digitalRead(pin) == LOW) {
        if (millis() - lastButtonTime > DEBOUNCE_MS) {
            lastButtonTime = millis();
            return true;
        }
    }

    return false;
}

void handleButtons() {
    if (buttonPressed(BTN_UP)) {
        if (menuActive) {
            selectedItem =
                (selectedItem + MENU_COUNT - 1) % MENU_COUNT;

            drawMenu();
        }

        Serial.println("[INPUT] UP");
    }

    if (buttonPressed(BTN_DOWN)) {
        if (menuActive) {
            selectedItem =
                (selectedItem + 1) % MENU_COUNT;

            drawMenu();
        }

        Serial.println("[INPUT] DOWN");
    }

    if (buttonPressed(BTN_OK)) {
        menuActive = !menuActive;

        if (menuActive) {
            drawMenu();
            Serial.println("[UI] Main menu opened.");
        } else {
            drawModuleScreen();
            Serial.print("[UI] Selected: ");
            Serial.println(menuItems[selectedItem]);
        }
    }
}

// ==========================================
// SYSTEM SETUP
// ==========================================

void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);

    Serial.println();
    Serial.println("================================");
    Serial.println("          PHANTOM OS");
    Serial.println("================================");

    Serial.println("System: Initializing");
    Serial.println("MCU: ESP32-S3");
    Serial.printf("Firmware: %s\n", PHANTOM_VERSION);
    Serial.println("Mode: Passive Research");

    oledReady = initializeDisplay();

    if (oledReady) {
        drawBootScreen();
        drawMenu();

        Serial.println("[UI] Main menu initialized.");
    }

    Serial.println("[SYSTEM] PHANTOM ONLINE");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {
    if (oledReady) {
        handleButtons();
    }

    delay(10);
}
