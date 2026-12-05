// 43日目：超音波センサーの駐車補助（SunFounder 3in1 6.4 から LCD を外したもの）
// 近いほど「ピッ」の間隔を短くする。距離はシリアルモニタに出す。
const int ledPin = 8;
const int echoPin = 4;
const int trigPin = 5;
const int buzzerPin = 9;

unsigned long intervals = 1000;   // ピッの間隔（ms）
unsigned long previousMillis = 0; // 前に鳴らした時刻
float distance = 0;               // 距離（cm）

void setup() {
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  distance = readDistance();

  // 近いほど間隔を短くする
  if (distance <= 10) {
    intervals = 300;
  } else if (distance <= 20) {
    intervals = 500;
  } else if (distance <= 50) {
    intervals = 1000;
  } else {
    intervals = 2000;
  }

  Serial.print("distance=");
  Serial.print(distance);
  Serial.print("cm interval=");
  Serial.println(intervals);

  // 前に鳴らしてから intervals ms たっていたら鳴らす
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= intervals) {
    beep();
    previousMillis = currentMillis;
  }

  delay(100);
}

// LED を光らせながら、0.1秒だけ鳴らす
void beep() {
  digitalWrite(ledPin, HIGH);
  tone(buzzerPin, 440, 100);
  delay(100);
  digitalWrite(ledPin, LOW);
}

// 超音波が往復する時間から距離（cm）を求める
float readDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);   // 10µs のパルスで「測って」と頼む
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // ECHO が HIGH の時間 = 音が往復した時間（µs）
  unsigned long duration = pulseIn(echoPin, HIGH);

  // 音は 1cm を約29µsで進む。往復なので 2 で割る
  return duration / 29.0 / 2;
}
