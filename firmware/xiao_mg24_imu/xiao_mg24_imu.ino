/*
 * XIAO MG24 Sense -> 6-axis IMU streamer
 *
 * Streams raw accelerometer (g) and gyroscope (deg/s) readings over USB serial
 * as CSV lines at ~100 Hz. Sensor fusion is done in the browser.
 *
 *   ax,ay,az,gx,gy,gz,t_us\n
 *
 * Lines starting with '#' are status messages and are ignored by the web app.
 *
 * Requirements:
 *   - Board package: "Silicon Labs" (add Seeed/SiLabs board URL), board: "Seeed Studio XIAO MG24 (Sense)"
 *   - Library: "Seeed Arduino LSM6DS3" (Library Manager)
 *   - Only the *Sense* variant has the IMU (LSM6DS3TR-C at I2C 0x6A).
 */

#include <LSM6DS3.h>
#include <Wire.h>

static const uint32_t SAMPLE_PERIOD_US = 10000;  // 100 Hz

LSM6DS3 imu(I2C_MODE, 0x6A);

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("# boot");

  // The IMU on the MG24 Sense is powered through a switchable rail (PD5).
  pinMode(PD5, OUTPUT);
  digitalWrite(PD5, HIGH);
  delay(300);
  Serial.println("# imu power on");

  uint32_t start = millis();
  while (!Serial && millis() - start < 3000) {}

  Serial.println("# imu begin...");
  if (imu.begin() != 0) {
    while (true) {
      Serial.println("# ERROR: IMU init failed (is this the Sense variant?)");
      delay(1000);
    }
  }
  Serial.println("# XIAO MG24 IMU streamer ready");
}

void loop() {
  static uint32_t last = 0;
  static bool first = true;
  static uint32_t samples = 0, lastBeat = 0;
  uint32_t now = micros();
  if (now - last < SAMPLE_PERIOD_US) return;
  last = now;

  if (first) Serial.println("# first read: accel...");
  float ax = imu.readFloatAccelX();
  float ay = imu.readFloatAccelY();
  float az = imu.readFloatAccelZ();
  if (first) Serial.println("# first read: gyro...");
  float gx = imu.readFloatGyroX();
  float gy = imu.readFloatGyroY();
  float gz = imu.readFloatGyroZ();

  Serial.print(ax, 4); Serial.print(',');
  Serial.print(ay, 4); Serial.print(',');
  Serial.print(az, 4); Serial.print(',');
  Serial.print(gx, 3); Serial.print(',');
  Serial.print(gy, 3); Serial.print(',');
  Serial.print(gz, 3); Serial.print(',');
  Serial.println(now);

  // Status lines start with '#' and are ignored by the web app.
  if (first) { Serial.println("# streaming"); first = false; }
  samples++;
  if (millis() - lastBeat >= 2000) {
    lastBeat = millis();
    Serial.print("# alive, samples="); Serial.println(samples);
  }
}
