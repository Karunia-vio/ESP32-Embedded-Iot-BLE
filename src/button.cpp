#include <cstring>

#include "button.h"
#include "config.h"


namespace {

constexpr const char* BUTTON_MESSAGES[] = {
    "SOS",
    "MEDICAL",
    "ENGINE",
    "LOGISTICS"
};

bool g_lastReading[config::BUTTON_COUNT] = {};
bool g_stableState[config::BUTTON_COUNT] = {};
unsigned long g_lastDebounceTime[config::BUTTON_COUNT] = {};
bool g_hasPendingEvent = false;
ButtonEvent g_pendingEvent;

ButtonId buttonIdFromIndex(size_t index) {
    switch (index) {
        case 0:
            return ButtonId::Button1;
        case 1:
            return ButtonId::Button2;
        case 2:
            return ButtonId::Button3;
        case 3:
            return ButtonId::Button4;
        default:
            return ButtonId::Unknown;
    }
}

size_t buttonIndexFromId(ButtonId buttonId) {
    switch (buttonId) {
        case ButtonId::Button1:
            return 0;
        case ButtonId::Button2:
            return 1;
        case ButtonId::Button3:
            return 2;
        case ButtonId::Button4:
            return 3;
        default:
            return config::BUTTON_COUNT;
    }
}

}  // namespace

const char* buttonEventMessage(ButtonId buttonId) {
    switch (buttonId) {
        case ButtonId::Button1:
            return "SOS";
        case ButtonId::Button2:
            return "MEDICAL";
        case ButtonId::Button3:
            return "ENGINE";
        case ButtonId::Button4:
            return "LOGISTICS";
        default:
            return "UNKNOWN";
    }
}

void buttonInit() {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        pinMode(config::BUTTON_PINS[i], INPUT_PULLUP);
        g_lastReading[i] = HIGH;
        g_stableState[i] = HIGH;
        g_lastDebounceTime[i] = 0;
    }
}

void buttonLoop() {
    unsigned long now = millis();

    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        bool reading = digitalRead(config::BUTTON_PINS[i]);

        if (reading != g_lastReading[i]) {
            g_lastDebounceTime[i] = now;
            g_lastReading[i] = reading;
        }

        if (now - g_lastDebounceTime[i] < config::BUTTON_DEBOUNCE_MS) {
            continue;
        }

        if (reading == g_stableState[i]) {
            continue;
        }

        g_stableState[i] = reading;

        if (!g_hasPendingEvent) {
            g_pendingEvent.buttonId = buttonIdFromIndex(i);
            g_pendingEvent.pressed = (g_stableState[i] == LOW);
            std::strncpy(g_pendingEvent.message, BUTTON_MESSAGES[i], sizeof(g_pendingEvent.message) - 1);
            g_pendingEvent.message[sizeof(g_pendingEvent.message) - 1] = '\0';
            g_hasPendingEvent = true;
        }
    }
}

bool buttonGetEvent(ButtonEvent& event) {
    if (!g_hasPendingEvent) {
        return false;
    }

    event = g_pendingEvent;
    g_pendingEvent = {};
    g_hasPendingEvent = false;
    return true;
}

bool buttonIsPressed(ButtonId buttonId) {
    const size_t index = buttonIndexFromId(buttonId);
    if (index >= config::BUTTON_COUNT) {
        return false;
    }

    return g_stableState[index] == LOW;
}

void buttonTriggerVirtual(ButtonId buttonId) {
    const size_t index = buttonIndexFromId(buttonId);
    if (index >= config::BUTTON_COUNT) {
        return;
    }

    if (!g_hasPendingEvent) {
        g_pendingEvent.buttonId = buttonId;
        g_pendingEvent.pressed = true;
        std::strncpy(g_pendingEvent.message, BUTTON_MESSAGES[index], sizeof(g_pendingEvent.message) - 1);
        g_pendingEvent.message[sizeof(g_pendingEvent.message) - 1] = '\0';
        g_hasPendingEvent = true;
    }
}