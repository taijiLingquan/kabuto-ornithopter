#include <Arduino.h>

// 第 26 课：FreeRTOS 多任务（双核并行）
// 两个任务各自独立循环，vTaskDelay 只睡自己

TaskHandle_t taskA_handle = NULL;
TaskHandle_t taskB_handle = NULL;

void taskA(void *param) {
  while (1) {
    Serial.println("[A] 任务A");
    vTaskDelay(500 / portTICK_PERIOD_MS);   // 睡 500ms，让出 CPU
  }
}

void taskB(void *param) {
  while (1) {
    Serial.println("[B] 任务B");
    vTaskDelay(1000 / portTICK_PERIOD_MS);  // 睡 1000ms
  }
}

void setup() {
  Serial.begin(115200);
  // 建两个任务，分别钉到 core 0 和 core 1
  xTaskCreatePinnedToCore(taskA, "A", 4096, NULL, 1, &taskA_handle, 0);
  xTaskCreatePinnedToCore(taskB, "B", 4096, NULL, 1, &taskB_handle, 1);
}

void loop() {
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}
