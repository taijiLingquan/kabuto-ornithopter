#include <Arduino.h>
#include "driver/pcnt.h"

// 第 37 课：PCNT 硬件计数器（测转速的正解）
// 硬件自动数脉冲，不用中断，和 ESP32Servo 不冲突

const int PULSE_PIN = 2;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(PULSE_PIN, INPUT_PULLUP);   // 霍尔开漏输出，需要上拉

  pcnt_config_t cfg = {};
  cfg.pulse_gpio_num = PULSE_PIN;
  cfg.ctrl_gpio_num = PCNT_PIN_NOT_USED;
  cfg.lctrl_mode = PCNT_MODE_KEEP;
  cfg.hctrl_mode = PCNT_MODE_KEEP;
  cfg.pos_mode = PCNT_COUNT_INC;   // 上升沿 +1
  cfg.neg_mode = PCNT_COUNT_DIS;   // 下降沿忽略
  cfg.counter_h_lim = 32767;
  cfg.counter_l_lim = -32768;
  cfg.unit = PCNT_UNIT_0;
  cfg.channel = PCNT_CHANNEL_0;
  pcnt_unit_config(&cfg);
  pcnt_counter_pause(PCNT_UNIT_0);
  pcnt_counter_clear(PCNT_UNIT_0);
  pcnt_counter_resume(PCNT_UNIT_0);

  Serial.println("PCNT 已启动，数 GPIO2 的脉冲");
}

void loop() {
  static unsigned long lastTime = 0;
  if (millis() - lastTime >= 1000) {
    int16_t count = 0;
    pcnt_get_counter_value(PCNT_UNIT_0, &count);
    pcnt_counter_clear(PCNT_UNIT_0);
    lastTime = millis();
    Serial.print("脉冲/秒: ");
    Serial.println(count);
  }
}
