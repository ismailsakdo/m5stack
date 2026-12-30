[⬅️ EP36](episode_36_notes.md) | [🏠 Home](../README.md) | [EP38 ➡️](episode_38_notes.md)

# EP37: Computing Tilt Angle (Pitch & Roll) with Complementary Filtering

> Convert raw X/Y/Z acceleration into real tilt angles (degrees) and smooth out hand jitter using an exponential low-pass filter.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP37_Tilt_Pitch_Roll/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Use `atan2()` trigonometry safely to compute pitch and roll in degrees.
- Eliminate noisy high-frequency jitter with a simple complementary/low-pass filter.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP37_Tilt_Pitch_Roll/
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
#include <math.h>

float filtPitch = 0.0f, filtRoll = 0.0f;
M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
}

void loop() {
    M5.update();
    float ax, ay, az;
    M5.Imu.update();
    M5.Imu.getAccel(&ax, &ay, &az);

    float pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;
    float roll  = atan2f(ay, az) * 180.0f / PI;

    filtPitch = 0.85f * filtPitch + 0.15f * pitch;
    filtRoll  = 0.85f * filtRoll  + 0.15f * roll;

    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(10, 10);
    spr.println("TILT MONITOR (Filtered Angles)");

    spr.setTextSize(3);
    spr.setTextColor(TFT_GREEN, TFT_BLACK);
    spr.setCursor(10, 36);
    spr.printf("P:%+6.1f", filtPitch);
    spr.setTextColor(TFT_YELLOW, TFT_BLACK);
    spr.setCursor(10, 76);
    spr.printf("R:%+6.1f", filtRoll);

    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(10, 114);
    spr.println("Units: degrees  |  Alpha = 0.15");
    spr.pushSprite(0, 0);
    delay(25);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP37_Tilt_Pitch_Roll
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `atan2f(y, x)` handles all four quadrants cleanly without dividing by zero when an axis crosses `0`.
- Lower smoothing weight (`0.08`) gives rock-steady angles; higher (`0.30`) feels snappier.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Show how to upgrade this accelerometer-only tilt filter into a true **complementary filter** fusing `gyro` rate (`dt`) with `accel` angle."
- **Verify Against Real Hardware:** Hold the StickS3 vertical/horizontal against a known 90° book corner and check how close angles land to `0°` or `±90°`.
- **Interactive YouTube Challenge:** Add a zero-tare button (`BtnA`) to calibrate uneven table surfaces.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP38.

---

[⬅️ EP36](episode_36_notes.md) | [🏠 Home](../README.md) | [EP38 ➡️](episode_38_notes.md)
