---
title: "Motors and the Motor Driver"
short: "Motors and Driver"
part: "Day 1"
description: "Wire two DC motors through the L298N using the ESP32 DevKit, and test their direction and speed."
---

# Motors and the Motor Driver

The ESP32's pins can't power a motor. A motor driver switches the motor supply current using the ESP32's 3.3 V control signals.

## Objectives

- Wire the L298N between the ESP32, motor supply and both motors.
- Control direction using an H-bridge and speed using PWM.
- Test each motor independently and then both together.

## Background

### The DC geared motor

Gears trade speed for torque, which helps the robot correct its tilt.

### The L298N driver

The L298N contains two H-bridges. Each motor has two direction inputs and one enable input for PWM.

| Enable | IN1 | IN2 | Motor state |
| --- | --- | --- | --- |
| HIGH | HIGH | LOW | Direction 1 |
| HIGH | LOW | HIGH | Direction 2 |
| HIGH | LOW | LOW | Brake |
| HIGH | HIGH | HIGH | Brake |
| LOW | X | X | Disabled (coast) |

The same logic applies to ENB, IN3 and IN4. The actual forward direction depends on wiring and mounting.

### Jumpers

| Jumper | Configuration |
| --- | --- |
| ENA | Remove for PWM |
| ENB | Remove for PWM |
| 5V-EN | Depends on module logic supply configuration |

### PWM speed control

The sketches use Arduino ESP32 Core 3.x and `ledcAttach(pin, 20000, 8)`: 20 kHz PWM with 8-bit resolution.

| PWM | Approximate duty cycle |
| --- | --- |
| 0 | 0% |
| 64 | 25% |
| 128 | 50% |
| 191 | 75% |
| 255 | 100% |

PWM is a command, not a measurement of motor RPM. Actual speed depends on load and supply voltage.

## Activity

Mark the front of the robot with tape. Forward means the wheels roll the robot toward the tape.

### Step 1: Wire the motors and the driver

[![Wiring of both motors, the L298N and the ESP32 DevKit](/images/handbook/wiring-motors-l298n.webp)](/images/handbook/wiring-motors-l298n.webp){target="_blank"}

| Part pin | Goes to |
| --- | --- |
| ENA | GPIO25 |
| IN1 / IN2 | GPIO26 / GPIO27 |
| ENB | GPIO14 |
| IN3 / IN4 | GPIO18 / GPIO19 |
| OUT1 / OUT2 | Left motor M1 / M2 |
| OUT3 / OUT4 | Right motor M1 / M2 |
| Motor supply / GND | Motor supply + / − |
| ESP32 GND | L298N GND |

1. Wire the circuit with the power disconnected.
2. Remove the ENA and ENB jumpers.
3. Verify the module's 5 V logic supply and regulator jumper configuration against its documentation.
4. Ask a mentor to check the wiring before connecting power.
5. Lift the robot so the wheels are in the air.

::: warning Power supply
The rectangular 9 V battery in the simulation is illustrative and generally unsuitable for powering two motors. Select a supply compatible with the motors' rated voltage and stall current, allowing for the L298N voltage drop and current limits. Power the ESP32 via USB during testing and join the grounds. Do not connect the motor supply directly to an ESP32 GPIO.
:::

### Step 2: Test a single motor

The left motor runs continuously at PWM 150. Disconnect motor power to end the test.

<<< @/snippets/handbook/l298n_single_motor.ino{cpp}

### Step 3: Control motor direction

Run the left motor forward, stop, then reverse.

<<< @/snippets/handbook/l298n_motor_direction.ino{cpp}

### Step 4: Control motor speed

Observe the response to five PWM values.

<<< @/snippets/handbook/l298n_motor_pwm.ino{cpp}

### Step 5: Test the right motor

The left motor stays disabled. Open the Serial Monitor at 115200 baud.

<<< @/snippets/handbook/l298n_right_motor.ino{cpp}

### Step 6: Control both motors

Test forward, backward and turning. The right command is inverted to account for mirrored motor mounting; verify the actual directions on your robot.

<<< @/snippets/handbook/l298n_dual_motor.ino{cpp}

::: tip Pass
Each motor responds to PWM and direction commands, and both wheels turn in the intended directions.
:::

::: warning If not
- **Wrong wheel:** check the output connections.
- **Wrong direction:** disconnect power and swap the motor wires, or correct the software sign.
- **No motion:** check the supply, common ground, logic supply and enable inputs.
- **No PWM:** check the enable jumpers and Arduino ESP32 Core version.
- **Board restarts:** check for supply voltage dips.
:::

## Task

Find the lowest PWM at which each motor starts turning. Compare the two motors and modify the movement sequence. The low PWM range where a motor does not move is its dead zone.

These sketches are open-loop tests, not balancing code. Continue with the encoder and gyro tests before attempting balancing.
