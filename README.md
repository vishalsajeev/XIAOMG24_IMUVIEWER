# XIAO MG24 IMU Viewer

Real-time 3D orientation of a Seeed Studio XIAO MG24 **Sense**, rendered in the browser with three.js.

```
XIAO MG24 Sense ──USB serial (CSV, 100 Hz)──▶ Browser (Web Serial) ──▶ Madgwick fusion ──▶ three.js
```

The board streams raw accelerometer and gyroscope readings from its onboard LSM6DS3TR-C.
The web page fuses them into an orientation and renders a model of the board that follows it.

## Features
- Live 3D model of the XIAO MG24, viewed straight down the board's Y axis so it turns exactly like the board in your hand
- Roll / pitch / yaw readout (gimbal-free tilt angles) and a 5-second history plot
- Live accelerometer and gyroscope bars, sample rate, and a raw serial log
- Automatic gyro bias calibration on connect
- **Align axes** wizard that detects how the IMU is mounted and remembers it
- **Demo mode** that simulates a moving board, so you can try it without hardware

## 1. Flash the board

**Arduino IDE**
1. Settings → Additional Boards Manager URLs, add:
   `https://siliconlabs.github.io/arduino/package_arduinosilabs_index.json`
2. Boards Manager → install **Silicon Labs**, then select **Seeed Studio XIAO MG24 (Sense)**.
3. Library Manager → install **Seeed Arduino LSM6DS3**.
4. Open `firmware/xiao_mg24_imu/xiao_mg24_imu.ino` and upload.

**arduino-cli**
```bash
arduino-cli config add board_manager.additional_urls https://siliconlabs.github.io/arduino/package_arduinosilabs_index.json
arduino-cli core update-index && arduino-cli core install SiliconLabs:silabs
arduino-cli lib install "Seeed Arduino LSM6DS3"
arduino-cli compile --fqbn SiliconLabs:silabs:xiao_mg24 firmware/xiao_mg24_imu
arduino-cli upload  --fqbn SiliconLabs:silabs:xiao_mg24 -p <your-port> firmware/xiao_mg24_imu
```

The serial output (115200 baud) looks like:
```
# XIAO MG24 IMU streamer ready
0.0176,-0.2943,0.9965,5.600,-2.940,1.610,22594932   ← ax,ay,az (g), gx,gy,gz (°/s), t (µs)
# alive, samples=2519
```
Lines starting with `#` are status messages. Close any Serial Monitor before using the web app,
because only one program can use the port at a time.

## 2. Run the viewer
Web Serial needs **Chrome or Edge on desktop**, and the page must be served from `localhost` or https:

```bash
python3 -m http.server 8000 --directory web
```

Open http://localhost:8000, lay the board flat with the **USB-C end pointing at you**, and click
**Connect board**. Keep it still for about 2 seconds while the gyro calibrates.

First time only: if the model doesn't move the same way as the board, click **Align axes** and
follow the three steps. The mapping is saved in your browser.

## Controls
| Action | How |
|---|---|
| Re-zero heading (point USB-C at yourself first) | **R**, double-click the 3D view, or *Reset heading* |
| Snap back to the front view | **V** or *Front view* |
| Orbit / zoom the camera | drag / scroll |
| Smoothness vs. responsiveness | Madgwick β slider |

## Notes
- **No compass:** the LSM6DS3 is a 6-axis IMU (no magnetometer), so it can't know which way the
  board faces. "Front" is set when you connect or press **R**, and yaw drifts slowly over time.
  Roll and pitch stay locked to gravity.
- **Angle conventions** (board flat, USB-C toward you): pitch > 0 = far end up,
  roll > 0 = right edge down, yaw > 0 = turned clockwise.
- Only the **Sense** variant of the XIAO MG24 has the IMU.
