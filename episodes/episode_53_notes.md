[⬅️ EP52](episode_52_notes.md) | [🏠 Home](../README.md) | [EP54 ➡️](episode_54_notes.md)

# EP53: Indoor Air Quality & Gas Index Safety Basics (BME680 / Raw VOC)

> Understand MOX gas sensor warm-up, baseline drift, humidity interference, and why raw ohms ≠ certified ppm/ppb without calibration.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP53_IAQ_Gas_Basics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Track a warm-up countdown timer before trusting MOX resistance readings.
- Classify indoor baseline ratio cleanly (Normal / Elevated / Ventilate).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP53_IAQ_Gas_Basics/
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

// Educational IAQ baseline ratio model (swap rawOhm with real BME680/gas ADC)
const uint32_t WARMUP_SEC = 15; // Real MOX sensors need 5-30 min warm-up!
uint32_t startMs = 0;
float baselineOhm = 100000.0f;
float mockOhm = 98000.0f;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    startMs = millis();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) mockOhm = (mockOhm > 60000) ? 45000.0f : 98000.0f; // Simulate VOC event

    uint32_t elapsed = (millis() - startMs) / 1000;
    float ratio = mockOhm / baselineOhm; // Higher resistance = cleaner air on MOX

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKCYAN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    M5.Display.setCursor(8, 7);
    M5.Display.println("IAQ GAS SAFETY MODEL (Demo/Raw)");

    if (elapsed < WARMUP_SEC) {
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(12, 46);
        M5.Display.printf("Warming: %lus", (unsigned long)(WARMUP_SEC - elapsed));
        M5.Display.setTextSize(1);
        M5.Display.setCursor(12, 82);
        M5.Display.println("Ignore early MOX readings!");
    } else {
        const char* status = (ratio >= 0.85f) ? "GOOD" : (ratio >= 0.60f ? "ELEVATED" : "VENTILATE!");
        uint16_t col = (ratio >= 0.85f) ? TFT_GREEN : (ratio >= 0.60f ? TFT_YELLOW : TFT_RED);
        M5.Display.setTextSize(3);
        M5.Display.setTextColor(col, TFT_BLACK);
        M5.Display.setCursor(12, 38);
        M5.Display.println(status);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(12, 82);
        M5.Display.printf("R=%.0f ohm  |  Ratio=%.2f vs Base", mockOhm, ratio);
        M5.Display.setCursor(12, 108);
        M5.Display.println("BtnA: Simulate VOC spike");
    }
    delay(250);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP53_IAQ_Gas_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- MOX gas resistance drops when VOC vapors hit the heated metal-oxide surface — **never** claim raw resistance equals calibrated `ppm` without gas-chamber calibration!
- Real environmental monitoring pairs raw gas resistance with temperature & humidity compensation.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain why two identical MOX gas sensors placed side-by-side read completely different raw Ohm values, and how baseline-ratio normalization handles it ethically."
- **Verify Against Real Hardware:** Watch the warm-up gate block unreliable alerts, then toggle `BtnA` to test `GOOD` → `VENTILATE!` warning states.
- **Interactive YouTube Challenge:** Explain on camera the difference between proprietary closed-source gas libraries and transparent ratio models.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP54.

---

[⬅️ EP52](episode_52_notes.md) | [🏠 Home](../README.md) | [EP54 ➡️](episode_54_notes.md)
