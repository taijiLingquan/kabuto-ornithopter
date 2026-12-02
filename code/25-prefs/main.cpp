#include <Arduino.h>
#include <Preferences.h>

// 第 23 课：保存参数（Preferences）—— 掉电不丢
// 按键调 Kp，立刻存进 Flash，重启自动读回

Preferences prefs;

float Kp = 0.5;
float Kd = 0.2;

const int BTN_PIN = 2;
bool lastReading = HIGH, btnState = HIGH;
unsigned long lastDebounce = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BTN_PIN, INPUT_PULLUP);

  prefs.begin("gimbal", true);            // 只读打开
  Kp = prefs.getFloat("Kp", 0.5);         // 没存过就用默认
  Kd = prefs.getFloat("Kd", 0.2);
  prefs.end();

  Serial.print("开机读到 Kp = "); Serial.print(Kp);
  Serial.print(", Kd = "); Serial.println(Kd);
}

void loop() {
  bool reading = digitalRead(BTN_PIN);
  if (reading != lastReading) lastDebounce = millis();
  if (millis() - lastDebounce > 50) {
    if (reading != btnState) {
      btnState = reading;
      if (btnState == LOW) {
        Kp -= 0.05;
        if (Kp < 0.05) Kp = 0.05;
        prefs.begin("gimbal", false);     // 可写打开
        prefs.putFloat("Kp", Kp);
        prefs.putFloat("Kd", Kd);
        prefs.end();
        Serial.print("Kp = "); Serial.println(Kp, 2);
      }
    }
  }
  lastReading = reading;
}
