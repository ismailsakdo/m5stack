[⬅️ EP24](episode_24_notes.md) | [🏠 Home](../README.md) | [EP26 ➡️](episode_26_notes.md)

# EP25: Live Audio Waveform Visualizer (Sprite Oscilloscope)

> Build a real-time miniature oscilloscope rendering live microphone sound waves across the 240×135 TFT at high frame rate.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP25_Audio_Waveform/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Map 240 audio samples horizontally across screen width (`x = 0..239`).
- Scale sample amplitude smoothly using a selectable gain (`BtnA`).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP25_Audio_Waveform/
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

static constexpr size_t SAMPLES = 240;
int16_t buf[SAMPLES];
int gains[] = {1, 2, 4, 8};
int gIdx = 1;
bool freeze = false;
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
    if (M5.BtnA.wasPressed()) gIdx = (gIdx + 1) % 4;
    if (M5.BtnB.wasPressed()) freeze = !freeze;

    if (!freeze && !M5.Mic.record(buf, SAMPLES, 16000)) return;

    spr.fillSprite(TFT_BLACK);
    // Subtle oscilloscope grid
    for (int gx = 0; gx < 240; gx += 40) spr.drawFastVLine(gx, 20, 115, TFT_DARKGREY);
    spr.drawFastHLine(0, 77, 240, TFT_DARKGREY);

    int prevY = 77;
    for (int x = 0; x < 240; x++) {
        int scaled = (buf[x] * gains[gIdx]) / 512;
        int y = constrain(77 - scaled, 22, 132);
        if (x > 0) spr.drawLine(x - 1, prevY, x, y, TFT_GREEN);
        prevY = y;
    }

    spr.fillRect(0, 0, 240, 18, TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(8, 5);
    spr.printf("SCOPE | Gain:%dx | %s | A:Gain B:Hold", gains[gIdx], freeze ? "FROZEN" : "LIVE");
    spr.pushSprite(0, 0);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP25_Audio_Waveform
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Drawing connected lines (`drawLine(x-1, prevY, x, y)`) creates a crisp continuous waveform instead of disconnected floating dots.
- Adding a `freeze` toggle (`BtnB`) makes it easy on camera to inspect vowel sounds, whistles, or clapping transients!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add a simple rising zero-crossing trigger before drawing so periodic tones (like a 440Hz tuning fork) stand still on screen instead of scrolling wildly."
- **Verify Against Real Hardware:** Hum a steady note or whistle into the mic and watch clean sine-like cycles appear; press `BtnB` to freeze the frame.
- **Interactive YouTube Challenge:** Display the estimated Zero-Crossing Rate (ZCR) in the top bar as a rough pitch indicator.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP26.

---

[⬅️ EP24](episode_24_notes.md) | [🏠 Home](../README.md) | [EP26 ➡️](episode_26_notes.md)
