[⬅️ EP90](episode_90_notes.md) | [🏠 Home](../README.md) | [EP92 ➡️](episode_92_notes.md)

# EP91: Feature Engineering on the Edge (Mean, Std Dev, RMS, ZCR)

> Summarize 256 raw audio samples into just 4 compact numerical features (`mean`, `std`, `rms`, `zcr`) — the gateway to lightweight TinyML!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP91_Edge_Feature_Extraction/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Extract time-domain statistical descriptors inside fixed stack memory.
- Compute Zero-Crossing Rate (ZCR) to separate low hums from high-frequency hisses.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP91_Edge_Feature_Extraction/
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

static constexpr size_t N = 256;
int16_t buf[N];

struct Features { float mean, stdDev, rms, zcr; };

Features extract(const int16_t* x, size_t n) {
    double sum = 0;
    for (size_t i = 0; i < n; i++) sum += x[i];
    double mean = sum / n;

    double var = 0, sq = 0;
    size_t crossings = 0;
    for (size_t i = 0; i < n; i++) {
        double ac = x[i] - mean;
        var += ac * ac;
        sq  += (double)x[i] * x[i];
        if (i > 0 && ((x[i - 1] - mean >= 0) != (ac >= 0))) crossings++;
    }
    return { (float)mean, (float)sqrt(var / n), (float)sqrt(sq / n), (float)crossings / (n - 1) };
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Speaker.end();
    M5.Mic.begin();
}

void loop() {
    M5.update();
    if (!M5.Mic.record(buf, N, 16000)) return;
    Features f = extract(buf, N);

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKCYAN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    M5.Display.setCursor(8, 7);
    M5.Display.println("EDGE FEATURE VECTOR (256 -> 4 floats)");

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 32); M5.Display.printf("Mean: %6.1f", f.mean);
    M5.Display.setCursor(10, 56); M5.Display.printf("Std : %6.1f", f.stdDev);
    M5.Display.setCursor(10, 80); M5.Display.printf("RMS : %6.1f", f.rms);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 104); M5.Display.printf("ZCR : %6.3f", f.zcr);
    delay(120);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP91_Edge_Feature_Extraction
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Sending 4 summarized floats instead of 16,000 raw audio samples per second slashes bandwidth by **~1000×** and protects user privacy!
- Notice how speech, silence, whistling, and hand claps immediately produce distinct `Std` + `ZCR` signatures.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Show how to print CSV rows of `(stdDev, rms, zcr, label)` over Serial Monitor so I can train a tiny scikit-learn classifier in Python!"
- **Verify Against Real Hardware:** Compare `ZCR` on a low hum (`< 0.10`) vs a soft 'SSS' hiss (`> 0.35`).
- **Interactive YouTube Challenge:** Also compute **Peak-to-RMS Crest Factor** (`max(|x|) / rms`) to spot impulsive bangs!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP92.

---

[⬅️ EP90](episode_90_notes.md) | [🏠 Home](../README.md) | [EP92 ➡️](episode_92_notes.md)
