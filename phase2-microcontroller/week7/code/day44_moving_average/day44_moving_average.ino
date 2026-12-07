// 44日目：距離にノイズを足して、直近 N 回の移動平均を取る（回路は43日目と同じ）
const int echoPin = 4;
const int trigPin = 5;

const int N = 5;            // 何回ぶん平均するか（実験では 1・5・20）
float buf[N];               // 直近の値をしまっておく箱
int idx = 0;                // 次に書きこむ場所
int count = 0;              // これまでに入れた個数（N で止まる）

void setup() {
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(trigPin, OUTPUT);
  randomSeed(analogRead(A0)); // 起動のたびに別の乱数にする
}

void loop() {
  float clean = readDistance();               // きれいな距離
  float noise = random(-30, 31) / 10.0;       // -3.0〜+3.0 のノイズ
  float raw = clean + noise;                  // ノイズ入りの生の値
  float avg = movingAverage(raw);             // 直近 N 個の平均

  Serial.print("clean=");
  Serial.print(clean);
  Serial.print(" raw=");
  Serial.print(raw);
  Serial.print(" avg=");
  Serial.println(avg);

  delay(100);
}

// 新しい値を入れて、直近 N 個の平均を返す
float movingAverage(float x) {
  buf[idx] = x;                    // 古い値の上に書く
  idx = (idx + 1) % N;             // 次の場所（N の次は 0 に戻る）
  if (count < N) count++;          // 最初の N 回は、入った分だけで平均する

  float sum = 0;
  for (int i = 0; i < count; i++) {
    sum += buf[i];
  }
  return sum / count;
}

// 超音波が往復する時間から距離（cm）を求める
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duration = pulseIn(echoPin, HIGH);
  return duration / 29.0 / 2;
}
