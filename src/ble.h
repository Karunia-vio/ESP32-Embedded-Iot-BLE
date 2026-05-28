#ifndef BLE_MODULE_H
#define BLE_MODULE_H

#include <Arduino.h>

void bleInit();
void bleLoop();
bool bleIsConnected();
void bleSend(const String& msg);

#endif

