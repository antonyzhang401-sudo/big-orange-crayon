# Firmware

`flight_computer.ino` runs on the ESP32-C3. It reads the MPU6050 (IMU) and BMP280 (barometer) over I2C and logs one CSV row every 100 ms (10 Hz) to a microSD card. At startup it checks that both sensors respond (and stops with a serial message if not) and averages 20 pressure readings as the ground reference.

## Libraries (Arduino Library Manager)

- Adafruit MPU6050
- Adafruit BMP280 Library
- Adafruit Unified Sensor
- Adafruit BusIO (installed automatically as a dependency)

`Wire`, `SPI` and `SD` come with the ESP32 Arduino core.

## Upload

1. Install the ESP32 board package (Espressif) in the Arduino IDE.
2. Select an ESP32-C3 board (e.g. "ESP32C3 Dev Module").
3. Open this folder and upload.
4. Open the Serial Monitor at 115200 baud to see the live data stream.

## Output

Each run creates a new file on the SD card: `/log_001.csv`, `/log_002.csv`, and so on.

Columns: `Time_s, AccelX, AccelY, AccelZ, GyroX, GyroY, GyroZ, TempC, PressurehPa, RelAltitudeM`

| Column | Unit |
|---|---|
| Time_s | seconds since boot |
| Accel X/Y/Z | m/s² (range set to ±2 g) |
| Gyro X/Y/Z | rad/s (range set to ±250 °/s) |
| TempC | °C (BMP280) |
| PressurehPa | hPa |
| RelAltitudeM | m above the launch site (relative to the ground pressure measured at startup) |
