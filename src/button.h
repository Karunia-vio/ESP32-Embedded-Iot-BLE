#ifndef BUTTON_MODULE_H
#define BUTTON_MODULE_H

#include <Arduino.h>

enum class ButtonId : uint8_t {
    Button1 = 0,
    Button2,
    Button3,
    Button4,
    Unknown
};

struct ButtonEvent {
    ButtonId buttonId = ButtonId::Unknown;
    bool pressed = false;
    char message[64];
};

void buttonInit();
void buttonLoop();
bool buttonGetEvent(ButtonEvent& event);
const char* buttonEventMessage(ButtonId buttonId);
bool buttonIsPressed(ButtonId buttonId = ButtonId::Button1);
void buttonTriggerVirtual(ButtonId buttonId);

#endif
