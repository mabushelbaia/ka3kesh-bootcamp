// RIGHT MOTOR ONLY test (BIN1 -> GPIO6, BIN2 -> GPIO7)
const int BIN1 = 6, BIN2 = 7;
const int SPEED = 150;   // 0-255
void rightMotor(int pwm) {
  if (pwm > 0)      { ledcWrite(BIN1, pwm); ledcWrite(BIN2, 0); }
  else if (pwm < 0) { ledcWrite(BIN1, 0);   ledcWrite(BIN2, -pwm); }
  else              { ledcWrite(BIN1, 0);   ledcWrite(BIN2, 0); }
}
void setup() {
  Serial.begin(115200); delay(1500);
  ledcAttach(BIN1, 20000, 8); ledcAttach(BIN2, 20000, 8);
  rightMotor(0); Serial.println("RIGHT MOTOR TEST");
}
void loop() {
  Serial.println("Forward");  rightMotor(SPEED);  delay(2000);
  Serial.println("Stop");     rightMotor(0);      delay(1000);
  Serial.println("Backward"); rightMotor(-SPEED); delay(2000);
  Serial.println("Stop");     rightMotor(0);      delay(1000);
}
