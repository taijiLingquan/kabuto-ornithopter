#include <Arduino.h>
#include <ESP32Servo.h>

// 电调和舵机用同一种 50Hz PWM：1000us=0油门，2000us=100%油门
Servo esc;
const int ESC_PIN = 6;

void setup() {
  Serial.begin(115200);
  esc.attach(ESC_PIN, 1000, 2000);
  esc.writeMicroseconds(1000);   // 上电前先发 0 油门
  Serial.println("现在给电调接电池...");
  delay(4000);                   // 等电调识别 0 油门
}

void loop() {
  for (int t = 1000; t <= 2000; t += 20) {
    esc.writeMicroseconds(t);
    delay(40);
  }
  Serial.println("满油门");
  delay(2000);

  for (int t = 2000; t >= 1000; t -= 20) {
    esc.writeMicroseconds(t);
    delay(40);
  }
  Serial.println("停");
  delay(3000);
}
