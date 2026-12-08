#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <ESP32Servo.h>

// 第 29 课：深入 PID（I 项）
// 关键：增量式的 "+=" 本身就是积分(I)，能消除稳态误差，不需要单独 Ki

#define MPU_ADDR 0x68

Servo myServo;
const int SERVO_PIN = 6;

float Kp = 0.38, Kd = 0.25;   // 增量式：P(比例) + D(微分)，积分由 += 完成
float lastError = 0;

int16_t axRaw, ayRaw, azRaw;
float axOff = 0, ayOff = 0, azOff = 0;

void readMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6);
  uint8_t d[6];
  for (int i = 0; i < 6; i++) d[i] = Wire.read();
  axRaw = (d[0] << 8) | d[1];
  ayRaw = (d[2] << 8) | d[3];
  azRaw = (d[4] << 8) | d[5];
}

void calibrate() {
  long axS = 0, ayS = 0, azS = 0;
  for (int i = 0; i < 200; i++) {
    readMPU();
    axS += axRaw; ayS += ayRaw; azS += azRaw;
    delay(5);
  }
  axOff = axS / 200.0;
  ayOff = ayS / 200.0;
  azOff = azS / 200.0 - 16384;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(4, 5);
  myServo.attach(SERVO_PIN);
  myServo.write(90);
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0x00);
  Wire.endTransmission();
  Serial.println("校准中，请放平...");
  calibrate();
  Serial.println("校准完成");
}

void loop() {
  readMPU();
  float ax = axRaw - axOff;
  float ay = ayRaw - ayOff;
  float az = azRaw - azOff;
  float roll = atan2(ay, sqrt(ax*ax + az*az)) * 180 / PI;
  float error = 0 - roll;

  static float servoAngle = 90;               // 记住上次角度
  float derivative = error - lastError;
  servoAngle += Kp * error + Kd * derivative; // 增量式：+= 就是积分(I)
  servoAngle = constrain(servoAngle, 0, 180);
  myServo.write(servoAngle);
  lastError = error;

  Serial.print("roll:"); Serial.print(roll, 1);
  Serial.print(" 舵机:"); Serial.println(servoAngle, 1);
  delay(20);
}
