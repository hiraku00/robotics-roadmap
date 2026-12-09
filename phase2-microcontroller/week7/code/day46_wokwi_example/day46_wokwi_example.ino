// 46日目：Wokwi の MPU6050 部品説明にある例題「X/Y/Z acceleration plotter」のコード（Wokwi の例題のまま。自分では書いていない）
// シミュレーションを始めて、MPU6050 の部品をクリックし、x/y/z の値を動かすとグラフが変わる。

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

void setup(void) {
  Serial.begin(115200);

  // センサーが見つかるか試す（I2C でつながっていないと、ここで止まる）
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) {
      delay(10);
    }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);   // 加速度の測れる範囲：±16 g
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);         // 回転の測れる範囲：±250 度/秒
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);      // 21 Hz より速い揺れをならす内蔵フィルタ
  Serial.println("");
  delay(100);
}

void loop() {
  // 新しい値を読む
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // 6つの値を、カンマで区切って1行に出す（加速度 x,y,z は m/s²、ジャイロ x,y,z は rad/s）
  Serial.print(a.acceleration.x);
  Serial.print(",");
  Serial.print(a.acceleration.y);
  Serial.print(",");
  Serial.print(a.acceleration.z);
  Serial.print(", ");
  Serial.print(g.gyro.x);
  Serial.print(",");
  Serial.print(g.gyro.y);
  Serial.print(",");
  Serial.print(g.gyro.z);
  Serial.println("");

  delay(10);
}
