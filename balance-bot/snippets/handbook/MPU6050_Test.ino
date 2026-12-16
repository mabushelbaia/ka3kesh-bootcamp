// Adapted from https://ka3kesh.birzeit.me/experiments/exp4-gyro
#include <Arduino.h>
// =====================================================================
// TEST 3 - GYRO (MPU6050) WIRING + ORIENTATION
// Checks: the MPU6050 answers on I2C, it is mounted the right way,
// and the angle goes POSITIVE when the robot tilts toward FRONT.
// No battery needed for this test.
//
// Correct mounting: board FLAT, its X arrow pointing left-right
// (parallel to the wheel axle).
//
// Board: ESP32 Dev Module (WROOM-32)   |   Serial Monitor 115200
// =====================================================================

#include <Wire.h>
const int SDA_PIN = 21, SCL_PIN = 22;
const uint8_t MPU = 0x68;
int angleDir = 1;
float gyroBias = 0;

void checkBus(bool ok) {
  if (!ok) {
    Serial.println("I2C error. Check power, GND, SDA 21 and SCL 22. Then reset.");
    while (true) delay(1000);
  }
}

void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU); Wire.write(reg); Wire.write(val); checkBus(Wire.endTransmission() == 0);
}
uint8_t mpuRead1(uint8_t reg) {
  Wire.beginTransmission(MPU); Wire.write(reg); checkBus(Wire.endTransmission(false) == 0);
  checkBus(Wire.requestFrom(MPU, (size_t)1) == 1); return Wire.read();
}
void readAll(float &ax, float &ay, float &az, float &gx) {
  Wire.beginTransmission(MPU); Wire.write(0x3B); checkBus(Wire.endTransmission(false) == 0);
  checkBus(Wire.requestFrom(MPU, (size_t)14) == 14);
  int16_t d[7];
  for (int i = 0; i < 7; i++) {
    int highByte = Wire.read();
    d[i] = (highByte << 8) | Wire.read();
  }
  ax = d[0] / 16384.0; ay = d[1] / 16384.0; az = d[2] / 16384.0;   // in g
  gx = d[4] / 65.5;                                                 // deg/s
}
float angleNow() {   // average 50 readings, same formula as the main sketch
  float s = 0, ax, ay, az, gx;
  for (int i = 0; i < 50; i++) { readAll(ax, ay, az, gx); s += atan2(ay, az) * RAD_TO_DEG; delay(4); }
  return s / 50;
}
float otherAxisNow() {  // angle if the board were turned 90 degrees
  float s = 0, ax, ay, az, gx;
  for (int i = 0; i < 50; i++) { readAll(ax, ay, az, gx); s += atan2(ax, az) * RAD_TO_DEG; delay(4); }
  return s / 50;
}
void countdown(const char *msg) {
  Serial.println(msg);
  for (int i = 5; i > 0; i--) { Serial.printf("   %d...\n", i); delay(1000); }
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Wire.begin(SDA_PIN, SCL_PIN);
  Serial.println("\n========== TEST 3: GYRO ==========");

  // ---- 1) is it connected? ----
  Wire.beginTransmission(MPU);
  if (Wire.endTransmission() != 0) {
    Serial.println("FAIL: nothing at address 0x68. Scanning the I2C bus...");
    int found = 0;
    for (int a = 1; a < 127; a++) {
      Wire.beginTransmission(a);
      if (Wire.endTransmission() == 0) { Serial.printf("   found device at 0x%02X\n", a); found++; }
    }
    if (!found) Serial.println("   nothing found -> check SDA=GPIO21, SCL=GPIO22, VCC=3V3, GND.");
    else Serial.println("   if you see 0x69: the AD0 pin is HIGH -> connect AD0 to GND.");
    while (true) delay(1000);
  }
  uint8_t who = mpuRead1(0x75);
  Serial.printf("OK: MPU found. WHO_AM_I = 0x%02X %s\n", who,
                who == 0x68 ? "(expected ID)" : "(unexpected ID)");

  if (who != 0x68) {
    Serial.println("Check the sensor model before continuing.");
    while (true) delay(1000);
  }
  mpuWrite(0x6B, 0x00); mpuWrite(0x1A, 0x03); mpuWrite(0x1B, 0x08); mpuWrite(0x1C, 0x00);
  delay(100);

  // ---- 2) gravity check ----
  float ax, ay, az, gx;
  readAll(ax, ay, az, gx);
  float g = sqrt(ax * ax + ay * ay + az * az);
  Serial.printf("Gravity = %.2f g (should be about 1.00)\n", g);
  if (fabs(g - 1) > 0.2) Serial.println("   WARNING: strange value - loose wire or damaged sensor?");

  // ---- 3) orientation test ----
  countdown("\nSTEP 1: hold the robot UPRIGHT and STILL");
  for (int i = 0; i < 200; i++) {
    readAll(ax, ay, az, gx);
    gyroBias += gx / 200.0f;
    delay(3);
  }
  if (az < 0.8f) {
    Serial.println("Check mounting: Z should point up when upright. Reset to retry.");
    while (true) delay(1000);
  }
  float a0 = angleNow(), o0 = otherAxisNow();
  Serial.printf("   upright angle = %.1f deg\n", a0);

  Serial.println("\nSTEP 2: slowly tilt the FRONT down about 20 degrees, then hold it there");
  float gyroSum = 0; uint32_t t = millis(), last = micros();
  while (millis() - t < 5000) {              // integrate the gyro during the tilt
    readAll(ax, ay, az, gx);
    float dt = (micros() - last) / 1e6; last = micros();
    gyroSum += (gx - gyroBias) * dt;
    delay(5);
  }
  float a1 = angleNow(), o1 = otherAxisNow();
  float dAcc = a1 - a0, dOther = o1 - o0;
  Serial.printf("   accel says: %+.1f deg     gyro says: %+.1f deg\n", dAcc, gyroSum);

  Serial.println("\n----- RESULT -----");
  if (fabs(dAcc) < 8 && fabs(dOther) > 8) {
    Serial.println("FAIL: the sensor is turned 90 degrees.");
    Serial.println("      Rotate it so the X arrow points left-right (along the axle).");
  } else if (fabs(dAcc) < 8) {
    Serial.println("FAIL: angle hardly changed. Did you tilt it? Is the MPU fixed firmly?");
  } else if (dAcc > 0) {
    Serial.println("OK: angle goes POSITIVE when tilting forward.");
    Serial.println("    Main sketch: keep  ANGLE_DIR = 1");
  } else {
    angleDir = -1;
    Serial.println("OK (reversed): angle goes NEGATIVE when tilting forward.");
    Serial.println("    Main sketch: set   ANGLE_DIR = -1");
  }
  if (fabs(dAcc) >= 8 && (dAcc > 0) != (gyroSum > 0))
    Serial.println("WARNING: gyro and accel disagree in sign - check the MPU is mounted flat.");

  if (fabs(dAcc) < 8 || (dAcc > 0) != (gyroSum > 0)) {
    Serial.println("Check mounting and press RESET to repeat.");
    while (true) delay(1000);
  }
  Serial.println("Live view: corrected angle and bias-corrected gyro rate.");
}

void loop() {
  float ax, ay, az, gx;
  readAll(ax, ay, az, gx);
  float angle = angleDir * atan2(ay, az) * RAD_TO_DEG;
  float rate = angleDir * (gx - gyroBias);
  Serial.printf("Angle: %+.1f deg   Rate: %+.1f deg/s\n", angle, rate);
  delay(100);
}
