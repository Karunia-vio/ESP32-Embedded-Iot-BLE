#ifndef LED_H
#define LED_H

#include <Arduino.h>
#include "config.h"

void ledInit();
void ledSetSystemOn(bool on);
void ledSetButtonPressed(bool on);

// optional (untuk LED lain nanti)
void ledSet(int ledIndex, bool on);

#endif // LED_H
