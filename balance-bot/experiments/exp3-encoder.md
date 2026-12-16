---
title: "Reading the Wheel Encoders"
short: "Encoders"
part: "Day 1"
description: "Wire both wheel encoders to the ESP32-WROOM-32 DevKit, count pulses with interrupts, and verify their direction."
---

# Reading the Wheel Encoders

Each motor encoder sends pulses as the shaft turns. Counting them tells the robot how far each wheel has moved. Counting pulses over time also lets us estimate wheel speed.

## Objectives

- Connect both encoders to the ESP32-WROOM-32 DevKit.
- Count pulses with interrupts and determine direction using the second signal.
- Verify that each encoder counts up when its wheel turns forward.

## Background

A quadrature encoder has two outputs, **A** (C1) and **B** (C2), a quarter of a cycle apart. Their relative phase tells us the direction of rotation.

The sketch triggers an interrupt on each rising edge of A and reads B to decide whether to add or subtract one count. This is x1 decoding, not x4 decoding.

The counters are `volatile` because interrupts update them. Critical sections protect the shared counters when reading or resetting them.

The code starts with `LEFT_SIGN = 1` and `RIGHT_SIGN = -1` to account for mirrored motor mounting. Verify these signs on the actual robot.

## Activity

### Step 1: Wire the encoders

[![Wiring of both encoders, L298N and ESP32 DevKit](/images/handbook/wiring-encoders-l298n.webp)](/images/handbook/wiring-encoders-l298n.webp){target="_blank"}

Keep the motor connections from [the previous session](./exp2-motor-driver).

| Part pin | Goes to |
| --- | --- |
| Left C1 (A) / C2 (B) | GPIO32 / GPIO33 |
| Right C1 (A) / C2 (B) | GPIO16 / GPIO17 |
| Encoder VCC | 3V3 if supported by the encoder |
| Encoder GND | Common GND |

::: warning Check encoder voltage
ESP32 GPIO signals must be 3.3 V compatible. Verify the encoder supply voltage, connector pinout and output type before wiring. If an encoder requires 5 V and produces 5 V logic, use appropriate level shifting. Do not assume wire colors identify the pins.
:::

Disconnect motor power while wiring. Keep ENA and ENB jumpers removed and share the ESP32, L298N and encoder grounds.

### Step 2: Run the encoder test

Upload the sketch using Arduino ESP32 Core 3.x. Open the Serial Monitor at 115200 baud.

<<< @/snippets/handbook/l298n_encoder_test.ino{cpp}

### Part A: Manual test

Keep the motor battery disconnected. Turn each wheel by hand and observe its count. Send `r` to reset both counters. Forward should increase the count and backward should decrease it.

### Part B: Powered test

Support the robot with both wheels clear of the surface. After checking the wiring, connect motor power and send `t`. The sketch waits three seconds, then runs each wheel forward for one second at PWM 150 and prints the counts. Send `x` to cancel or disable the drive. Keep a physical power disconnect accessible.

::: tip Pass
Each wheel changes its own counter. Forward increases the count and backward decreases it. The powered test prints the measured counts; check them yourself.
:::

::: warning If not
- **No counts:** check encoder power, ground and signal wiring.
- **Wrong count direction:** verify physical wheel direction and adjust the corresponding sign constant.
- **Wrong wheel:** check which encoder is connected to each input pair.
:::

## Task

Reset the counters and turn one wheel exactly one full revolution. Record the absolute count as counts per wheel revolution. Repeat for the other wheel.

Measure the wheel diameter in millimetres. Calculate the distance per count as wheel circumference divided by counts per wheel revolution. Use the measured counts from this x1 decoding method.
