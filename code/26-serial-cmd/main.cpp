#include <Arduino.h>
#include <Preferences.h>

// 第 24 课：串口命令调参（命令解析）
// p0.4 设Kp / d0.2 设Kd / s 保存 / ? 查看 / r 重置

Preferences prefs;
float Kp = 0.5;
float Kd = 0.2;

void setup() {
  Serial.begin(115200);
  prefs.begin("gimbal", true);
  Kp = prefs.getFloat("Kp", 0.5);
  Kd = prefs.getFloat("Kd", 0.2);
  prefs.end();
  Serial.println("命令：p0.4(设Kp) d0.2(设Kd) s(保存) ?(查看) r(重置)");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');   // 读一整行
    cmd.trim();
    if (cmd.length() == 0) return;

    char c = cmd[0];                             // 第一个字符 = 命令
    switch (c) {
      case 'p':
        Kp = cmd.substring(1).toFloat();
        Serial.print("Kp = "); Serial.println(Kp);
        break;
      case 'd':
        Kd = cmd.substring(1).toFloat();
        Serial.print("Kd = "); Serial.println(Kd);
        break;
      case 's':
        prefs.begin("gimbal", false);
        prefs.putFloat("Kp", Kp);
        prefs.putFloat("Kd", Kd);
        prefs.end();
        Serial.println("已保存到 Flash");
        break;
      case '?':
        Serial.print("Kp="); Serial.print(Kp);
        Serial.print(" Kd="); Serial.println(Kd);
        break;
      case 'r':
        Kp = 0.5;
        Kd = 0.2;
        prefs.begin("gimbal", false);
        prefs.putFloat("Kp", Kp);
        prefs.putFloat("Kd", Kd);
        prefs.end();
        Serial.println("已重置为默认并保存");
        break;
      default:
        Serial.println("不认识，用 p/d/s/?/r");
    }
  }
}
