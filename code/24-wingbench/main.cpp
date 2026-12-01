#include <Arduino.h>
#include "HX711.h"
#include <ESP32Servo.h>

// 注意：HX711 库用 robtillaart/HX711（bogde/HX711 和 ESP32Servo 会冲突，attach 卡死）

const int DT_PIN = 10;
const int SCK_PIN = 11;
const int SERVO_PIN = 6;

HX711 scale;
Servo myServo;

void setup() {
  Serial.begin(115200);
  Serial.println("启动 OK");

  // 先 HX711（舵机还没接，不干扰）
  scale.begin(DT_PIN, SCK_PIN);
  scale.set_scale();
  scale.tare();
  Serial.println("去皮完成。现在开风扇，看重量变化");

  // 最后才接舵机
  myServo.attach(SERVO_PIN);
  Serial.println("舵机已接，开始测试");
}

void loop() {
  for (int angle = 0; angle <= 60; angle += 15) {
    myServo.write(angle);
    delay(500);
    long w = scale.get_value(10);
    Serial.print("舵机角度:");
    Serial.print(angle);
    Serial.print(" 重量:");
    Serial.println(w);
  }
  delay(3000);
}
