[⬅️ EP92](episode_92_notes.md) | [🏠 Home](../README.md) | [EP94 ➡️](episode_94_notes.md)

# EP93: Bare-Metal TinyML Architecture – Why C++ Header Arrays Beat Bloat

> Understand how to deploy trained Python/scikit-learn models on ESP32-S3 with **zero TensorFlow Lite bloat** using clean `weights.h` + `engine.h` C++ headers!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP93_BareMetal_TinyML_Intro/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Inspect memory/speed advantages of plain `float[]` header weights vs heavy runtimes.
- Organize an auditable `include/weights.h` + `include/engine.h` structure.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP93_BareMetal_TinyML_Intro/
├── platformio.ini
├── include/weights.h
├── include/engine.h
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

#### `include/weights.h`
```cpp
#pragma once
// Transparent, auditable model constants exported from Python
static constexpr float FEAT_MEAN[2] = { 1.00f, 0.15f };
static constexpr float FEAT_STD[2]  = { 0.35f, 0.12f };
static constexpr float LIN_W[2]     = { 2.40f, 1.80f };
static constexpr float LIN_B        = -1.50f;
```

#### `include/engine.h`
```cpp
#pragma once
#include <math.h>
#include "weights.h"

inline float sigmoidf_fast(float x) {
    return 1.0f / (1.0f + expf(-x));
}

inline float predictMotionProb(float dynAccel, float zcrProxy) {
    float x0 = (dynAccel - FEAT_MEAN[0]) / FEAT_STD[0];
    float x1 = (zcrProxy - FEAT_MEAN[1]) / FEAT_STD[1];
    float logit = x0 * LIN_W[0] + x1 * LIN_W[1] + LIN_B;
    return sigmoidf_fast(logit);
}
```

```cpp
#include <M5Unified.h>
#include "engine.h"

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    float ax, ay, az, gx, gy, gz;
    M5.Imu.update();
    M5.Imu.getAccel(&ax, &ay, &az);
    M5.Imu.getGyro(&gx, &gy, &gz);

    float mag = sqrtf(ax*ax + ay*ay + az*az);
    float gyroProxy = sqrtf(gx*gx + gy*gy + gz*gz) / 100.0f;

    uint32_t t0 = micros();
    float prob = predictMotionProb(mag, gyroProxy);
    uint32_t dt = micros() - t0;

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKGREEN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    M5.Display.setCursor(8, 7);
    M5.Display.printf("BARE-METAL TINYML  |  %lu us", (unsigned long)dt);

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(prob > 0.5f ? TFT_RED : TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 42);
    M5.Display.printf("%.1f%%", prob * 100.0f);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 92);
    M5.Display.println(prob > 0.5f ? "Class: ACTIVE MOTION" : "Class: STILL / REST");
    M5.Display.setCursor(10, 112);
    M5.Display.println("Zero TFLite deps | Transparent C++ math");
    delay(100);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP93_BareMetal_TinyML_Intro
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Every single weight is visible, version-controlled, peer-reviewable, and executes in **microseconds** with ~0 KB runtime overhead!
- Scaling inputs (`(x - mean) / std`) must match your Python `StandardScaler` identically.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Write a 20-line Python script using `scikit-learn` `StandardScaler` + `LogisticRegression` that prints `weights.h` automatically in this exact C++ header format."
- **Verify Against Real Hardware:** Observe inference time (`us`) printed in the header bar — typically `< 15 us` on ESP32-S3!
- **Interactive YouTube Challenge:** Collect 50 'still' and 50 'active' rows in Python, train real weights, and replace `LIN_W` / `LIN_B`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP94.

---

[⬅️ EP92](episode_92_notes.md) | [🏠 Home](../README.md) | [EP94 ➡️](episode_94_notes.md)
