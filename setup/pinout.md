---
title: "Board Pinout"
short: "Board Pinout"
order: 2
description: "ESP32-WROOM-32 DevKit pinout and workshop wiring."
---

# Board Pinout

The kit uses the classic ESP32-WROOM-32 DevKit. Verify the header layout against your actual board; clones differ.

The classic ESP32 on DOIT's DevKit V1 and its many clones. Two 15-pin rows with the antenna at the top. The silkscreen uses its own names; the drawing uses GPIO numbers:

| Silkscreen | GPIO |
| --- | --- |
| `VP`, `VN` | GPIO36, GPIO39 |
| `D34`, `D2`, ... | GPIO34, GPIO2, ... |
| `TX0`, `RX0` | GPIO1, GPIO3 |
| `TX2`, `RX2` | GPIO17, GPIO16 |

[![ESP32 DevKit V1 30-pin pinout, top view](/images/pinout/devkitv1-top.svg)](/images/pinout/devkitv1-top.svg){target="_blank"}

::: details Bottom view
[![ESP32 DevKit V1 30-pin pinout, bottom view](/images/pinout/devkitv1-bottom.svg)](/images/pinout/devkitv1-bottom.svg){target="_blank"}
:::

| Part | Pins | Note |
| --- | --- | --- |
| Optional onboard LED | Often GPIO2 | Presence and polarity vary by board. |
| BOOT button | GPIO0 | Not on the headers. Hold it during an upload if the IDE is stuck on *Connecting...*. |
| USB-serial bridge | GPIO1 (TX0), GPIO3 (RX0) | CP2102 or CH340, depending on the clone. `Serial` goes here. |
| EN button | EN | Not a GPIO. Low resets the chip. |
| VIN | | Board-specific 5 V rail; avoid feeding it from an external supply while USB is connected unless the board supports it. |

::: warning Pins to avoid on the DevKit V1
- **Strapping pins GPIO0, 2, 5, 12, 15** are read at reset. GPIO12 is the worst: high at power-up and the board won't boot. Use these last.
- **GPIO34, 35, 36, 39 are inputs only**, with no internal pull-ups. Fine for encoders that have their own pull-ups; useless for the motor driver.
- **ADC2 pins** (GPIO0, 2, 4, 12–15, 25–27) can't read analog values while Wi-Fi is on. Use the ADC1 pins (GPIO32–36, 39) for the battery voltage.
:::

Source: there is no official drawing of this board and the clones differ slightly. Pin order from [mischianti.org's DevKit V1 pinout](https://mischianti.org/doit-esp32-dev-kit-v1-high-resolution-pinout-and-specs/), size from a measured board; the layout is approximate. Pin functions from Espressif's [ESP32 datasheet](https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf).


## Robot wiring

| Part | Pins | ESP32 |
| --- | --- | --- |
| L298N | ENA / IN1 / IN2 | GPIO25 / 26 / 27 |
| L298N | ENB / IN3 / IN4 | GPIO14 / 18 / 19 |
| Left encoder | A / B | GPIO32 / 33 |
| Right encoder | A / B | GPIO16 / 17 |
| MPU6050 | SDA / SCL | GPIO21 / 22 |
| MPU6050 | VCC / GND | 3V3 / GND |

Use common ground, 3.3 V compatible encoder signals and a separate suitable motor supply. Remove ENA/ENB jumpers.

![Full robot wiring](/images/handbook/wiring-gyro-l298n.webp)
