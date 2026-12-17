# MXChip AZ3166 RGB LED & OLED Color Sequencer

> Part of the **MXChip AZ3166 IMU Motion Detection, OLED & RGB Interfacing** repository (see `main` for LSM6DSL motion detection).

## Problem Statement
Implement a continuous RGB LED sequence (`Red -> Green -> Blue -> White`, 1 s each, followed by 3 s `Waiting` OFF state) on the MXChip AZ3166 while displaying the active state on the onboard OLED and Serial Monitor.

## Outputs
![Serial Log](docs/images/rgb-serial-log.png)
![Red](docs/images/rgb-red.jpeg)
![Green](docs/images/rgb-green.jpeg)
![Blue](docs/images/rgb-blue.jpeg)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
