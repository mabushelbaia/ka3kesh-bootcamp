// =====================================================================
// TEST 2 - ENCODERS
// Checks: each encoder gives a signal, and counts UP when its wheel
// spins FORWARD.  Do TEST 1 first (motor directions must be correct).
//
// Before you start:
//   - Wheels in the air. Battery connected. Serial Monitor 115200.
//   - Encoder VCC on 3V3 (NOT 5 V).
//
// Board: ESP32S3 Dev Module
// =====================================================================

const int AIN1 = 4, AIN2 = 5;
const int BIN1 = 6, BIN2 = 7;
const int ENC_L_A = 15, ENC_L_B = 16;
const int ENC_R_A = 17, ENC_R_B = 18;
const int TEST_PWM = 150;

volatile long encL = 0, encR = 0;
// Same counting rule as the main sketch
void IRAM_ATTR isrL() { encL += digitalRead(ENC_L_B) ? 1 : -1; }
void IRAM_ATTR isrR() { encR += digitalRead(ENC_R_B) ? -1 : 1; }

void setMotor(int in1, int in2, int pwm) {
  if (pwm > 0)      { ledcWrite(in1, pwm); ledcWrite(in2, 0); }
  else if (pwm < 0) { ledcWrite(in1, 0);   ledcWrite(in2, -pwm); }
  else              { ledcWrite(in1, 0);   ledcWrite(in2, 0); }
}
void leftMotor(int pwm)  { setMotor(AIN1, AIN2, pwm); }
void rightMotor(int pwm) { setMotor(BIN1, BIN2, -pwm); }

void judge(const char *name, long count) {
  Serial.printf("   %s encoder counted: %ld\n", name, count);
  if (labs(count) < 20) {
    Serial.printf("   -> FAIL: almost no counts. Check %s encoder A wire, VCC (3V3) and GND.\n", name);
  } else if (count < 0) {
    Serial.printf("   -> FAIL: counts DOWN when going forward. Swap %s encoder A and B wires.\n", name);
  } else {
    Serial.printf("   -> OK\n");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  for (int p : {AIN1, AIN2, BIN1, BIN2}) ledcAttach(p, 20000, 8);
  leftMotor(0); rightMotor(0);

  for (int p : {ENC_L_A, ENC_L_B, ENC_R_A, ENC_R_B}) pinMode(p, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENC_L_A), isrL, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC_R_A), isrR, RISING);

  Serial.println("\n========== TEST 2: ENCODERS ==========");
  Serial.println("Part A: each wheel spins FORWARD for 1 second.\n");
  delay(2000);

  Serial.println("LEFT wheel forward...");
  encL = 0; leftMotor(TEST_PWM); delay(1000); leftMotor(0); delay(300);
  judge("LEFT", encL);

  Serial.println("\nRIGHT wheel forward...");
  encR = 0; rightMotor(TEST_PWM); delay(1000); rightMotor(0); delay(300);
  judge("RIGHT", encR);

  Serial.println("\nPart B: motors OFF. Turn the wheels by hand and watch the numbers.");
  Serial.println("Turn a wheel exactly ONE full turn forward -> that number = counts per turn.");
  Serial.println("Send 'r' to reset the counts to zero.\n");
  encL = encR = 0;
}

void loop() {
  if (Serial.available() && Serial.read() == 'r') { encL = encR = 0; }
  static uint32_t t = 0;
  if (millis() - t > 200) {
    t = millis();
    Serial.printf("LEFT: %7ld    RIGHT: %7ld\n", encL, encR);
  }
}
