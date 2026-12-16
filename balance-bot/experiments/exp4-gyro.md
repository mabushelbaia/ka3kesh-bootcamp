---
title: "Measuring the Tilt with the MPU6050"
short: "Gyroscope"
part: "Day 1"
description: "Wire the MPU6050 over I2C, check that it's mounted the right way, and turn its readings into a tilt angle."
---

# Measuring the Tilt with the MPU6050

The MPU6050 is a gyroscope and an accelerometer on one small board. It tells the ESP32 how far the robot leans and how fast it's tipping, so the controller can react to changes in tilt.

## Objectives

- Wire the MPU6050 to the ESP32-WROOM-32 DevKit's I2C pins.
- Read the accelerometer and the gyroscope, and turn them into a tilt angle.
- Mount the sensor so the angle goes **positive** when the robot tilts forward.

## Background

The ESP32 talks to the MPU6050 over **I2C**: two wires, SDA (data) and SCL (clock), and the sensor answers at address **0x68**. The sketches read its registers directly with the `Wire` library, no extra library needed:

| Register | Value | Meaning |
| --- | --- | --- |
| `0x6B` | `0x00` | Wake up |
| `0x1A` | `0x03` | Low-pass filter, about 44 Hz |
| `0x1B` | `0x08` | Gyro range ±500 °/s, so 65.5 counts per °/s |
| `0x1C` | `0x00` | Accelerometer range ±2 g, so 16384 counts per g |

Two sensors, two ways to the angle:

- The **accelerometer** feels gravity. Standing still, `atan2(ay, az)` gives the tilt, but it's noisy and jumps whenever the robot accelerates.
- The **gyroscope** measures how fast the robot rotates (°/s). Adding up rate × time gives the angle, smoothly, but it slowly drifts.

The robot code blends the two in a **complementary filter**: 98 % of the gyro's smooth step, and 2 % of the accelerometer, which pulls the drift back.

```cpp
angle = 0.98 * (angle + rate * dt) + 0.02 * accAngle;
```

## Activity

### Step 1: Wire and mount the MPU6050

[![Wiring of the MPU6050, encoders, L298N and ESP32 DevKit](/images/handbook/wiring-gyro-l298n.webp)](/images/handbook/wiring-gyro-l298n.webp){target="_blank"}

| Part pin | Goes to |
| --- | --- |
| VCC | + rail (3V3) |
| GND | − rail (GND) |
| SDA | GPIO21 |
| SCL | GPIO22 |

Mount the MPU **flat**, with Z pointing up when upright, with the **X arrow** on its board pointing left–right, along the wheel axle. Disconnect the motor battery for this test; power the ESP32 through USB. Keep the sensor fixed firmly to the robot and share GND.

### Step 2: Run the gyro test

Select ESP32 Dev Module (WROOM-32), upload the sketch, and open the Serial Monitor at 115200 baud.

1. Check that the sensor responds at 0x68 and WHO_AM_I is 0x68.
2. Check that the gravity magnitude is about 1 g while stationary.
3. Hold the robot upright and still during the countdown and bias calibration (200 samples).
4. When prompted, slowly tilt the FRONT down about 20° within five seconds and hold it there.
5. Compare the accelerometer angle change with the integrated gyro angle. Record the recommended ANGLE_DIR.
6. Watch the live corrected accelerometer angle (degrees) and bias-corrected gyro rate (degrees per second).

The test displays the accelerometer angle and gyro rate separately; the complementary filter above is for the later balancing firmware, not this test. The live angle is sign-corrected, not automatically zeroed to the upright reference.

<<< @/snippets/handbook/MPU6050_Test.ino{cpp}

::: tip Pass
MPU found, gravity about **1.00 g**, and the accelerometer and gyro agree in sign. The corrected live angle increases when tilting forward.
:::

::: warning If not
- **Nothing at 0x68:** check SDA, SCL, 3V3 and GND. If the scan finds **0x69**, the AD0 pin is high: connect AD0 to GND.
- **The sensor is turned 90°:** rotate it so the X arrow runs along the axle.
- **The angle goes negative tilting forward:** that's fine, just remember it: set `ANGLE_DIR = -1` in the next sketches.
:::

Write down your `ANGLE_DIR` (1 or −1). Day 2's balancing firmware will need the same sign convention; use this value in both Day 2 sketches.

## Task

Watch the live `Rate` while the robot sits still, then tilt it and hold it at a fixed angle. Compare `Angle` and `Rate` while moving and while stationary. The test estimates gyro bias by averaging 200 stationary readings and subtracts it from the measured rate. Why would integrating an uncorrected rate cause angle drift?
