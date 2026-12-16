// ESP32 DevKit + L298N; Arduino ESP32 Core 3.x
const int ENA=25, IN1=26, IN2=27, ENB=14, IN3=18, IN4=19;
void setMotor(int en,int a,int b,int pwm) {
  pwm=constrain(pwm,-255,255);
  ledcWrite(en,0);
  digitalWrite(a,pwm>0?HIGH:LOW);
  digitalWrite(b,pwm<0?HIGH:LOW);
  ledcWrite(en,abs(pwm));
}
void setup() {
  Serial.begin(115200);
  pinMode(ENA,OUTPUT); digitalWrite(ENA,LOW);
  pinMode(ENB,OUTPUT); digitalWrite(ENB,LOW);
  pinMode(IN1,OUTPUT); pinMode(IN2,OUTPUT);
  pinMode(IN3,OUTPUT); pinMode(IN4,OUTPUT);
  if (!ledcAttach(ENA,20000,8) || !ledcAttach(ENB,20000,8)) {
    Serial.println("PWM setup failed"); while(true) delay(1000);
  }
  setMotor(ENA,IN1,IN2,0); setMotor(ENB,IN3,IN4,0);
}
void drive(int left,int right) {
  setMotor(ENA,IN1,IN2,left);
  setMotor(ENB,IN3,IN4,-right);
}
void loop() {
  drive(180,180); delay(3000); drive(0,0); delay(2000);
  drive(-180,-180); delay(3000); drive(0,0); delay(2000);
  drive(-180,180); delay(2000); drive(0,0); delay(2000);
  drive(180,-180); delay(2000); drive(0,0); delay(2000);
}
