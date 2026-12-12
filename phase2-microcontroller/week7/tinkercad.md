# 第7週 Tinkercad の回路

回路ごとに、共有リンクとスクリーンショットを1組ずつ残します。共有リンクは、Tinkercad の右上の「送信先」から取得します。コードは [code/](code/) に置きます。

| 日 | 回路 | 共有リンク | スクリーンショット | コード |
| --- | --- | --- | --- | --- |
| 43 | 超音波距離センサーの駐車補助。TRIG → 5、ECHO → 4、ブザー → 9、ピン8 → 220Ω → LED | [Tinkercad で開く](https://www.tinkercad.com/things/3hGJetYY9Qr/editel?sharecode=IjXNqeXqNkKDZeMT-AtjycD42pt3vlfu_Vu06kZf6ug) | `images/day43-*.png` | [day43_parking_assist.ino](code/day43_parking_assist/day43_parking_assist.ino) |
| 44 | 43日目と同じ回路。距離にノイズを足して移動平均（N＝1・5・20） | [Tinkercad で開く](https://www.tinkercad.com/things/i7wFb75SPs2-day44/editel?sharecode=YjnrG_KUmlGzYYtOq-xsWD3xTKsimB4wMY4sdhBYTLE) | `images/day44-running.webp` | [day44_moving_average.ino](code/day44_moving_average/day44_moving_average.ino) |
| 45 | 黄（ピン10）と緑（ピン11）の LED を足し、FORWARD・SLOW・STOP を表す。ヒステリシス付き | [Tinkercad で開く](https://www.tinkercad.com/things/1gw92uF3jWQ/editel?sharecode=uphKejMUbDCQ-chc1bCQvfAlK6EQV6OgYKLFJ3g6p10) | `images/day45-*` | [day45_hysteresis.ino](code/day45_hysteresis/day45_hysteresis.ino) |
| 46 | （Wokwi）Arduino UNO ＋ MPU6050。SDA → A4、SCL → A5。Wokwi の例題を開き、`loop()` を書き換えてピッチ角を出した。自分の改造版は右のリンク | [Wokwi の例題](https://wokwi.com/projects/305937156771152449)、[自分の改造版](https://wokwi.com/projects/482927885707493377) | `images/day46-*` | [day46_wokwi_example.ino](code/day46_wokwi_example/day46_wokwi_example.ino)、[day46_mpu6050_pitch.ino](code/day46_mpu6050_pitch/day46_mpu6050_pitch.ino) |
| 48 | （Wokwi）46日目と同じ回路。相補フィルタを載せ、`dt` を `millis()` で測った。ジャイロに偏り 0.5 を足して比べた | [自分の Wokwi](https://wokwi.com/projects/483190633636605953) | `images/day48-*` | [day48_complementary_filter.ino](code/day48_complementary_filter/day48_complementary_filter.ino) |
