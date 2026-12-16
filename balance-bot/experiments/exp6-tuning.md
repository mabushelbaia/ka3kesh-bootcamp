---
title: "Tuning the PID with the Dashboard"
short: "PID Tuning"
part: "Day 2"
description: "Connect the PID Lab dashboard over USB, watch each part of the PID on live graphs, and tune the gains until the robot balances in place."
---

# Tuning the PID with the Dashboard

The robot code takes its gains over USB, so you can change them while the robot balances and watch what each one does. The dashboard is a web page that draws the tilt and the P, I and D parts live.

## Objectives

- Connect the dashboard and drive the robot from it.
- See what too little and too much of each gain looks like.
- Tune the gains until the robot balances and stays in place.

## Background

The dashboard is one web page from the Ka3kesh mentors: **[open the PID Lab dashboard](/pid_dashboard_damping.html){target="_blank"}**. Nothing to download or install. It talks to the board with **Web Serial**, so it runs in **Chrome or Edge** on a laptop. Only one program can use the port at a time: close the Arduino Serial Monitor first.

[![The PID Lab dashboard: the gain sliders on the left, the tilt angle and the motor power of each PID part on the right](/images/handbook/dashboard.webp)](/images/handbook/dashboard.webp){target="_blank"}

The screenshot shows sample data, not a real run.

| Panel | What it shows |
| --- | --- |
| Top bar | **START / STOP motors**, **Set upright = 0**, and the tilt, the error, the motor power and the drift from the start spot |
| **Gains** | P, I and D sliders, and the **setpoint trim**: nudge it if the robot drifts |
| **Stay in place** | Kv (stops it rolling), Kx (brings it back to its spot) and a drive speed |
| **Tilt angle** graph | The tilt and the target |
| **Damping check** | An estimate of the damping ζ (zeta), the overshoot it predicts, and a gauge that says if the gains are in a good zone |
| **What each part is doing** graph | The motor power from P, I and D, and their total |
| **Experiments** | One button for each of the six experiments below |

## Activity

### Step 1: Connect

1. Upload the [robot code](./exp5-pid#step-2-upload-the-robot-code) and close the Serial Monitor.
2. Open the [PID Lab dashboard](/pid_dashboard_damping.html){target="_blank"} in Chrome or Edge, click **Connect robot**, and pick the board's port.
3. Hold the robot balanced, press **Set upright = 0**, then **START motors**. Space bar = emergency stop.

#### If the hosted dashboard doesn't open

The dashboard also works offline as a file on your laptop. Use this if the link above doesn't load or you have no internet:

1. [Download `pid_dashboard_damping.html`](/pid_dashboard_damping.html){download="pid_dashboard_damping.html"}, or copy the code below into a new file with that name.
2. Double-click the file to open it in Chrome or Edge, then connect as above.

::: details Dashboard code (pid_dashboard_damping.html)

<<< @/public/pid_dashboard_damping.html{html} [pid_dashboard_damping.html]

:::

### Step 2: The six experiments

These presets are illustrative, not validated for the L298N. Support the robot, keep a physical power disconnect accessible, and verify START, STOP and Space Bar before testing. Increase gains cautiously; actual behavior may differ.

| # | Kp | Ki | Kd | What you should see |
| --- | --- | --- | --- | --- |
| 1 | 0 | 0 | 0 | Nothing: it just falls |
| 2 | 20 | 0 | 0 | Only P: it wobbles back and forth |
| 3 | 70 | 0 | 0 | Too much P: it shakes hard |
| 4 | 20 | 0 | 0.6 | P + D: calm and steady |
| 5 | 20 | 40 | 0.6 | P + I + D: may reduce persistent tilt error; too much I can destabilize |
| 6 | 20 | 0 | 2.5 | Too much D: it buzzes and jitters |

### Step 3: Tune your robot

Every robot is a little different. Use experiment 4 only as a provisional reference; tune cautiously for the actual robot.

#### Damping check

The **Damping check** card tells you if the gains are in a good zone. While the robot balances, give it a gentle push and let go. The dashboard measures how fast the wobble dies out and shows ζ (zeta):

| ζ | What it means |
| --- | --- |
| Below 0.3 | Shakes: it keeps wobbling. Raise Kd |
| 0.3 to 0.5 | Rough: a few big wobbles before it settles |
| 0.5 to 0.8 | Best zone: one small overshoot, then still |
| 0.8 to 1 | Slow, but no overshoot |
| Above 1 | Sluggish: it creeps back. Lower Kd |

It shows `--` until it has seen a push. The number is an estimate from the tilt graph: trust what the robot does over the gauge.

#### Tuning guide

| What you see | Try |
| --- | --- |
| Falls slowly, too weak | Raise Kp |
| Wobbles back and forth | Raise Kd |
| Shakes fast, buzzes | Lower Kd, then Kp |
| Balances, but leans and creeps one way | A small Ki, or nudge the setpoint trim |
| Rolls away while balancing | Raise Kv |
| Stops, but doesn't return to its spot | Raise Kx |
| Rocks slowly back and forth | Lower Kx, then Kv |
| Runs away faster with Kv on | `ENC_DIR` is wrong: flip it |

Something else wrong? See [Troubleshooting](/setup/troubleshooting).

## Task

Write your final gains into the top of `balance_robot.ino` (`Kp`, `Ki`, `Kd`, `Kv`, `Kx`) and upload it again, so the robot starts with them. Then use **Drive speed** to make it roll forward slowly and stop on command.
