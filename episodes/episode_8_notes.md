[⬅️ EP07](episode_7_notes.md) | [🏠 Home](../README.md) | [EP09 ➡️](episode_9_notes.md)

# EP08: Mini-Project – Non-Blocking Pomodoro Focus Timer

> Build a real study/coding timer (25 min Focus / 5 min Break) using `millis()` instead of blocking `delay()` calls.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP08_Pomodoro_Timer/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement a 3-state timer (`IDLE`, `FOCUS`, `BREAK`) without freezing buttons.
- Render a clean `MM:SS` clock plus horizontal progress bar.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP08_Pomodoro_Timer/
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

enum TimerMode { IDLE, FOCUS, BREAK_TIME };
TimerMode mode = IDLE;

const uint32_t FOCUS_SEC = 25 * 60;
const uint32_t BREAK_SEC = 5 * 60;
uint32_t remainingSec = FOCUS_SEC;
uint32_t totalSec = FOCUS_SEC;
uint32_t lastTick = 0;
bool paused = false;

M5Canvas spr(&M5.Display);

void drawTimer() {
    uint16_t accent = (mode == FOCUS) ? TFT_RED : (mode == BREAK_TIME ? TFT_GREEN : TFT_CYAN);
    const char* label = (mode == FOCUS) ? "FOCUS" : (mode == BREAK_TIME ? "BREAK" : "READY");
    if (paused && mode != IDLE) label = "PAUSED";

    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, spr.width(), 22, accent);
    spr.setTextSize(1);
    spr.setTextColor(TFT_BLACK, accent);
    spr.setCursor(8, 7);
    spr.printf("POMODORO  |  %s", label);

    uint32_t mm = remainingSec / 60;
    uint32_t ss = remainingSec % 60;
    spr.setTextSize(4);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(52, 42);
    spr.printf("%02lu:%02lu", (unsigned long)mm, (unsigned long)ss);

    // Progress bar
    int barW = 216;
    int elapsedW = map((long)(totalSec - remainingSec), 0, (long)totalSec, 0, barW);
    spr.drawRect(12, 92, barW, 12, TFT_DARKGREY);
    if (elapsedW > 0) spr.fillRect(14, 94, max(0, elapsedW - 4), 8, accent);

    spr.setTextSize(1);
    spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    spr.setCursor(12, 114);
    spr.println("A: Start/Pause  B: Switch/Reset");
    spr.pushSprite(0, 0);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(M5.Display.width(), M5.Display.height());
    drawTimer();
}

void loop() {
    M5.update();
    bool dirty = false;

    if (M5.BtnA.wasPressed()) {
        if (mode == IDLE) { mode = FOCUS; paused = false; lastTick = millis(); }
        else { paused = !paused; lastTick = millis(); }
        dirty = true;
    }
    if (M5.BtnB.wasPressed()) {
        if (mode == FOCUS) { mode = BREAK_TIME; totalSec = remainingSec = BREAK_SEC; }
        else { mode = FOCUS; totalSec = remainingSec = FOCUS_SEC; }
        paused = false;
        lastTick = millis();
        dirty = true;
    }

    if (mode != IDLE && !paused && millis() - lastTick >= 1000) {
        lastTick += 1000;
        if (remainingSec > 0) {
            remainingSec--;
        } else {
            if (mode == FOCUS) { mode = BREAK_TIME; totalSec = remainingSec = BREAK_SEC; }
            else { mode = FOCUS; totalSec = remainingSec = FOCUS_SEC; }
        }
        dirty = true;
    }

    if (dirty) drawTimer();
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP08_Pomodoro_Timer
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `lastTick += 1000` (instead of `lastTick = millis()`) prevents cumulative drift over 25 minutes.
- Because `loop()` never waits inside `delay(1000)`, button presses respond within 10ms even mid-countdown.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Check this Pomodoro code for edge cases when `remainingSec` hits 0 or when `millis()` overflows after 49 days. Is `millis() - lastTick >= 1000` overflow-safe?"
- **Verify Against Real Hardware:** Temporarily set `FOCUS_SEC = 10` and `BREAK_SEC = 5` to confirm automatic state switch before changing back to `25 * 60`.
- **Interactive YouTube Challenge:** Track and display the total count of completed Focus sessions in the header bar.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP09.

---

[⬅️ EP07](episode_7_notes.md) | [🏠 Home](../README.md) | [EP09 ➡️](episode_9_notes.md)
