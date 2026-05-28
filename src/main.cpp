#include <Arduino.h>
#include "ble.h"
#include "button.h"
#include "led.h"

namespace {

String buildButtonMessage(const ButtonEvent& event) {
  String message = "!EVENT,";
  message += event.message;
  message += ",";
  message += event.pressed ? "PRESSED" : "RELEASED";
  message += "*";
  return message;
}

bool anyButtonPressed() {
  return buttonIsPressed(ButtonId::Button1) ||
         buttonIsPressed(ButtonId::Button2) ||
         buttonIsPressed(ButtonId::Button3) ||
         buttonIsPressed(ButtonId::Button4);
}

}  // namespace

void setup() {
  Serial.begin(9600);

  ledInit();
  ledSetSystemOn(true);
  ledSetButtonPressed(false);

  buttonInit();
  bleInit();

  Serial.println("System ready");
}

void loop() {
  bleLoop();
  buttonLoop();

  ledSetButtonPressed(anyButtonPressed());

  ButtonEvent event;
  if (buttonGetEvent(event)) {
    const String bleMessage = buildButtonMessage(event);
    bleSend(bleMessage);

    Serial.print("Button event: ");
    Serial.println(bleMessage);
  }

  delay(10);
}
