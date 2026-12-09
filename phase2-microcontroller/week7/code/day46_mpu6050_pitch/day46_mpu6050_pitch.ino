// 46日目：加速度の Y と Z から、atan2() で傾きの角度（ピッチ）を出して、シリアルに表示する
// 元：Wokwi の例題「X/Y/Z acceleration plotter」。setup() はそのまま、loop() を書き換えた。

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void setup(void) {
  Serial.begin(115200);

  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  Serial.println("");
  delay(100);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Y と Z の比から、傾きの角度を出す。atan2 の答えはラジアンなので、度にする
  // 比を使うので、加速度が g でも m/s² でも、同じ角度になる
  float pitch = atan2(a.acceleration.y, a.acceleration.z) * 180.0 / PI;

  Serial.print("pitch(deg)=");
  Serial.println(pitch, 1);   // 小数1桁

  delay(100);                 // 0.1 秒ごと
}
