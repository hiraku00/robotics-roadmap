// 45日目：距離で FORWARD / SLOW / STOP を判断し、3色の LED で表す（ヒステリシス付き）
const int echoPin = 4;
const int trigPin = 5;
const int redPin = 8;      // STOP
const int yellowPin = 10;  // SLOW
const int greenPin = 11;   // FORWARD

const float STOP_IN = 30;  // この距離より近いと STOP に入る
const float SLOW_IN = 80;  // この距離より近いと SLOW に入る
const float HYS = 10;      // ヒステリシスの幅（実験では 0・2・10）

const int FORWARD = 0;
const int SLOW = 1;
const int STOP = 2;
int state = FORWARD;       // いまの判断を覚えておく
int changes = 0;           // 判断が変わった回数

const int N = 5;           // 移動平均の回数
float buf[N];
int idx = 0;
int count = 0;

void setup() {
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  randomSeed(analogRead(A0));
}

void loop() {
  float raw = readDistance() + random(-30, 31) / 10.0;  // ノイズを足す
  float avg = movingAverage(raw);

  // いまの状態によって、使う線をずらす
  float stopLine = STOP_IN;
  if (state == STOP) stopLine = STOP_IN + HYS;          // STOP 中は「出る線」
  float slowLine = SLOW_IN;
  if (state != FORWARD) slowLine = SLOW_IN + HYS;       // SLOW・STOP 中は「出る線」

  int newState = FORWARD;
  if (avg < stopLine) {
    newState = STOP;
  } else if (avg < slowLine) {
    newState = SLOW;
  }

  if (newState != state) changes++;
  state = newState;

  // 条件が正しいときだけ HIGH（点灯）になる
  digitalWrite(redPin, state == STOP);
  digitalWrite(yellowPin, state == SLOW);
  digitalWrite(greenPin, state == FORWARD);

  Serial.print("avg=");
  Serial.print(avg);
  if (state == STOP) Serial.print(" STOP");
  if (state == SLOW) Serial.print(" SLOW");
  if (state == FORWARD) Serial.print(" FORWARD");
  Serial.print(" changes=");
  Serial.println(changes);

  delay(100);
}

float movingAverage(float x) {
  buf[idx] = x;
  idx = (idx + 1) % N;
  if (count < N) count++;
  float sum = 0;
  for (int i = 0; i < count; i++) sum += buf[i];
  return sum / count;
}

float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duration = pulseIn(echoPin, HIGH);
  return duration / 29.0 / 2;
}
