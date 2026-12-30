[⬅️ EP21](episode_21_notes.md) | [🏠 Home](../README.md) | [EP23 ➡️](episode_23_notes.md)

# EP22: Real-Time Sound Level Meter (RMS & Relative dBFS Bar)

> Calculate true RMS amplitude (DC-removed) and display a smooth relative dBFS bar meter — while understanding why uncalibrated dBFS ≠ legal dBA!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP22_Sound_Level_dBFS/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Remove DC offset before computing Root Mean Square (RMS) energy.
- Convert normalized RMS to logarithmic dBFS (`20 * log10(rms / 32768)`).
- Distinguish relative uncalibrated dBFS from calibrated SPL (dBA) meters.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP22_Sound_Level_dBFS/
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

static constexpr size_t SAMPLES = 512;
static constexpr uint32_t SAMPLE_RATE = 16000;
int16_t buf[SAMPLES];
float smoothDb = -60.0f;
M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    M5.Speaker.end();
    M5.Mic.begin();
}

void loop() {
    M5.update();
    if (!M5.Mic.record(buf, SAMPLES, SAMPLE_RATE)) return;

    double mean = 0;
    for (size_t i = 0; i < SAMPLES; i++) mean += buf[i];
    mean /= SAMPLES;

    double sq = 0;
    for (size_t i = 0; i < SAMPLES; i++) {
        double ac = buf[i] - mean;
        sq += ac * ac;
    }
    double rms = sqrt(sq / SAMPLES);
    double dbfs = (rms > 1.0) ? 20.0 * log10(rms / 32768.0) : -90.0;
    dbfs = constrain(dbfs, -70.0, 0.0);

    // Exponential smoothing for readable meter
    smoothDb = 0.80f * smoothDb + 0.20f * (float)dbfs;

    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(10, 10);
    spr.println("SOUND LEVEL (Uncalibrated dBFS)");

    spr.setTextSize(3);
    uint16_t col = (smoothDb > -18.0f) ? TFT_RED : (smoothDb > -32.0f ? TFT_YELLOW : TFT_GREEN);
    spr.setTextColor(col, TFT_BLACK);
    spr.setCursor(10, 34);
    spr.printf("%.1f dBFS", smoothDb);

    int barW = map((int)(smoothDb * 10), -700, 0, 0, 220);
    barW = constrain(barW, 0, 220);
    spr.drawRect(10, 82, 220, 22, TFT_WHITE);
    spr.fillRect(12, 84, max(0, barW - 4), 18, col);

    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(10, 114);
    spr.println("-70 quiet            -20 loud     0 clip");
    spr.pushSprite(0, 0);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP22_Sound_Level_dBFS
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Subtracting `mean` removes DC bias so silence properly measures near `-70 dBFS` instead of artificially high noise.
- Ethical engineering note: never advertise uncalibrated microphone math as certified OSHA/DOSH dBA SPL without referencing a Class 1/2 calibrator!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain the mathematical difference between dBFS (digital full scale, negative numbers) and dBA SPL (physical sound pressure, positive numbers). Why must AI tools warn beginners before calling `dBFS + 94` 'certified'?"
- **Verify Against Real Hardware:** Test whisper vs normal speech vs hand clap at 30cm and watch the meter color transition green → yellow → red.
- **Interactive YouTube Challenge:** Display the estimated approximate peak offset (`BtnA` resets a session max-dBFS marker line).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP23.

---

[⬅️ EP21](episode_21_notes.md) | [🏠 Home](../README.md) | [EP23 ➡️](episode_23_notes.md)
