#include <Arduino.h>

// 第 25 课：定时器中断（精确定时）
// 硬件定时器每 1ms 触发一次，ISR 里计数（不漏），loop 里每秒打印 ≈1000

volatile int count = 0;
hw_timer_t *timer = NULL;

void IRAM_ATTR onTimer() {
  count++;   // 每 1ms 必加一次，绝不漏
}

void setup() {
  Serial.begin(115200);

  timer = timerBegin(0, 80, true);              // 定时器0，分频80 → 1µs 精度
  timerAttachInterrupt(timer, &onTimer, true);  // 绑定中断
  timerAlarmWrite(timer, 1000, true);           // 每 1000µs = 1ms 触发
  timerAlarmEnable(timer);
}

void loop() {
  if (count >= 1000) {      // 攒够 1 秒（1000 次）
    int c = count;
    count = 0;
    Serial.println(c);      // 应该 ≈1000
  }
}
