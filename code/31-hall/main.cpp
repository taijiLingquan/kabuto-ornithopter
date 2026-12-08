#include <Arduino.h>

// 第 31 课：霍尔传感器测转速（测 RPM）
// 磁铁贴电机轴，转一圈 → 霍尔一个脉冲 → 中断计数 → 每秒算 RPM

const int HALL_PIN = 2;   // 霍尔 OUT → GPIO2

volatile int pulseCount = 0;    // 脉冲计数（ISR 里加）
unsigned long lastTime = 0;

void IRAM_ATTR onPulse() {
  pulseCount++;   // 只计数，立刻返回
}

void setup() {
  Serial.begin(115200);
  pinMode(HALL_PIN, INPUT_PULLUP);   // 上拉（霍尔是开漏输出，需要）
  attachInterrupt(digitalPinToInterrupt(HALL_PIN), onPulse, FALLING);
  lastTime = millis();
  Serial.println("霍尔测速开始：挥磁铁或让电机转");
}

void loop() {
  if (millis() - lastTime >= 1000) {   // 每 1 秒统计一次
    int count = pulseCount;
    pulseCount = 0;
    lastTime = millis();

    int rpm = count * 60;   // 每秒圈数 × 60 = 转/分钟
    Serial.print("圈/秒: ");
    Serial.print(count);
    Serial.print("  RPM: ");
    Serial.println(rpm);
  }
}
