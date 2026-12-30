[⬅️ EP22](episode_22_notes.md) | [🏠 Home](../README.md) | [EP24 ➡️](episode_24_notes.md)

# EP23: Peak Hold, Clipping Alerts & Noise Threshold Trigger

> Add a decaying peak-hold marker, digital clipping alert (`|sample| >= 32000`), and adjustable noise threshold line.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP23_Peak_Hold_Clipping/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Track peak dBFS values separately with gradual decay.
- Detect digital ADC saturation (clipping) and flash a visual warning.
- Let users raise/lower an alert threshold with `BtnA`/`BtnB`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP23_Peak_Hold_Clipping/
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
int16_t buf[SAMPLES];
float peakDb = -70.0f;
float thresholdDb = -25.0f;
uint32_t lastClipMs = 0;
uint32_t alertCount = 0;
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
    if (M5.BtnA.wasPressed()) thresholdDb = min(-5.0f, thresholdDb + 5.0f);
    if (M5.BtnB.wasPressed()) thresholdDb = max(-55.0f, thresholdDb - 5.0f);

    if (!M5.Mic.record(buf, SAMPLES, 16000)) return;

    bool clipped = false;
    double mean = 0;
    for (size_t i = 0; i < SAMPLES; i++) {
        mean += buf[i];
        if (abs((int)buf[i]) >= 32000) clipped = true;
    }
    mean /= SAMPLES;

    double sq = 0;
    for (size_t i = 0; i < SAMPLES; i++) {
        double ac = buf[i] - mean;
        sq += ac * ac;
    }
    float rms = sqrt(sq / SAMPLES);
    float dbfs = constrain((rms > 1.0f) ? 20.0f * log10f(rms / 32768.0f) : -70.0f, -70.0f, 0.0f);

    if (dbfs > peakDb) peakDb = dbfs;
    else peakDb = max(-70.0f, peakDb - 0.5f);

    bool over = (dbfs >= thresholdDb);
    if (over) alertCount++;
    if (clipped) lastClipMs = millis();

    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(over ? TFT_RED : TFT_GREEN, TFT_BLACK);
    spr.setCursor(10, 8);
    spr.printf("Thresh: %.0f dBFS | Hits: %lu", thresholdDb, (unsigned long)alertCount);

    spr.setTextSize(2);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(10, 28);
    spr.printf("Now:%5.1f  Pk:%5.1f", dbfs, peakDb);

    int barW = constrain(map((int)(dbfs * 10), -700, 0, 0, 220), 0, 220);
    int pkX = 10 + constrain(map((int)(peakDb * 10), -700, 0, 0, 218), 0, 218);
    int thX = 10 + constrain(map((int)(thresholdDb * 10), -700, 0, 0, 218), 0, 218);

    spr.drawRect(10, 62, 220, 24, TFT_WHITE);
    spr.fillRect(12, 64, max(0, barW - 4), 20, over ? TFT_RED : TFT_CYAN);
    spr.drawFastVLine(pkX, 60, 28, TFT_YELLOW);
    spr.drawFastVLine(thX, 56, 36, TFT_ORANGE);

    if (millis() - lastClipMs < 800) {
        spr.fillRoundRect(150, 96, 80, 20, 4, TFT_RED);
        spr.setTextSize(1);
        spr.setTextColor(TFT_WHITE, TFT_RED);
        spr.setCursor(164, 102);
        spr.print("CLIPPING!");
    }
    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(10, 118);
    spr.println("A: +5dB Thresh  |  B: -5dB Thresh");
    spr.pushSprite(0, 0);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP23_Peak_Hold_Clipping
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Drawing vertical marker lines (`drawFastVLine`) lets users visually compare live loudness against both the threshold (orange) and peak hold (yellow).
- A clipped signal (`>= 32000`) flattens waveform peaks and corrupts RMS/FFT measurements.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Suggest a simple hysteresis (e.g., 3 dB drop before re-arming) so `alertCount` increments once per noise burst instead of every audio frame."
- **Verify Against Real Hardware:** Adjust threshold down until ambient speech hits orange line, then blow gently near mic to test clipping banner.
- **Interactive YouTube Challenge:** Hold `BtnA` for 1 second to reset `alertCount` back to zero.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP24.

---

[⬅️ EP22](episode_22_notes.md) | [🏠 Home](../README.md) | [EP24 ➡️](episode_24_notes.md)
