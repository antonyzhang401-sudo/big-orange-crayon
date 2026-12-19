#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_MPU6050.h>

// ============ PIN DEFINITIONS ============
#define SDA_PIN 20
#define SCL_PIN 21
#define SD_CS   7
#define SD_SCK  4
#define SD_MOSI 6
#define SD_MISO 5

// ============ OBJECTS ============
Adafruit_BMP280 bmp;
Adafruit_MPU6050 mpu;
File dataFile;
String logFileName;

// ============ SETTINGS ============
const float RUN_DURATION_SECONDS = 5.0 * 3600.0; // 5 hours
const uint32_t LOG_INTERVAL_MS = 100;            // 10 samples per second
const int GROUND_SAMPLES = 20;                   // readings averaged for the ground pressure reference

float groundPressure_hPa = 1013.25;              // replaced at startup by the measured ground pressure

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== Starting Data Logger ===");

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  // --- BMP280 ---
  if (!bmp.begin(0x76)) {
    Serial.println("BMP280 not found! Check wiring.");
    while (1) delay(10);
  }

  // --- MPU6050 ---
  if (!mpu.begin(0x68)) {
    Serial.println("MPU6050 not found! Check wiring.");
    while (1) delay(10);
  }
  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);

  // --- SD Card ---
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS)) {
    Serial.println("SD Card Mount Failed!");
    while (1) delay(10);
  } else {
    Serial.println("SD Card ready.");
  }

  // --- GROUND PRESSURE REFERENCE ---
  // Average several readings so altitude is measured relative to the launch site
  groundPressure_hPa = readGroundPressure();
  Serial.print("Ground pressure (hPa): ");
  Serial.println(groundPressure_hPa, 2);

  // --- CREATE NEW FILE ---
  logFileName = findNewFileName();
  Serial.print("Creating new file: ");
  Serial.println(logFileName);

  dataFile = SD.open(logFileName, FILE_WRITE);
  if (dataFile) {
    dataFile.println("Time_s,AccelX,AccelY,AccelZ,GyroX,GyroY,GyroZ,TempC,PressurehPa,RelAltitudeM");
    Serial.println("File opened and ready.");
  } else {
    Serial.println("Failed to open file!");
    while (1) delay(10);
  }

  Serial.print("=== Ready! Logging every ");
  Serial.print(LOG_INTERVAL_MS);
  Serial.print(" ms for ");
  Serial.print(RUN_DURATION_SECONDS / 3600.0);
  Serial.println(" hours ===");
}

void loop() {
  sensors_event_t accel, gyro, temp_mpu;
  mpu.getEvent(&accel, &gyro, &temp_mpu);

  float tempC = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100.0F;
  float altitude = bmp.readAltitude(groundPressure_hPa); // metres above the ground reference

  float timestamp_seconds = millis() / 1000.0;

  // --- Print to Serial Monitor ---
  Serial.print(timestamp_seconds, 3); Serial.print(",");
  Serial.print(accel.acceleration.x, 2); Serial.print(",");
  Serial.print(accel.acceleration.y, 2); Serial.print(",");
  Serial.print(accel.acceleration.z, 2); Serial.print(",");
  Serial.print(gyro.gyro.x, 2); Serial.print(",");
  Serial.print(gyro.gyro.y, 2); Serial.print(",");
  Serial.print(gyro.gyro.z, 2); Serial.print(",");
  Serial.print(tempC, 2); Serial.print(",");
  Serial.print(pressure, 2); Serial.print(",");
  Serial.println(altitude, 2);

  // --- Write to SD Card ---
  dataFile.print(timestamp_seconds, 3); dataFile.print(",");
  dataFile.print(accel.acceleration.x, 2); dataFile.print(",");
  dataFile.print(accel.acceleration.y, 2); dataFile.print(",");
  dataFile.print(accel.acceleration.z, 2); dataFile.print(",");
  dataFile.print(gyro.gyro.x, 2); dataFile.print(",");
  dataFile.print(gyro.gyro.y, 2); dataFile.print(",");
  dataFile.print(gyro.gyro.z, 2); dataFile.print(",");
  dataFile.print(tempC, 2); dataFile.print(",");
  dataFile.print(pressure, 2); dataFile.print(",");
  dataFile.println(altitude, 2);

  dataFile.flush();

  // --- RUN DURATION CHECK ---
  if (timestamp_seconds >= RUN_DURATION_SECONDS) {
    Serial.println();
    Serial.println("=== RUN COMPLETE! Shutting down. ===");

    dataFile.close();
    esp_deep_sleep_start();
  }

  delay(LOG_INTERVAL_MS);
}

// ======================================================
// SAFE FILE NAME FUNCTION
// ======================================================
String findNewFileName() {
  char filename[20]; // Increased to 20 so it doesn't overflow the memory
  for (uint8_t i = 1; i < 1000; i++) {
    sprintf(filename, "/log_%03d.csv", i);
    if (!SD.exists(filename)) {
      return filename;
    }
  }
  return "/log_999.csv";
}

// ======================================================
// GROUND PRESSURE REFERENCE
// ======================================================
float readGroundPressure() {
  float sum = 0;
  for (int i = 0; i < GROUND_SAMPLES; i++) {
    sum += bmp.readPressure() / 100.0F;
    delay(50);
  }
  return sum / GROUND_SAMPLES;
}
