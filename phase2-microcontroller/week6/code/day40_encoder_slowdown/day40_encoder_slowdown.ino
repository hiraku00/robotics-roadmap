// 40日目：目標の手前で遅くしてから止める（255 で回し、残り 60 パルスで 50 にする）
// 回路は day40_encoder_count と同じ

#define motor1A 11
#define motor2A 10
const int encA = 2;
const long TARGET = 228;
volatile long count = 0;

void countA() {
  count++;
}

long readCount() {
  noInterrupts();
  long c = count;
  interrupts();
  return c;
}

void rotatePulses(long target, int fastSpeed, int slowSpeed, long slowBefore) {
  digitalWrite(motor2A, LOW);
  analogWrite(motor1A, fastSpeed);               // 速く回す
  while (readCount() < target - slowBefore) {    // 残り slowBefore になるまで
    delay(1);
  }
  analogWrite(motor1A, slowSpeed);               // 遅くする
  while (readCount() < target) {
    delay(1);
  }
  digitalWrite(motor1A, LOW);                    // 止める
}

void setup() {
  pinMode(motor1A, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(encA, INPUT_PULLUP);
  pinMode(3, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(encA), countA, RISING);
  rotatePulses(TARGET, 255, 50, 60);
  delay(500);
  Serial.print("target=");
  Serial.print(TARGET);
  Serial.print(" final=");
  Serial.println(readCount());
}

void loop() {
}
