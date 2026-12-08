#include <Arduino.h>
#include <WiFi.h>

// 第 32 课：WiFi（扫描 + 连接）
// 连上后每 5 秒扫描一次附近的 WiFi 网络

const char* ssid = "你的WiFi名";
const char* password = "你的密码";

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);   // STA 模式（连别人的 WiFi）
  WiFi.disconnect();
  delay(100);

  Serial.println("连接 WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("连上了！IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int n = WiFi.scanNetworks();   // 扫描附近网络

  if (n == 0) {
    Serial.println("没扫到网络");
  } else {
    Serial.print("扫到 ");
    Serial.print(n);
    Serial.println(" 个网络：");
    for (int i = 0; i < n; i++) {
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));    // 网络名
      Serial.print(" (信号 ");
      Serial.print(WiFi.RSSI(i));    // 信号强度，越接近 0 越强
      Serial.println(" dBm)");
    }
  }
  Serial.println("--------");
  delay(5000);
}
