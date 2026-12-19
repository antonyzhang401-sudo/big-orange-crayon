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
| IMU | MPU6050 module | I2C, address 0x68, ±2 g / ±250 °/s |
| Barometer | BMP280 | I2C, address 0x76 |
| Storage | microSD module | SPI |
| Power | LiPo battery | 3.7 V, 300 mAh |

### Pin map

| Signal | ESP32-C3 GPIO |
|---|---|
| I2C SDA | 20 |
| I2C SCL | 21 |
| SD CS | 7 |
| SD SCK | 4 |
| SD MOSI | 6 |
| SD MISO | 5 |

## Building the firmware

The firmware is Arduino-framework C++ (`firmware/flight_computer/flight_computer.ino`).

1. Install the ESP32 board package and select an ESP32-C3 board.
2. Install the libraries: Adafruit MPU6050, Adafruit BMP280, Adafruit Unified Sensor.
3. Open `firmware/flight_computer/` and upload.
4. Each run writes a new `/log_NNN.csv` to the microSD card (acceleration, gyro, temperature, pressure, altitude above the launch site). See the firmware README for columns and units.

## Test data

Preliminary bench-test logs are in `data/`.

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
