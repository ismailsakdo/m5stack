[⬅️ EP26](episode_26_notes.md) | [🏠 Home](../README.md) | [EP28 ➡️](episode_28_notes.md)

# EP27: Playing Simple Melodies & UI Sound Effects (Non-Blocking Notes)

> Build a non-blocking melody sequencer so your StickS3 plays startup chimes and victory jingles while buttons and screen stay responsive.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP27_NonBlocking_Melodies/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Store note frequency + duration arrays cleanly in `struct Note`.
- Advance notes with `millis()` rather than `delay(duration)`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP27_NonBlocking_Melodies/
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

struct Note { float freq; uint16_t ms; };

Note jingle[] = {
    {523.25f, 120}, {659.25f, 120}, {783.99f, 120},
    {1046.5f, 240}, {0.0f, 80}, {783.99f, 110}, {1046.5f, 320}
};
const int NUM_NOTES = sizeof(jingle) / sizeof(jingle[0]);

bool playing = false;
int noteIdx = 0;
uint32_t nextNoteAt = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(64);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 24);
    M5.Display.println("Melody Engine");
    M5.Display.setTextSize(1);
    M5.Display.setCursor(12, 70);
    M5.Display.println("A: Play Jingle | B: Cancel Mid-Song");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        playing = true;
        noteIdx = 0;
        nextNoteAt = millis();
    }
    if (M5.BtnB.wasPressed()) {
        playing = false;
        M5.Speaker.stop();
        M5.Display.fillRect(10, 96, 220, 24, TFT_BLACK);
        M5.Display.setCursor(12, 100);
        M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
        M5.Display.println("Stopped immediately!");
    }

    if (playing && millis() >= nextNoteAt) {
        if (noteIdx < NUM_NOTES) {
            Note n = jingle[noteIdx++];
            if (n.freq > 0) M5.Speaker.tone(n.freq, n.ms - 15);
            M5.Display.fillRect(10, 96, 220, 24, TFT_BLACK);
            M5.Display.setCursor(12, 100);
            M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
            M5.Display.printf("Playing note %d/%d (%.0f Hz)", noteIdx, NUM_NOTES, n.freq);
            nextNoteAt = millis() + n.ms;
        } else {
            playing = false;
        }
    }
    delay(5);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP27_NonBlocking_Melodies
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `n.ms - 15` inserts a tiny crisp articulation gap between consecutive identical notes.
- `freq = 0.0f` acts as a musical rest cleanly without extra flags.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compose a 6-note 'error buzz' and a 4-note 'success chime' using this exact `Note` struct format with frequencies in Hz."
- **Verify Against Real Hardware:** Press `BtnA` then immediately press `BtnB` mid-melody — verify audio cuts off cleanly with zero lag.
- **Interactive YouTube Challenge:** Animate a tiny progress dot traveling across the bottom screen synced to `noteIdx`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP28.

---

[⬅️ EP26](episode_26_notes.md) | [🏠 Home](../README.md) | [EP28 ➡️](episode_28_notes.md)
