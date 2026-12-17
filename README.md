# MXChip AZ3166 IMU Motion Detection, OLED & RGB Interfacing

Onboard sensor and actuator integration on the **MXChip AZ3166 IoT DevKit** (`ststm32`) built with **PlatformIO**, including the bundled **LSM6DSL** 6-axis IMU driver in [`lib/`](lib/).

> **Branch Overview:**
> - `main` — **LSM6DSL Accelerometer Motion Detector** (200 ms sampling, delta threshold detection, RGB LED & OLED alert)
> - [`variant/oled-rgb-sequencer`](../../tree/variant/oled-rgb-sequencer) — **MXChip RGB LED & OLED Color Sequencer**

---

## Problem Statement
Combine the MXChip AZ3166 onboard **LSM6DSL** accelerometer, **RGB LED**, and **OLED display** to detect physical movement. Sample the accelerometer every `200 ms`, compare each axis against its previous valid reading, and when the absolute delta exceeds the motion threshold, illuminate the RGB LED red and display a motion alert on the OLED.

---

## Hardware Outputs
![IMU Serial Telemetry](docs/images/imu-serial-telemetry.png)
![MXChip Idle](docs/images/mxchip-motion-idle.jpeg)
![MXChip Motion Detected](docs/images/mxchip-motion-detected.jpeg)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- LSM6DSL Driver Library: [`lib/`](lib/)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
