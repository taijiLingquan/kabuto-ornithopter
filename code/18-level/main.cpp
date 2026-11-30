#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <Adafruit_NeoPixel.h>

#define MPU_ADDR 0x68
#define WS2812_PIN 21
#define LED_PIN 7

Adafruit_NeoPixel pixels(1, WS2812_PIN, NEO_RGB);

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
  pixels.begin();
  pinMode(LED_PIN, OUTPUT);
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
  float pitch = atan2(ax, sqrt(ay*ay + az*az)) * 180 / PI;
  float roll  = atan2(ay, sqrt(ax*ax + az*az)) * 180 / PI;
  float tilt  = sqrt(pitch*pitch + roll*roll);

  if (tilt < 15) {
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));     // 绿 = 水平
    digitalWrite(LED_PIN, LOW);
  } else if (tilt < 45) {
    pixels.setPixelColor(0, pixels.Color(255, 165, 0));   // 橙 = 有点斜
    digitalWrite(LED_PIN, LOW);
  } else {
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));     // 红 = 太斜
    digitalWrite(LED_PIN, HIGH);
  }
  pixels.show();

  Serial.print("pitch:"); Serial.print(pitch, 1);
  Serial.print(" roll:");  Serial.print(roll, 1);
  Serial.print(" tilt:");  Serial.println(tilt, 1);
  delay(20);
}
