// =====================================================================
// TEST 4 - EVERYTHING TOGETHER (direction check)
// Checks: when the robot tilts, the wheels drive UNDER the fall.
// This is the last check before the real balancing sketch.
//
// HOLD THE ROBOT FIRMLY in your hand. Battery connected.
// Tilt FRONT down -> wheels should spin FORWARD (to catch it).
// Tilt BACK down  -> wheels should spin BACKWARD.
// Upright         -> wheels stop.
//
// If it is the opposite: set MOTOR_DIR = -1 below (and in the main sketch).
// Use the ANGLE_DIR you found in TEST 3.
//
// Board: ESP32 Dev Module   |   Serial Monitor 115200
// =====================================================================

#include <Wire.h>
float ANGLE_DIR = 1;      // from TEST 3
int   MOTOR_DIR = 1;      // flip to -1 if wheels run the wrong way

const int ENA=25, IN1=26, IN2=27, ENB=14, IN3=18, IN4=19;
const int SDA_PIN = 21, SCL_PIN = 22, MPU = 0x68;
const float GAIN = 6;          // gentle: PWM per degree
const float DEAD = 3;          // +-3 deg counts as upright
const float MAX_ANGLE = 40;    // stop past this

float angle = 0, bias = 0, upright = 0;

void sensorFault();
void mpuWrite(uint8_t r, uint8_t v) { Wire.beginTransmission(MPU); Wire.write(r); Wire.write(v); if (Wire.endTransmission() != 0) sensorFault(); }
void readMPU(float &ay, float &az, float &gx) {
  Wire.beginTransmission(MPU); Wire.write(0x3B); if (Wire.endTransmission(false) != 0) sensorFault();
  if (Wire.requestFrom((uint8_t)MPU, (size_t)14) != 14) sensorFault();
  int16_t d[7];
  for (int i = 0; i < 7; i++) { int hi = Wire.read(); d[i] = (hi << 8) | Wire.read(); }
  ay = d[1]; az = d[2]; gx = d[4] / 65.5;
}
void setMotor(int en, int in1, int in2, int pwm) {
  pwm = constrain(pwm, -255, 255);
  if (pwm == 0 || digitalRead(in1) != (pwm > 0) || digitalRead(in2) != (pwm < 0)) {
    ledcWrite(en, 0);
    digitalWrite(in1, pwm > 0 ? HIGH : LOW);
    digitalWrite(in2, pwm < 0 ? HIGH : LOW);
  }
  ledcWrite(en, abs(pwm));
}
void initMotors() {
  for (int p : {ENA, ENB, IN1, IN2, IN3, IN4}) { pinMode(p, OUTPUT); digitalWrite(p, LOW); }
  if (!ledcAttach(ENA, 20000, 8) || !ledcAttach(ENB, 20000, 8)) {
    Serial.println("PWM setup failed"); while (true) delay(100);
  }
}
void sensorFault() {
  ledcWrite(ENA, 0); ledcWrite(ENB, 0);
  Serial.println("I2C fault: motors off; disconnect motor power and reset.");
  while (true) delay(100);
}

void drive(int pwm) { pwm *= MOTOR_DIR; setMotor(ENA, IN1, IN2, pwm); setMotor(ENB, IN3, IN4, -pwm); }

void setup() {
  Serial.begin(115200);
  initMotors();
  delay(1500);
  Wire.begin(SDA_PIN, SCL_PIN); Wire.setClock(400000);
  mpuWrite(0x6B, 0); mpuWrite(0x1A, 3); mpuWrite(0x1B, 0x08); mpuWrite(0x1C, 0);
  
  drive(0);

  Serial.println("\n========== TEST 4: DIRECTION ==========");
  Serial.println("Hold the robot UPRIGHT and STILL for 2 seconds...");
  delay(1000);
  float ay, az, gx, s = 0, a = 0;
  for (int i = 0; i < 300; i++) { readMPU(ay, az, gx); s += gx; a += atan2(ay, az); delay(3); }
  bias = s / 300;
  upright = a / 300 * RAD_TO_DEG * ANGLE_DIR;
  angle = upright;
  Serial.printf("Upright angle saved: %.1f deg. Now tilt it slowly.\n\n", upright);
}

void loop() {
  static uint32_t last = micros();
  if (micros() - last < 5000) return;
  float dt = (micros() - last) / 1e6; last = micros();

  float ay, az, gx;
  readMPU(ay, az, gx);
  float acc = atan2(ay, az) * RAD_TO_DEG * ANGLE_DIR;
  angle = 0.98 * (angle + (gx - bias) * ANGLE_DIR * dt) + 0.02 * acc;
  float tilt = angle - upright;

  int pwm = 0;
  if (fabs(tilt) > DEAD && fabs(tilt) < MAX_ANGLE) pwm = (int)(GAIN * tilt) + (tilt > 0 ? 40 : -40);
  drive(pwm);

  static int n = 0;
  if (++n >= 30) {
    n = 0;
    const char *state = fabs(tilt) <= DEAD ? "upright -> wheels STOP"
                      : fabs(tilt) >= MAX_ANGLE ? "too far -> motors OFF"
                      : tilt > 0 ? "FRONT down -> wheels should go FORWARD"
                                 : "BACK down  -> wheels should go BACKWARD";
    Serial.printf("tilt %+6.1f deg  pwm %+4d   %s\n", tilt, pwm, state);
  }
}
