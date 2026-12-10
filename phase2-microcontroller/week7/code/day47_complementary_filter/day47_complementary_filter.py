# 47日目：傾き10度で止まっている板のデータを作り、角度の出し方を3つ比べる
import random
import matplotlib.pyplot as plt

random.seed(1)          # 毎回同じ揺れになるようにする

TRUE_ANGLE = 10.0       # 本当の傾き（度）
GYRO_BIAS = 0.5         # ジャイロの偏り（度/秒）。本当は0なのに、少し回っていると言う
ACC_NOISE = 3.0         # 加速度の角度の揺れの大きさ（度）
DT = 0.01               # 何秒ごとに測るか
SECONDS = 60            # 全部で何秒ぶん作るか

times = []
gyro_only = []
acc_only = []
filtered = []

gyro_angle = TRUE_ANGLE     # 3つとも10度から始める
filter_angle = TRUE_ANGLE

for i in range(int(SECONDS / DT)):
    # --- センサーのにせデータを作る ---
    gyro = 0.0 + GYRO_BIAS                              # 止まっている(0) + 偏り
    acc_angle = TRUE_ANGLE + random.gauss(0, ACC_NOISE)  # 10度 + 揺れ

    # --- 角度を3つの方法で出す ---
    gyro_angle = gyro_angle + gyro * DT                                      # 1. ジャイロを足すだけ
    filter_angle = 0.98 * (filter_angle + gyro * DT) + 0.02 * acc_angle     # 3. 相補フィルタ

    times.append(i * DT)
    gyro_only.append(gyro_angle)
    acc_only.append(acc_angle)                                               # 2. 加速度だけ
    filtered.append(filter_angle)

print("60秒後の角度")
print("1. ジャイロだけ  :", round(gyro_only[-1], 2))
print("2. 加速度だけ    :", round(acc_only[-1], 2),
      " (最小", round(min(acc_only), 1), "/ 最大", round(max(acc_only), 1), ")")
print("3. 相補フィルタ  :", round(filtered[-1], 2),
      " (最小", round(min(filtered), 1), "/ 最大", round(max(filtered), 1), ")")

plt.figure(figsize=(10, 5))
plt.plot(times, acc_only, label="accelerometer only", color="lightgray")
plt.plot(times, gyro_only, label="gyro only", color="red")
plt.plot(times, filtered, label="complementary filter", color="blue")
plt.axhline(TRUE_ANGLE, label="true angle (10 deg)", color="black", linestyle="--")
plt.xlabel("time [s]")
plt.ylabel("angle [deg]")
plt.legend()
plt.show()
