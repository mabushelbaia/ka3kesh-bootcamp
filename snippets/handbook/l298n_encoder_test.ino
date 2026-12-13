// ESP32-WROOM-32 DevKit + L298N | Arduino-ESP32 3.x
// Remove ENA and ENB jumpers. Share GND. Use 3.3 V compatible encoder signals.
// Manual test: motor battery disconnected. Powered test: support both wheels clear.
// Serial Monitor 115200. r = reset, t = powered test, x = disable drive.
#include <Arduino.h>

constexpr int ENA = 25, IN1 = 26, IN2 = 27;
constexpr int ENB = 14, IN3 = 18, IN4 = 19;
constexpr int LEFT_A = 32, LEFT_B = 33;
constexpr int RIGHT_A = 16, RIGHT_B = 17;
constexpr int LEFT_SIGN = 1, RIGHT_SIGN = -1;
constexpr int TEST_PWM = 150;

volatile long leftCount = 0, rightCount = 0;
portMUX_TYPE countLock = portMUX_INITIALIZER_UNLOCKED;

void ARDUINO_ISR_ATTR countLeft() {
  int step = digitalRead(LEFT_B) ? LEFT_SIGN : -LEFT_SIGN;
  portENTER_CRITICAL_ISR(&countLock);
  leftCount += step;
  portEXIT_CRITICAL_ISR(&countLock);
}

void ARDUINO_ISR_ATTR countRight() {
  int step = digitalRead(RIGHT_B) ? RIGHT_SIGN : -RIGHT_SIGN;
  portENTER_CRITICAL_ISR(&countLock);
  rightCount += step;
  portEXIT_CRITICAL_ISR(&countLock);
}

void resetCounts() {
  portENTER_CRITICAL(&countLock);
  leftCount = 0;
  rightCount = 0;
  portEXIT_CRITICAL(&countLock);
}

void printCounts() {
  portENTER_CRITICAL(&countLock);
  long left = leftCount;
  long right = rightCount;
  portEXIT_CRITICAL(&countLock);
  Serial.printf("LEFT: %ld    RIGHT: %ld\n", left, right);
}

void stopDrive() {
  ledcWrite(ENA, 0);
  ledcWrite(ENB, 0);
}

bool waitOrStop(unsigned long duration) {
  unsigned long start = millis();
  while (millis() - start < duration) {
    if (Serial.available() && Serial.read() == 'x') {
      stopDrive();
      Serial.println("Drive disabled.");
      return false;
    }
    delay(1);
  }
  return true;
}

bool testWheel(bool left) {
  Serial.println(left ? "LEFT forward" : "RIGHT forward");
  resetCounts();
  ledcWrite(left ? ENA : ENB, TEST_PWM);
  if (!waitOrStop(1000)) return false;
  stopDrive();
  if (!waitOrStop(700)) return false;
  printCounts();
  return true;
}

void setup() {
  Serial.begin(115200);
  const int outputs[] = {ENA, ENB, IN1, IN2, IN3, IN4};
  for (int pin : outputs) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  if (!ledcAttach(ENA, 20000, 8) || !ledcAttach(ENB, 20000, 8)) {
    Serial.println("PWM setup failed. Check board and pins.");
    while (true) delay(100);
  }
  stopDrive();
  // Same forward convention as the motor tests. Verify on the actual wheels.
  digitalWrite(IN1, HIGH);
  digitalWrite(IN4, HIGH);
  const int inputs[] = {LEFT_A, LEFT_B, RIGHT_A, RIGHT_B};
  for (int pin : inputs) pinMode(pin, INPUT_PULLUP);
  attachInterrupt(LEFT_A, countLeft, RISING);
  attachInterrupt(RIGHT_A, countRight, RISING);
  Serial.println("Manual mode. r: reset | t: powered test with wheels lifted | x: stop");
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();
    if (command == 'r') resetCounts();
    if (command == 'x') stopDrive();
    if (command == 't') {
      Serial.println("Wheels clear! Starting in 3 seconds. Send x to cancel.");
      if (waitOrStop(3000) && testWheel(true)) testWheel(false);
      stopDrive();
      Serial.println("Manual mode. Send r to reset.");
    }
  }
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 200) {
    lastPrint = millis();
    printCounts();
  }
}
