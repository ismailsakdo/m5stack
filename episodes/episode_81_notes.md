[⬅️ EP80](episode_80_notes.md) | [🏠 Home](../README.md) | [EP82 ➡️](episode_82_notes.md)

# EP81: Why `delay()` Breaks Real Products – Mastering `millis()` Schedulers

> Run 3 independent periodic tasks (10Hz sensor, 2Hz UI, 0.2Hz logger) seamlessly inside one clean cooperative `loop()`.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP81_Millis_Scheduler/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Write a clean reusable `EveryMs` timer helper struct.
- Eliminate all blocking `delay()` calls so `M5.BtnA` stays sub-10ms responsive.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP81_Millis_Scheduler/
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

struct EveryMs {
    uint32_t period;
    uint32_t last = 0;
    bool ready(uint32_t now) {
        if (now - last >= period) { last = now; return true; }
        return false;
    }
};

EveryMs taskImu{100}, taskUi{500}, taskLog{5000};
float latestMag = 0.0f;
uint32_t imuCount = 0, uiCount = 0, logCount = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    uint32_t now = millis();

    if (taskImu.ready(now)) {
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        latestMag = sqrtf(ax*ax + ay*ay + az*az);
        imuCount++;
    }
    if (taskUi.ready(now)) {
        uiCount++;
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(10, 14);
        M5.Display.println("COOPERATIVE MILLIS SCHEDULER");
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(10, 40);
        M5.Display.printf("|a| = %.2f g", latestMag);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, 82);
        M5.Display.printf("IMU(10Hz): %lu | UI(2Hz): %lu", (unsigned long)imuCount, (unsigned long)uiCount);
        M5.Display.setCursor(10, 102);
        M5.Display.printf("LOG(0.2Hz): %lu | Batt: %d%%", (unsigned long)logCount, M5.Power.getBatteryLevel());
    }
    if (taskLog.ready(now)) {
        logCount++;
        Serial.printf("log #%lu | mag=%.2f\n", (unsigned long)logCount, latestMag);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP81_Millis_Scheduler
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `now - last >= period` uses unsigned 32-bit subtraction — it handles the 49.7-day `millis()` rollover automatically without bugs!
- Cooperative scheduling uses zero extra task RAM stacks before stepping up to FreeRTOS (EP86).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare `last = now` vs `last += period` inside `EveryMs::ready()`. When does each behave better if one frame runs slightly late?"
- **Verify Against Real Hardware:** Observe `IMU` ticking ~5× faster than `UI` and ~50× faster than `LOG` simultaneously.
- **Interactive YouTube Challenge:** Add a 4th task `taskBlink{250}` that toggles a tiny green heartbeat pixel in the top-right corner.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP82.

---

[⬅️ EP80](episode_80_notes.md) | [🏠 Home](../README.md) | [EP82 ➡️](episode_82_notes.md)
