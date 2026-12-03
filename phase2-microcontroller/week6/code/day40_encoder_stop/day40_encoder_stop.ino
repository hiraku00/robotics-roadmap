// 40日目：228 パルス（約1回転）で止める
// 回路は day40_encoder_count と同じ
// Tinkercad では、起動のあと遅れてモーターを回し始めると、パルスが数えられなかった。
// そのため setup() の中で、起動と同時に回して止める

#define motor1A 11
#define motor2A 10
const int encA = 2;
const long TARGET = 228;              // 約1回転ぶんのパルス数（計算で求めた値）
volatile long count = 0;

void countA() {
  count++;
}

long readCount() {                    // count を安全に読む
  noInterrupts();
  long c = count;
  interrupts();
  return c;
}

void rotatePulses(long target, int speed) {
  digitalWrite(motor2A, LOW);
  analogWrite(motor1A, speed);        // 回し始める
  while (readCount() < target) {      // 目標になるまで待つ
    delay(1);
  }
  digitalWrite(motor1A, LOW);         // 止める
}

void setup() {
  pinMode(motor1A, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(encA, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(encA), countA, RISING);
  rotatePulses(TARGET, 100);          // 速さ 100（50 / 200 / 255 も試した）
  delay(500);                         // 惰性で回る分を待つ
  Serial.print("target=");
  Serial.print(TARGET);
  Serial.print(" final=");
  Serial.println(readCount());
}

void loop() {
}
