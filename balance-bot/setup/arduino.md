---
title: "Arduino IDE and the ESP32 Core"
short: "Arduino IDE"
order: 0
description: "Install the Arduino IDE and Espressif's ESP32 core, pick your board and its port, and flash a first sketch that blinks the on-board LED."
---

# Arduino IDE and the ESP32 Core

Every session is programmed in the Arduino IDE. Do this at home before Day 1: the downloads are large, and the first compile takes a few minutes.

## 1. Install the Arduino IDE

Download **Arduino IDE 2** for your system from [arduino.cc/en/software](https://www.arduino.cc/en/software) and install it with the default options. On Windows, accept the driver prompts during the install.

## 2. Add the ESP32 core

The IDE knows nothing about the ESP32 until you install Espressif's core.

1. Open **File → Preferences** (on macOS, **Arduino IDE → Settings**).
2. In **Additional boards manager URLs**, paste:

   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```

3. Click **OK**, then open the **Boards Manager** (the second icon in the left sidebar).
4. Search for **esp32** and install **esp32 by Espressif Systems**, the latest 3.x version. It is several hundred megabytes; let it finish.

::: tip Not "Arduino ESP32 Boards"
The Boards Manager also lists *Arduino ESP32 Boards* by Arduino. That one is only for Arduino's own boards, such as the Nano ESP32. Install the one **by Espressif Systems**.
:::

## 3. Connect the board

Use a USB data cable matching your ESP32-WROOM-32 DevKit connector (usually micro-USB, sometimes USB-C). If no port appears, try another cable and install the driver for the actual USB bridge: [CP210x](https://www.silabs.com/developer-tools/usb-to-uart-bridge-vcp-drivers) or [CH340](https://www.wch-ic.com/downloads/CH341SER_EXE.html).

## 4. Pick the board and port

1. Tools → Board → esp32 → **ESP32 Dev Module**.
2. Tools → Port → select the port that appeared.
3. Leave other settings at their defaults.

## 5. Flash a first sketch

<<< @/snippets/handbook/test_0_esp32.ino{cpp}

Upload and open Serial Monitor at 115200 baud. Look for Hello from the ESP32 and increasing Alive counts. Press EN/RESET to restart. If upload stalls at Connecting, hold BOOT until upload begins. An onboard LED is optional and varies by board.
