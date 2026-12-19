# Big Orange Crayon: Model Rocket Flight Computer

Flight computer and airframe for **Big Orange Crayon (BOC V1)**, a two-person model rocket. Built around an ESP32-C3 with an IMU, a barometric pressure sensor and microSD data logging, powered by a LiPo battery.

<p align="center">
  <img src="images/rocket-cad.png" alt="CAD render of the rocket" width="48%">
  <img src="images/flight-computer-breadboard.jpg" alt="Flight computer prototype" width="48%">
</p>

## Overview

- Flight computer: ESP32-C3 microcontroller, IMU, barometric pressure sensor, microSD logging, LiPo battery.
- Airframe: standard airframe and recovery system, a lightweight cardboard-and-bamboo avionics bay, and a custom motor mount designed in SolidWorks and 3D-printed.
- Fins: hand-crafted plywood fins, combined with CAD-designed parts (physical + digital fabrication).
- Pre-launch simulation predicted an apogee of about 600 m.
- Launch result: video showed a straight ascent and parachute deployment.

## Lessons learned

The rocket was not recovered. With no GPS tracker in the avionics bay, both the rocket and its onboard flight data were lost. **The next build (V2) adds GPS tracking.**

## Repository layout

| Folder | Contents |
|---|---|
| `firmware/flight_computer/` | ESP32-C3 firmware (C++): I2C sensor interfacing and SD logging |
| `cad/` | SolidWorks files and STL exports (motor mount, etc.) |
| `simulation/` | Pre-launch flight simulation files and results |
| `docs/` | Wiring notes, build notes, launch notes |
| `images/` | Photos and renders used in this README |
| `data/` | Logged flight / bench-test data (CSV) |

## Hardware

| Part | Model | Notes |
|---|---|---|
| Microcontroller | ESP32-C3 | |
| IMU | _fill in_ | I2C |
| Barometer | _fill in_ | I2C |
| Storage | microSD module | _SPI / pins: fill in_ |
| Power | LiPo battery | _capacity: fill in_ |

### Pin map

| Signal | ESP32-C3 GPIO |
|---|---|
| I2C SDA | _fill in_ |
| I2C SCL | _fill in_ |
| SD CS | _fill in_ |
| SD MOSI / MISO / SCK | _fill in_ |

## Building the firmware

_Fill in once the code is uploaded (Arduino IDE or PlatformIO, board selection, libraries):_

1. Install the toolchain and the required libraries.
2. Open `firmware/flight_computer/`.
3. Select the ESP32-C3 board and upload.
4. Data is written to the microSD card as CSV.

## Roadmap

- [x] V1 flight computer with IMU, barometer and SD logging
- [x] Custom 3D-printed motor mount
- [x] Pre-launch apogee simulation
- [x] First launch with successful parachute deployment
- [ ] V2: add GPS tracker for recovery
- [ ] Upload firmware, CAD and simulation files

## Author

Antony Zhang, Engineering student at the University of Waterloo
[LinkedIn](https://linkedin.com/in/antonyzhang/) · a523zhan@uwaterloo.ca
