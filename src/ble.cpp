#include "ble.h"
#include "config.h"
#include "button.h"
#include "led.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

namespace {

BLECharacteristic* g_txCharacteristic = nullptr;
bool g_deviceConnected = false;
unsigned long g_lastNotifyMs = 0;

static void handleBleCommand(const std::string& value) {
    if (value == "BUTTON1") {
        ledSetButtonPressed(true);
        buttonTriggerVirtual(ButtonId::Button1);
        Serial.println("Button 1 Triggered from BLE");
    } else if (value == "BUTTON2") {
        ledSetButtonPressed(true);
        buttonTriggerVirtual(ButtonId::Button2);
        Serial.println("Button 2 Triggered from BLE");
    } else if (value == "BUTTON3") {
        ledSetButtonPressed(true);
        buttonTriggerVirtual(ButtonId::Button3);
        Serial.println("Button 3 Triggered from BLE");
    } else if (value == "BUTTON4") {
        ledSetButtonPressed(true);
        buttonTriggerVirtual(ButtonId::Button4);
        Serial.println("Button 4 Triggered from BLE");
    } else {
        Serial.println("Unknown Command");
    }
}

class MyServerCallbacks : public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) override {
        (void)pServer;
        g_deviceConnected = true;
        Serial.println("Device Connected");
    }

    void onDisconnect(BLEServer* pServer) override {
        (void)pServer;
        g_deviceConnected = false;
        Serial.println("Device Disconnected");
        BLEDevice::startAdvertising();
    }
};

class RXCallbacks : public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic* pCharacteristic) override {
        std::string value = pCharacteristic->getValue();

        if (!value.empty()) {
            Serial.print("Received: ");
            Serial.println(value.c_str());
            handleBleCommand(value);
        }
    }
};

}  // namespace

void bleInit() {
    BLEDevice::init(config::DEVICE_NAME);

    BLEServer* pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());

    BLEService* pService = pServer->createService(config::SERVICE_UUID);

    g_txCharacteristic = pService->createCharacteristic(
        config::CHARACTERISTIC_TX_UUID,
        BLECharacteristic::PROPERTY_NOTIFY
    );
    g_txCharacteristic->addDescriptor(new BLE2902());

    BLECharacteristic* pRxCharacteristic = pService->createCharacteristic(
        config::CHARACTERISTIC_RX_UUID,
        BLECharacteristic::PROPERTY_WRITE
    );
    pRxCharacteristic->setCallbacks(new RXCallbacks());

    pService->start();

    BLEAdvertising* pAdvertising = pServer->getAdvertising();
    pAdvertising->addServiceUUID(config::SERVICE_UUID);
    pAdvertising->start();

    g_lastNotifyMs = millis();
    Serial.println("BLE Ready...");
}

void bleLoop() {
    if (!config::AUTO_TEST_NOTIFY_ENABLED || !g_deviceConnected) {
        return;
    }

    unsigned long now = millis();
    if (now - g_lastNotifyMs < config::NOTIFY_INTERVAL_MS) {
        return;
    }

    g_lastNotifyMs = now;
    bleSend(config::DEFAULT_NOTIFY_MESSAGE);
}

bool bleIsConnected() {
    return g_deviceConnected;
}

void bleSend(const String& msg) {
    if (!g_deviceConnected || g_txCharacteristic == nullptr) {
        return;
    }

    g_txCharacteristic->setValue(msg.c_str());
    g_txCharacteristic->notify();

    Serial.println("Send: " + msg);
}