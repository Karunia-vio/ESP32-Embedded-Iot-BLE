#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

namespace config {
// ble Configuration
constexpr char DEVICE_NAME[] = "BLE Test";
constexpr char SERVICE_UUID[] = "cdb21f92-83c3-452d-b530-c6b157bc4e91";
constexpr char CHARACTERISTIC_TX_UUID[] = "b7b311c6-1771-4db7-b248-da8df6f0e132";
constexpr char CHARACTERISTIC_RX_UUID[] = "6ef9b130-761a-4594-80a0-bfa0731e9687";
constexpr bool AUTO_TEST_NOTIFY_ENABLED = true;
constexpr unsigned long NOTIFY_INTERVAL_MS = 5000;
constexpr char DEFAULT_NOTIFY_MESSAGE[] = "TEST!";
constexpr uint16_t BLE_TASK_STACK = 6144;
constexpr UBaseType_t BLE_TASK_PRIORITY = 1;
constexpr uint32_t BLE_TASK_DELAY_MS = 10;

//button Configuration
constexpr size_t BUTTON_COUNT = 4;
constexpr uint8_t BUTTON_PINS[BUTTON_COUNT] = {13, 12, 14, 27};
constexpr unsigned long BUTTON_DEBOUNCE_MS = 40;

//led Configuration
const int LED1_PIN = 2;
const int LED2_PIN = 4;
const int LED3_PIN = 5;
} // namespace config

#endif // CONFIG_H
