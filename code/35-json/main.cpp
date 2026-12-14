#include <Arduino.h>
#include <ArduinoJson.h>

// 第 35 课：JSON 解析（拆 API 返回的数据）
// 需在 platformio.ini 的 lib_deps 加：bblanchon/ArduinoJson

void setup() {
  Serial.begin(115200);
  delay(1000);

  // 模拟 API 返回的 JSON
  String json = "{\"name\":\"甲斗王\",\"flap_hz\":12.5,\"battery\":8.3,\"armed\":true,\"temp\":36.5}";

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, json);

  if (err) {
    Serial.print("解析失败: ");
    Serial.println(err.c_str());
    return;
  }

  const char* name = doc["name"];
  float flap_hz = doc["flap_hz"];
  float battery = doc["battery"];
  bool armed = doc["armed"];
  float temp = doc["temp"];

  Serial.print("名字: ");     Serial.println(name);
  Serial.print("扑动频率: "); Serial.println(flap_hz);
  Serial.print("电池: ");     Serial.println(battery);
  Serial.print("已解锁: ");   Serial.println(armed ? "是" : "否");
  Serial.print("温度: ");     Serial.println(temp);
}

void loop() {
}
