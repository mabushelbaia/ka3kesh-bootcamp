// LEFT MOTOR ONLY test (AIN1 -> GPIO4, AIN2 -> GPIO5)
const int AIN1 = 4, AIN2 = 5;
const int SPEED = 150;   // 0-255
void leftMotor(int pwm) {
  if (pwm > 0)      { ledcWrite(AIN1, pwm); ledcWrite(AIN2, 0); }
  else if (pwm < 0) { ledcWrite(AIN1, 0);   ledcWrite(AIN2, -pwm); }
  else              { ledcWrite(AIN1, 0);   ledcWrite(AIN2, 0); }
}
void setup() {
  Serial.begin(115200); delay(1500);
  ledcAttach(AIN1, 20000, 8); ledcAttach(AIN2, 20000, 8);
  leftMotor(0); Serial.println("LEFT MOTOR TEST");
}
void loop() {
  Serial.println("Forward");  leftMotor(SPEED);  delay(2000);
  Serial.println("Stop");     leftMotor(0);      delay(1000);
  Serial.println("Backward"); leftMotor(-SPEED); delay(2000);
  Serial.println("Stop");     leftMotor(0);      delay(1000);
}
