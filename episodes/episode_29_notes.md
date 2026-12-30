[⬅️ EP28](episode_28_notes.md) | [🏠 Home](../README.md) | [EP30 ➡️](episode_30_notes.md)

# EP29: Precision Metronome & Visual Beat Beacon

> Build a musician's pocket metronome (40–200 BPM) pairing accented 4/4 clicks with a flashing visual beat bar.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9 min |
| **Project Folder** | `M5StickS3_EP29_Metronome/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Compute exact beat period (`60000 / bpm` ms) without cumulative drift.
- Differentiate downbeat (`beat == 0`, high pitch) from weak beats.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP29_Metronome/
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

int bpm = 120;
bool running = false;
int beat = 0;
uint32_t nextBeatAt = 0;
M5Canvas spr(&M5.Display);

void render(bool flash) {
    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(10, 10);
    spr.println(running ? "METRONOME  |  RUNNING" : "METRONOME  |  PAUSED");

    spr.setTextSize(4);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(14, 34);
    spr.printf("%d", bpm);
    spr.setTextSize(2);
    spr.setCursor(116, 48);
    spr.println("BPM");

    for (int i = 0; i < 4; i++) {
        uint16_t col = TFT_DARKGREY;
        if (running && i == beat && flash) col = (i == 0) ? TFT_RED : TFT_GREEN;
        spr.fillCircle(36 + i * 54, 96, 12, col);
    }
    spr.setTextSize(1);
    spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    spr.setCursor(10, 118);
    spr.println("A: Start/Stop | B:+10 BPM | HoldB:-10");
    spr.pushSprite(0, 0);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(60);
    render(false);
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        running = !running;
        beat = 0;
        nextBeatAt = millis();
        render(false);
    }
    if (M5.BtnB.wasSingleClicked()) { bpm = min(200, bpm + 10); render(false); }
    if (M5.BtnB.wasHold()) { bpm = max(40, bpm - 10); render(false); }

    if (running && millis() >= nextBeatAt) {
        uint32_t period = 60000UL / (uint32_t)bpm;
        M5.Speaker.tone(beat == 0 ? 1200 : 750, 35);
        render(true);
        beat = (beat + 1) % 4;
        nextBeatAt += period;
    }
    delay(4);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP29_Metronome
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Advancing `nextBeatAt += period` guarantees steady tempo even if rendering a sprite takes 8ms.
- Accenting beat `1` (`1200 Hz` + red circle) makes 4/4 phrasing immediately clear.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How accurate is `millis()` metronome timing vs a hardware timer (`hw_timer_t`) over a 5-minute song?"
- **Verify Against Real Hardware:** Set `120 BPM` and verify 2 beats per second visually and audibly against your phone clock.
- **Interactive YouTube Challenge:** Add a silent/visual-only toggle so drummers can use it in quiet rooms.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP30.

---

[⬅️ EP28](episode_28_notes.md) | [🏠 Home](../README.md) | [EP30 ➡️](episode_30_notes.md)
