[⬅️ EP35](episode_35_notes.md) | [🏠 Home](../README.md) | [EP37 ➡️](episode_37_notes.md)

# EP36: Built-in IMU Basics – Accelerometer & Gyroscope Readings

> Read 3-axis acceleration (g) and angular velocity (°/s) from the built-in IMU using `M5.Imu` — no manual I2C register math required!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP36_IMU_Basics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Check `M5.Imu.isEnabled()` cleanly before reading values.
- Understand what `1.0g` on the Z axis means when the StickS3 rests flat.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP36_IMU_Basics/
├── platformio.ini
└── src/
    └── main.cpp
```

## 3. Configuration (`platformio.ini`)
```ini
[env:m5stack-sticks3]
platform = espressif32@6.12.0
board = esp32-s3-devkitc-1
framework = arduino
board_build.arduino.partitions = default_8MB.csv
board_build.arduino.memory_type = qio_opi
monitor_speed = 115200
build_flags =
    -DESP32S3
    -DBOARD_HAS_PSRAM
    -mfix-esp32-psram-cache-issue
    -DARDUINO_USB_CDC_ON_BOOT=1
lib_deps =
    m5stack/M5Unified
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>

M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
}

void loop() {
    M5.update();
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 20, TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(8, 6);
    spr.println("IMU 6-AXIS MONITOR (g  &  deg/s)");

    if (!M5.Imu.isEnabled()) {
        spr.setTextColor(TFT_RED, TFT_BLACK);
        spr.setCursor(12, 54);
        spr.println("IMU not detected! Check M5Unified.");
    } else {
        float ax, ay, az, gx, gy, gz;
        M5.Imu.update();
        M5.Imu.getAccel(&ax, &ay, &az);
        M5.Imu.getGyro(&gx, &gy, &gz);

        spr.setTextSize(2);
        spr.setTextColor(TFT_GREEN, TFT_BLACK);
        spr.setCursor(10, 30);
        spr.printf("AX:%+5.2f  GX:%+6.1f", ax, gx);
        spr.setCursor(10, 56);
        spr.printf("AY:%+5.2f  GY:%+6.1f", ay, gy);
        spr.setCursor(10, 82);
        spr.printf("AZ:%+5.2f  GZ:%+6.1f", az, gz);

        spr.setTextSize(1);
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        float mag = sqrtf(ax * ax + ay * ay + az * az);
        spr.setCursor(10, 114);
        spr.printf("|a| = %.2f g  (at rest should be ~1.00 g)", mag);
    }
    spr.pushSprite(0, 0);
    delay(40);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP36_IMU_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- At rest on a table, Earth's gravity yields `|a| ≈ 1.00 g`, while gyro axes stay close to `0.0 deg/s`.
- `M5.Imu` abstracts whichever IMU silicon revision ships inside your board automatically.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain the difference between accelerometer (`g`) and gyroscope (`deg/s`). Why do both sensors together solve drift problems?"
- **Verify Against Real Hardware:** Lay the StickS3 flat — verify one axis reads near `±1.0 g` and `|a|` stays near `1.00 g`. Rotate gently to confirm gyro spikes.
- **Interactive YouTube Challenge:** Print CSV rows `ms,ax,ay,az,gx,gy,gz` over Serial Monitor and inspect them in Python.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP37.

---

[⬅️ EP35](episode_35_notes.md) | [🏠 Home](../README.md) | [EP37 ➡️](episode_37_notes.md)
