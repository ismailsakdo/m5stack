[⬅️ EP25](episode_25_notes.md) | [🏠 Home](../README.md) | [EP27 ➡️](episode_27_notes.md)

# EP26: Built-in Speaker Basics – Safe Tones & Volume Limits

> Generate clean audio beeps and frequency sweeps safely using `M5.Speaker` while protecting the tiny speaker coil with sensible volume caps.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9 min |
| **Project Folder** | `M5StickS3_EP26_Speaker_Basics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Initialize `M5.Speaker`, cap volume safely (`<= 128` out of `255`), and play tones.
- Understand why `M5.Mic.end()` should run before `M5.Speaker.begin()`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP26_Speaker_Basics/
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

uint8_t vol = 64; // Safe beginner default (0-255)
const float freqs[] = {440.0f, 523.25f, 659.25f, 880.0f};
int fIdx = 0;

void drawUI() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 16);
    M5.Display.printf("Freq: %.0f Hz", freqs[fIdx]);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(12, 50);
    M5.Display.printf("Volume: %u / 128", vol);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 92);
    M5.Display.println("A: Play Tone (200ms)");
    M5.Display.setCursor(12, 110);
    M5.Display.println("B: Next Freq  |  HoldA: Cycle Vol");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(vol);
    drawUI();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasSingleClicked()) {
        M5.Speaker.tone(freqs[fIdx], 200);
    } else if (M5.BtnA.wasHold()) {
        vol = (vol >= 128) ? 32 : vol + 32;
        M5.Speaker.setVolume(vol);
        drawUI();
    }
    if (M5.BtnB.wasPressed()) {
        fIdx = (fIdx + 1) % 4;
        drawUI();
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP26_Speaker_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `M5.Speaker.tone(freq, durationMs)` plays asynchronously in the background using I2S/DMA — it doesn't stall `loop()`!
- Limiting miniature speaker volume prevents distortion, excessive battery sag, and thermal stress during long loops.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I stop a tone immediately if a user cancels an alarm mid-beep in `M5Unified`? (`M5.Speaker.stop()`)"
- **Verify Against Real Hardware:** Test each pitch (`440 Hz` A4 through `880 Hz` A5) and confirm clean sound with zero crackling.
- **Interactive YouTube Challenge:** Add a silent/mute toggle icon in the top-right corner.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP27.

---

[⬅️ EP25](episode_25_notes.md) | [🏠 Home](../README.md) | [EP27 ➡️](episode_27_notes.md)
