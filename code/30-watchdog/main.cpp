#include <Arduino.h>
#include <esp_task_wdt.h>

// 第 28 课：看门狗（Watchdog）—— 程序卡死自动复位
// 3 秒内必须喂狗（esp_task_wdt_reset），否则系统复位

void setup() {
  Serial.begin(115200);
  esp_task_wdt_init(3, true);   // 3 秒超时，超时就复位
  esp_task_wdt_add(NULL);       // 把 loop 任务加入看门狗
  Serial.println("看门狗已启动：3 秒内必须喂狗");
}

void loop() {
  Serial.println("正常运行...");
  esp_task_wdt_reset();   // 喂狗（每轮都喂）
  delay(500);
}
