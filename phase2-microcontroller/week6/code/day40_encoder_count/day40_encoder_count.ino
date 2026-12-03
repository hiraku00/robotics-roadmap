// 40日目：エンコーダのパルスを、1秒ごとに数えて表示する
// 回路：L293D（~11 → 1A、~10 → 2A、VCC1・VCC2・1,2EN → 5V、GND 共通）
//       エンコーダ付きモーター：A相 → ピン2、B相 → ピン3、電力 → 5V、接地 → GND
// SPEED を 100 / 150 / 200 / 255 に変えて比べた

#define motor1A 11
#define motor2A 10
const int encA = 2;
const int encB = 3;
const int SPEED = 255;                // PWM の値（0〜255）
volatile long count = 0;              // 割り込みで変わる数

void countA() {                       // A相が LOW → HIGH になるたびに呼ばれる
  count++;
}

void setup() {
  pinMode(motor1A, OUTPUT);
  pinMode(motor2A, OUTPUT);
  pinMode(encA, INPUT_PULLUP);
  pinMode(encB, INPUT_PULLUP);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(encA), countA, RISING);
  digitalWrite(motor2A, LOW);
  analogWrite(motor1A, SPEED);        // 起動と同時に回し始める
}

void loop() {
  noInterrupts();                     // 読む間だけ割り込みを止める
  long c = count;
  interrupts();
  Serial.println(c);
  delay(1000);
}
