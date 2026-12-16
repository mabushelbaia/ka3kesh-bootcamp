---
title: "PID Control and Balancing"
short: "PID"
part: "Day 2"
description: "Check that the wheels drive under a fall, then run the balancing code: a 200 Hz PID loop on the tilt angle, with an outer loop that keeps the robot in place."
---

# PID Control and Balancing

Day 1 gave the robot muscles (the motors), a sense of motion (the encoders) and a sense of balance (the gyro). PID ties them together, and the robot stands.

## Objectives

- Explain what P, I and D each do.
- Check that the wheels drive under a fall, before balancing.
- Run the balancing code and start the robot.

## Background

### Why the robot needs PID

Try balancing a pencil on your finger: you keep moving your finger under it. The robot does the same with its wheels. It can tilt forward or backward, and if it doesn't react quickly it falls, so it has to work out how much correction is needed, 200 times a second. PID is the rule it uses.

The **error** is how far the robot is from upright. The motor power is the sum of three parts:

| Part | Reacts to | In the robot | Example |
| --- | --- | --- | --- |
| **P**, proportional | The present: the error now | `P = Kp × tilt` | Tilted 5°: push back in proportion to those 5°. The bigger the error, the stronger the push. |
| **I**, integral | The past: the error added up over time | `I = Ki × (tilt added up)` | It keeps leaning slightly forward although P pushes back: I grows until it removes that lean. |
| **D**, derivative | The future: how fast the error changes | `D = Kd × falling speed` | It's tipping forward fast: D brakes early, so the correction doesn't overshoot. |

### The robot code's two loops

| Inner loop: 200 times a second | Outer loop: 50 times a second |
| --- | --- |
| PID on the tilt angle. Keeps the robot upright. | Uses the encoders. If the robot rolls away, it shifts the target angle a little so the robot leans back, stops, and returns to where it started. |

## Activity

### Step 1: Check the direction

Before balancing, make sure the wheels drive **under** the fall. The test pushes the wheels in proportion to the tilt, gently.

[![The full wiring: motors, encoders, driver, MPU6050 and battery on the ESP32-WROOM-32](/images/handbook/wiring-gyro-l298n.webp)](/images/handbook/wiring-gyro-l298n.webp){target="_blank"}

1. Everything from Day 1 is wired, as in the diagram. Battery connected. **Support the robot securely with wheels clear of the surface; keep a physical power disconnect accessible.**
2. Set `ANGLE_DIR` to the value you found in the [gyro test](./exp4-gyro).
3. Upload, and keep it upright and still for 2 s while it calibrates.
4. Tilt the FRONT down, then the BACK down.

<<< @/snippets/handbook/test_4_direction.ino{cpp} [test_4_direction.ino]

::: tip Pass
FRONT down: the wheels drive forward. BACK down: the wheels drive backward. Upright: the wheels stop.
:::

::: warning If not
The wheels go the opposite way: flip `MOTOR_DIR` (1 to -1 or vice versa), here **and** in the robot code.
:::

### Step 2: Upload the robot code

Set the values at the top of the sketch to what your tests found, then upload it. Use the same MOTOR_DIR and ANGLE_DIR in both sketches. Verify each encoder counts forward positively; if one is reversed, correct its ISR sign before using ENC_DIR. Remove ENA/ENB jumpers. The gains are unvalidated starting values, not guaranteed stable.

| Setting | Value | What it does |
| --- | --- | --- |
| `MIN_PWM` | 150 (provisional) | The lowest motor power when moving: measure the actual dead zone from Session 2 |
| `MOTOR_DIR` | 1 (verify) | Flip it if the wheels drive away from the fall |
| `ANGLE_DIR` | 1 | Flip it if the angle goes negative when the front tilts down |
| `ENC_DIR` | 1 | Push the robot forward by hand: *Drift from start* must go up, else set −1 |
| `FALL_ANGLE` | 35° | The motors cut out past this tilt |
| `MAX_LEAN` | 6° | The most the outer loop can shift the target |
| `Kp`, `Ki`, `Kd` | 20, 0, 0.6 | Provisional gains; retune for the L298N and actual robot |
| `Kv`, `Kx` | 1.0, 0.2 | Stay-in-place gains; tune them live on the dashboard |

<<< @/snippets/handbook/balance_robot.ino{cpp} [balance_robot.ino]

The robot code listens on Serial for one-line commands; the [dashboard](./exp6-tuning) sends them for you:

| Command | Does |
| --- | --- |
| `kp 20`, `ki 5`, `kd 0.6` | Set a PID gain |
| `sp 1.5` | Set the setpoint, the upright angle |
| `en 1` / `en 0` | Motors on / off |
| `zero` | Take the current angle as upright |
| `kv 1`, `kx 0.2` | Set a stay-in-place gain |
| `mv 200` / `mv 0` | Drive at 200 counts/s / stop here |

### Step 3: Start the robot

1. Hold it still while it powers on: the gyro calibrates for 1 s.
2. Open the dashboard, hold the robot balanced, and press **Set upright = 0** while motors are stopped.
3. Press **START motors**. The **space bar** sends a software stop; keep a physical motor power disconnect accessible.
4. If it falls past 35°, the motors cut out. Stand it up by hand and press START again; it does not restart automatically.

## Task

Find the line in `loop()` where P, I and D are added up, and the line that cuts the motors when the robot has fallen. Then, on the dashboard, try the first two [experiments](./exp6-tuning#step-2-the-six-experiments): no gains at all, then P alone.
