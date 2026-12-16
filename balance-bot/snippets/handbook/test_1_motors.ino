// =====================================================================
// TEST 1 - MOTORS + DRV8833
// Checks: each wheel spins, and spins the RIGHT WAY.
//
// Before you start:
//   - Put a piece of tape on one side of the robot and write "FRONT".
//   - Lift the robot so the wheels are in the air.
//   - Battery connected to DRV8833 VM. USB cable in the UART port.
//   - Open Serial Monitor at 115200 baud.
//
// Board: ESP32S3 Dev Module
// =====================================================================

const int AIN1 = 4, AIN2 = 5;   // left motor
const int BIN1 = 6, BIN2 = 7;   // right motor
const int TEST_PWM = 150;       // 0-255

void setMotor(int in1, int in2, int pwm) {
  if (pwm > 0)      { ledcWrite(in1, pwm); ledcWrite(in2, 0); }
  else if (pwm < 0) { ledcWrite(in1, 0);   ledcWrite(in2, -pwm); }
  else              { ledcWrite(in1, 0);   ledcWrite(in2, 0); }
}
// Same as the main sketch: right motor faces the other way, so it gets -pwm
void leftMotor(int pwm)  { setMotor(AIN1, AIN2, pwm); }
void rightMotor(int pwm) { setMotor(BIN1, BIN2, -pwm); }

void runStep(const char *text, int l, int r) {
  Serial.println(text);
  leftMotor(l); rightMotor(r);
  delay(2000);
  leftMotor(0); rightMotor(0);
  delay(1200);
}

void waitForEnter() {
  Serial.println("\n>> Press ENTER in the Serial Monitor to run the test again.\n");
  while (Serial.available()) Serial.read();
  while (!Serial.available()) delay(10);
  while (Serial.available()) Serial.read();
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  for (int p : {AIN1, AIN2, BIN1, BIN2}) ledcAttach(p, 20000, 8);
  leftMotor(0); rightMotor(0);

  Serial.println("\n========== TEST 1: MOTORS ==========");
  Serial.println("Wheels in the air! Watch each wheel.");
  Serial.println("'FORWARD' = the wheel turns so the robot would roll toward the FRONT tape.");
  Serial.println("Starting in 3 seconds...\n");
  delay(3000);
}

void loop() {
  runStep("1) LEFT wheel  -> should spin FORWARD",  TEST_PWM, 0);
  runStep("2) LEFT wheel  -> should spin BACKWARD", -TEST_PWM, 0);
  runStep("3) RIGHT wheel -> should spin FORWARD",  0, TEST_PWM);
  runStep("4) RIGHT wheel -> should spin BACKWARD", 0, -TEST_PWM);
  runStep("5) BOTH wheels -> robot should roll FORWARD", TEST_PWM, TEST_PWM);

  Serial.println("\n----- WHAT TO FIX -----");
  Serial.println("Wrong wheel moved in step 1  -> swap the AOUT and BOUT motor connections.");
  Serial.println("A wheel spins the wrong way  -> swap that motor's two wires (M1 <-> M2).");
  Serial.println("A wheel does not move at all -> check battery on VM, common GND,");
  Serial.println("                                EEP/SLP pin to 3V3, and the AIN/BIN wires.");
  Serial.println("All 5 steps correct          -> go to TEST 2.");
  waitForEnter();
}
