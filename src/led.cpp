#include <Arduino.h>
#include "led.h"
#include "config.h"

void ledInit() {
    pinMode(config::LED1_PIN, OUTPUT);
    pinMode(config::LED2_PIN, OUTPUT);
    pinMode(config::LED3_PIN, OUTPUT);
}

void ledSetSystemOn(bool on) {
    digitalWrite(config::LED1_PIN, on ? HIGH : LOW);
}

void ledSetButtonPressed(bool on) {
    digitalWrite(config::LED2_PIN, on ? HIGH : LOW);
}

// optional generic function
void ledSet(int ledIndex, bool on) {
    int pin = -1;

    switch (ledIndex) {
        case 1: pin = config::LED1_PIN; break;
        case 2: pin = config::LED2_PIN; break;
        case 3: pin = config::LED3_PIN; break;
        default: return;
    }

    digitalWrite(pin, on ? HIGH : LOW);
}
