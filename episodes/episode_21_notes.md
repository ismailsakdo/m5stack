[⬅️ EP20](episode_20_notes.md) | [🏠 Home](../README.md) | [EP22 ➡️](episode_22_notes.md)

# EP21: PDM Microphone Basics – Reading Raw Audio Samples

> Initialize the built-in PDM microphone via `M5.Mic` (after disabling `M5.Speaker`), capture a 16kHz PCM buffer, and print min/max raw amplitude.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP21_Mic_Raw_Samples/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Safely stop `M5.Speaker` before starting `M5.Mic`.
- Record signed 16-bit PCM audio frames using `M5.Mic.record()`.
- Inspect raw waveform min, max, and average DC offset.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP21_Mic_Raw_Samples/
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

static constexpr size_t SAMPLES = 256;
static constexpr uint32_t SAMPLE_RATE = 16000;
int16_t audioBuf[SAMPLES];

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    // Crucial: Disable speaker before using shared audio hardware
    M5.Speaker.end();
    bool ok = M5.Mic.begin();

    M5.Display.setTextSize(2);
    M5.Display.setCursor(10, 12);
    M5.Display.setTextColor(ok ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.println(ok ? "Mic Ready" : "Mic Init FAIL");
}

void loop() {
    M5.update();
    if (M5.Mic.isEnabled() && M5.Mic.record(audioBuf, SAMPLES, SAMPLE_RATE)) {
        int16_t mn = 32767, mx = -32768;
        int64_t sum = 0;
        for (size_t i = 0; i < SAMPLES; i++) {
            if (audioBuf[i] < mn) mn = audioBuf[i];
            if (audioBuf[i] > mx) mx = audioBuf[i];
            sum += audioBuf[i];
        }
        float dc = (float)sum / SAMPLES;

        M5.Display.fillRect(0, 44, 240, 88, TFT_BLACK);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, 50);
        M5.Display.printf("Min: %d   Max: %d", mn, mx);
        M5.Display.setCursor(10, 72);
        M5.Display.printf("Peak-to-Peak: %d", mx - mn);
        M5.Display.setCursor(10, 94);
        M5.Display.printf("DC Offset: %.1f", dc);

        Serial.printf("min=%d,max=%d,pp=%d,dc=%.1f\n", mn, mx, mx - mn, dc);
    }
    delay(60);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP21_Mic_Raw_Samples
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Signed 16-bit PCM ranges from `-32768` to `+32767`, centered near `0` when silent (small DC offset is normal on MEMS/PDM mics).
- Always disable the speaker first (`M5.Speaker.end()`) so DMA/I2S resources never collide.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does `M5.Mic.record()` return `int16_t` samples centered near 0, and why do we call `M5.Speaker.end()` first on M5Stack ESP32-S3 boards?"
- **Verify Against Real Hardware:** Watch `Peak-to-Peak` in a quiet room, then snap your fingers or speak close to the mic port and confirm sharp amplitude jumps.
- **Interactive YouTube Challenge:** Print the first 16 raw samples to Serial Monitor and plot them in Excel or Python.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP22.

---

[⬅️ EP20](episode_20_notes.md) | [🏠 Home](../README.md) | [EP22 ➡️](episode_22_notes.md)
