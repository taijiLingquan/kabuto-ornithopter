#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>

// 第 33 课：HTTP 请求（上网拿数据）
// 连 WiFi → 发 HTTP GET → 拿状态码 + 返回内容

const char* ssid = "你的WiFi名";
const char* password = "你的密码";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("连上了");
}

void loop() {
  HTTPClient http;
  http.begin("http://example.com");   // 请求这个网址
  int code = http.GET();              // 发 GET 请求，返回状态码

  if (code > 0) {
    Serial.print("状态码: ");
    Serial.println(code);             // 200 = 成功
    String body = http.getString();   // 拿返回的内容
    Serial.println(body);
  } else {
    Serial.println("请求失败");
  }
  http.end();
  delay(10000);   // 每 10 秒请求一次
}
