[⬅️ EP38](episode_38_notes.md) | [🏠 Home](../README.md) | [EP40 ➡️](episode_40_notes.md)

# EP39: Shake Gesture Detection & Step Counter Baseline

> Build a wearable pocket pedometer and shake detector using dynamic acceleration magnitude `|a| - 1.0g` and peak cooldown.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP39_Step_Shake_Counter/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Measure orientation-independent motion using vector magnitude `sqrt(ax²+ay²+az²)`.
- Count distinct steps/shakes reliably with threshold + cooldown.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP39_Step_Shake_Counter/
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

uint32_t steps = 0;
uint32_t lastStepMs = 0;
bool wasHigh = false;
float peakDyn = 0.0f;
M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) { steps = 0; peakDyn = 0.0f; }

    float ax, ay, az;
    M5.Imu.update();
    M5.Imu.getAccel(&ax, &ay, &az);
    float mag = sqrtf(ax * ax + ay * ay + az * az);
    float dyn = fabsf(mag - 1.0f); // Remove 1g gravity baseline
    if (dyn > peakDyn) peakDyn = dyn;

    // Simple rising-edge step detector
    const float THRESH = 0.38f;
    if (dyn > THRESH && !wasHigh && (millis() - lastStepMs > 280)) {
        steps++;
        lastStepMs = millis();
        wasHigh = true;
    } else if (dyn < 0.20f) {
        wasHigh = false;
    }

    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 22, TFT_DARKGREEN);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    spr.setCursor(8, 7);
    spr.println("POCKET PEDOMETER  |  BtnA: Reset");

    spr.setTextSize(5);
    spr.setTextColor(TFT_GREEN, TFT_BLACK);
    spr.setCursor(16, 40);
    spr.printf("%lu", (unsigned long)steps);

    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(12, 108);
    spr.printf("Dyn: %.2fg | Max: %.2fg | Thresh: %.2fg", dyn, peakDyn, THRESH);
    spr.pushSprite(0, 0);
    delay(25);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP39_Step_Shake_Counter
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using magnitude `|a| - 1.0g` works regardless of which way the StickS3 sits inside your pocket!
- Hysteresis (`> 0.38g` to trigger, `< 0.20g` to re-arm) stops double-counting one bouncy footstep.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I distinguish a gentle walking step (~1.2–1.8g peak, 0.4–0.8s spacing) from a vigorous shake gesture (>2.5g) on the ESP32-S3?"
- **Verify Against Real Hardware:** Walk 20 steady steps holding the StickS3 in hand and compare the counter to your actual step count.
- **Interactive YouTube Challenge:** Display estimated distance (`steps * 0.72` meters) below the count.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP40.

---

[⬅️ EP38](episode_38_notes.md) | [🏠 Home](../README.md) | [EP40 ➡️](episode_40_notes.md)
