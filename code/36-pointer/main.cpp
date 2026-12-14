#include <Arduino.h>

// 第 36 课：C++ 指针（看懂 BLE 代码的底层）
// 指针 = 存地址的变量；*p = 地址里的值；p->xxx = (*p).xxx

void setup() {
  Serial.begin(115200);
  delay(1000);

  int x = 10;
  int *p = &x;   // p 存 x 的地址

  Serial.print("x = ");  Serial.println(x);    // 10
  Serial.print("*p = "); Serial.println(*p);   // 10（通过指针读 x）

  *p = 99;   // 通过指针改 x
  Serial.print("改后 x = "); Serial.println(x); // 99
}

void loop() {
}
