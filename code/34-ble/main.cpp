#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

// 第 34 课：BLE 蓝牙（手机无线控制 LED）

const int LED_PIN = 2;   // LED 引脚

#define SERVICE_UUID        "12345678-1234-1234-1234-123456789abc"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-cba987654321"

class MyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String value = pCharacteristic->getValue().c_str();
    Serial.print("手机发来: ");
    Serial.println(value);
    if (value == "开灯") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED 已打开");
    } else if (value == "关灯") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED 已关闭");
    } else {
      Serial.println("未知指令");
    }
  }
};

void setup() {
  delay(1000);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);

  BLEDevice::init("甲斗王");   // 设备名（手机搜这个名字）

  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  BLECharacteristic *pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  pCharacteristic->setCallbacks(new MyCallbacks());
  pCharacteristic->setValue("你好");
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("BLE 已启动，手机搜'甲斗王'");
}

void loop() {
  delay(1000);
}
