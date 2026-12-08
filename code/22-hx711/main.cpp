#include <Arduino.h>
#include "HX711.h"

const int DT_PIN = 10;
const int SCK_PIN = 11;

HX711 scale;

void setup() {
  Serial.begin(115200);
  scale.begin(DT_PIN, SCK_PIN);

  // 去皮：空载时把当前读数记作 0
  scale.set_scale();
  scale.tare();
  Serial.println("去皮完成，放重物看原始值");
}

void loop() {
  // 原始值（还没标定成克）。标定方法见笔记第 22 课：
  // 因子 = (放重物时的原始值 - 空载原始值) / 重物克数
  long raw = scale.get_value(10);
  Serial.print("原始值: ");
  Serial.println(raw);
  delay(200);
}
