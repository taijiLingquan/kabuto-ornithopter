#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <ESP32Servo.h>

#define MPU_ADDR 0x68

Servo myServo;
const int SERVO_PIN = 6;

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
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); Wire.write(0x00);
  Wire.endTransmission();
  Serial.println("校准中...");
  calibrate();
  Serial.println("校准完成");
}

void loop() {
  readMPU();
  float ax = axRaw - axOff;
  float ay = ayRaw - ayOff;
  float az = azRaw - azOff;
  float roll = atan2(ay, sqrt(ax*ax + az*az)) * 180 / PI;

  // 移动平均，平滑噪声
  static float buf[5] = {0, 0, 0, 0, 0};
  static int idx = 0;
  buf[idx] = roll;
  idx = (idx + 1) % 5;
  float smooth = 0;
  for (int i = 0; i < 5; i++) smooth += buf[i];
  smooth /= 5;

  int servoAngle = map(smooth, -90, 90, 0, 180);
  servoAngle = constrain(servoAngle, 0, 180);

  // 死区：变化 < 2° 不更新
  static int lastAngle = 90;
  if (abs(servoAngle - lastAngle) >= 2) {
    myServo.write(servoAngle);
    lastAngle = servoAngle;
  }

  Serial.print("roll:"); Serial.print(smooth, 1);
  Serial.print(" 舵机:"); Serial.println(servoAngle);
  delay(20);
}
