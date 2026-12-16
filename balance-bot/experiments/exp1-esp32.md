---
title: "Getting Started with the ESP32"
short: "ESP32"
part: "Day 1"
description: "Meet the ESP32, the breadboard and the power rules, then flash a first sketch that talks over Serial ."
---

# Getting Started with the ESP32

The ESP32 is the robot's brain. In this session you meet the board and the breadboard, learn the power rules, and check that your laptop can upload to the board and read what it prints.

## Objectives

- Know what the ESP32 does in the robot, and which of its pins are safe to use.
- Use the breadboard's power rails to share 3V3 and GND.
- Upload a sketch and read its output in the Serial Monitor.

## Background

### The ESP32

The ESP32 is a family of low-cost, low-power microcontrollers with Wi-Fi and Bluetooth built in. It is common in robotics and IoT because it packs wireless, plenty of input and output pins, and a fast processor into one small chip. The kit's board is the **ESP32-WROOM-32 DevKit**.

In the robot it does three jobs:

- runs the program you write in the Arduino IDE,
- reads the sensors: the encoders and the gyroscope,
- controls the motors, through the motor driver.

Before you wire anything, look at the [board's pinout](/setup/pinout) and the robot's pin table there. Every session page has a **Pinout** button that opens the same drawing.

### Power rules

::: danger The three rules
- Never connect more than 3.3 V to the 3V3 pin or to any GPIO pin.
- Check + (VIN) and − (GND) twice before you plug in the batteries.
- Power the motors from the battery through the driver, never through the ESP32.
:::

### The breadboard

A breadboard joins wires without solder. The long **power rails** along the edges are connected all the way along: the robot uses one for 3V3 (+) and one for GND (−). In the middle, each numbered **row** of five holes is connected, but a row doesn't jump the gap down the centre. The kit's mini breadboard has the same rows, with metal strips under each one.

## Activity

### Step 1: Install the tools

Do [Arduino IDE and the ESP32 core](/setup/arduino) first, at home if you can: the downloads are large.

### Step 2: Upload the board check

| Part pin | Goes to |
| --- | --- |
| USB data cable | The board's USB port, to the laptop |

1. Plug the cable into the board's USB port.
2. Pick **Tools → Board → ESP32 Dev Module** and your port.
3. Upload the sketch below, then open the Serial Monitor at **115200** baud.
4. Press **RST** once to see the first lines again.

<<< @/snippets/handbook/test_0_esp32.ino{cpp} [test_0_esp32.ino]

::: tip Pass
The Serial Monitor shows *Hello from the ESP32!*, then *Alive 0, 1, 2…*. An onboard LED is not required for this test.
:::

::: warning If not
- **Board not found:** use a data cable, and install the CH340 or CP210x driver.
- **Random symbols:** set the Serial Monitor to 115200.
- **Upload stuck:** hold BOOT while Connecting appears, then release when upload starts.
:::

## Task

Change the sketch to print the count only every fifth time. Change the delay and observe the Serial Monitor.
