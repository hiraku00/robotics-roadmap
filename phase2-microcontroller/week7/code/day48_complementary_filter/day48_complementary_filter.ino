// 48日目：相補フィルタを Arduino に載せる。dt は millis() の差で測る
// 46日目の Wokwi のコード（ピッチ角を出したもの）を書き換えた。Wokwi の MPU6050（SDA→A4、SCL→A5）で動かした。

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

const float GYRO_BIAS = 0.5;   // ジャイロにわざと足す偏り（度/秒）。偏りなしで試すときは 0.0
const float K = 0.98;          // ジャイロ（予想）を信じる割合。残り 0.02 が加速度

float gyroOnly = 0;            // ジャイロだけで足した角度（比べる用）
float filtered = 0;            // 相補フィルタの角度
unsigned long lastMs;          // 前回の時刻（dt を測る用）
unsigned long lastPrintMs = 0; // 前回出力した時刻

void setup(void) {
  Serial.begin(115200);
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) delay(10);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);
  lastMs = millis();
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // 1回分の時間（秒）。前回からの差を測る
  unsigned long now = millis();
  float dt = (now - lastMs) / 1000.0;
  lastMs = now;

  // 加速度から出した角度（46日目と同じ）
  float accAngle = atan2(a.acceleration.y, a.acceleration.z) * 180.0 / PI;

  // ジャイロの X（rad/s）を度/秒にして、偏りを足す
  float gyroRate = g.gyro.x * 180.0 / PI + GYRO_BIAS;

  gyroOnly = gyroOnly + gyroRate * dt;                              // ジャイロを足すだけ
  filtered = K * (filtered + gyroRate * dt) + (1 - K) * accAngle;   // 相補フィルタ

  // 0.1秒に1回だけ出す：時刻(秒), 加速度の角度, ジャイロだけ, 相補フィルタ, dt(ミリ秒)
  if (now - lastPrintMs >= 100) {
    lastPrintMs = now;
    Serial.print(now / 1000.0);
    Serial.print(",");
    Serial.print(accAngle);
    Serial.print(",");
    Serial.print(gyroOnly);
    Serial.print(",");
    Serial.print(filtered);
    Serial.print(",");
    Serial.println(dt * 1000);
  }

  delay(10);
}
