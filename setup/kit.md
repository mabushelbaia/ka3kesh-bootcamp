---
title: "The Kit and the 3D-Printed Parts"
short: "Kit and Parts"
order: 1
description: "What's in the bootcamp kit, the safety rules, and the four 3D-printed parts of the robot's body with their sizes."
---

# The Kit and the 3D-Printed Parts

You build a two-wheeled robot that stands up on its own. It works like balancing a pencil on your finger: it keeps moving its wheels under itself so it never falls.

| | Part | What it does |
| --- | --- | --- |
| **Sense** | MPU6050 gyroscope and accelerometer | How far the robot leans, and how fast. |
| | Encoders on the motors | How far and how fast the wheels turn. |
| **Think** | ESP32-WROOM-32 | Reads the sensors 200 times a second and uses PID to decide how hard to drive the motors. |
| **Act** | L298N driver and two N20 motors | Drive the wheels forward or backward to catch the robot. |
| **Body** | 3D-printed frame | Shelves you can move up or down. |

## Parts in your kit

| Part | Qty | Job |
| --- | --- | --- |
| ESP32-WROOM-32 DevKit | 1 | The brain. [Pinout](./pinout) |
| MPU6050 (GY-521 board) | 1 | Gyroscope and accelerometer: measures the tilt |
| L298N motor driver | 1 | Lets the ESP32 control the motors safely |
| N20 motor with encoder | 2 | Drive the wheels and count their turns |
| 18650 batteries and a 2S holder with a switch | 2 + 1 | Motor supply candidate; verify voltage and current ratings |
| Mini breadboard | 1 | Shares 3V3 and GND between the parts |
| Jumper wires | ~30 | Connections |
| 3D-printed parts, M3 screws and nuts | 1 set | The robot's body |
| USB data cable matching the board | 1 | Laptop to ESP32 |

## Safety rules

::: danger No battery goes in until a mentor checks your wiring
- Never connect more than 3.3 V to the 3V3 pin or to any GPIO pin.
- Check battery + and − twice before you plug it in.
- Power the motors from the battery through the driver, never through the ESP32.
- Use 3.3 V compatible sensor and encoder signals; verify encoder supply requirements.
:::

Remove ENA and ENB jumpers for PWM. Verify the L298N 5V-EN regulator jumper and logic supply for the actual module. Check the driver footprint, heatsink clearance and mounting before printing or assembling the shelf. The existing dimensions below are not a verified L298N fit.

## The 3D-printed parts

Your robot uses one main frame, one motor mounting bar, one electronics shelf and one battery shelf, plus two wheels. Every hole is Ø3.2 mm, for M3 screws with nuts. All sizes are in millimetres.

### Main frame

![The main frame: two uprights joined at the top, on a base](/images/handbook/part-frame.webp){width=280}

| | |
| --- | --- |
| Size | 84 × 28 mm base, 174 mm tall |
| Base thickness | 4 |
| Opening between the uprights | 60 |
| Base mounting holes | 8 × Ø3.2 |
| Top holes | 2 × Ø3.2, 40 apart |
| Holes through each upright | 14 × Ø3.2, every 10 |

The two uprights carry the shelves. The 10 mm hole spacing lets you move a shelf up or down in steps. Triangular braces stiffen the base, and the braces at the top let it print without supports.

### Motor mounting bar

![The motor mounting bar: a channel between two raised sides](/images/handbook/part-motor-bar.webp){width=280}

| | |
| --- | --- |
| Size | 84 × 28 × 14 |
| Mounting holes | 8 × Ø3.2 |
| Top relief width | 10 |
| Distance between the hole rows | 20.8 |

It matches the frame's base, and its 8 holes line up with the base holes. The motors sit in the lengthwise channel; the 10 mm cutout lets them in.

### Electronics shelf

![The electronics shelf: a plate with two tabs](/images/handbook/part-electronics-shelf.webp){width=280}

| | |
| --- | --- |
| Size | 84 × 59.6, tabs 20 tall |
| Centre holes | 15 × Ø3.2 on a 10 × 10 grid |
| Slots | 4 × (5 × 3.5), for zip ties |
| Plate thickness | 3 |

Holds the ESP32 and its wiring. The two tabs (two holes each) bolt to the uprights at any height.

### Battery shelf

![The battery shelf: a plate with two flanges](/images/handbook/part-battery-shelf.webp){width=280}

| | |
| --- | --- |
| Size | 59.6 × 50, flanges 20 tall |
| Centre holes | 15 × Ø3.2 on a 10 × 10 grid |
| Slots | 4 × (5 × 3.5), for zip ties |
| Plate thickness | 3 |

Holds the batteries. Screws fix it to the uprights; the slots and holes give many points to tie the battery holder down.
