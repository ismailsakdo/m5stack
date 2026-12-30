[⬅️ EP14](episode_14_notes.md) | [🏠 Home](../README.md) | [EP16 ➡️](episode_16_notes.md)

# EP15: Interactive Reaction Time Game

> Build an addictive reflex tester with anti-cheat early-press detection, best-score tracking, and NVS persistence.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP15_Reaction_Time_Game/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Model game states cleanly (`READY`, `WAIT_RANDOM`, `GO`, `RESULT`, `TOO_EARLY`).
- Measure elapsed milliseconds with `millis()` and store the high score.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP15_Reaction_Time_Game/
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
#include <Preferences.h>

enum GameState { READY, WAIT_RANDOM, GO, RESULT, TOO_EARLY };
GameState gs = READY;
uint32_t goAt = 0;
uint32_t lastMs = 0;
uint32_t bestMs = 9999;
Preferences prefs;

void showScreen(uint16_t bg, uint16_t fg, const char* title, const char* sub) {
    M5.Display.fillScreen(bg);
    M5.Display.setTextSize(3);
    M5.Display.setTextColor(fg, bg);
    M5.Display.setCursor(16, 36);
    M5.Display.println(title);
    M5.Display.setTextSize(1);
    M5.Display.setCursor(16, 86);
    M5.Display.println(sub);
    M5.Display.setCursor(16, 112);
    if (bestMs < 9999) M5.Display.printf("Best: %lu ms", (unsigned long)bestMs);
    else M5.Display.print("Best: -- ms");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    prefs.begin("reflex", false);
    bestMs = prefs.getUInt("best", 9999);
    prefs.end();
    showScreen(TFT_BLACK, TFT_CYAN, "REFLEX", "Press BtnA to Start");
}

void loop() {
    M5.update();
    if (gs == READY || gs == RESULT || gs == TOO_EARLY) {
        if (M5.BtnA.wasPressed()) {
            gs = WAIT_RANDOM;
            goAt = millis() + 1500 + (esp_random() % 3000);
            showScreen(TFT_RED, TFT_WHITE, "WAIT...", "Hold on for GREEN");
        }
    } else if (gs == WAIT_RANDOM) {
        if (M5.BtnA.wasPressed()) {
            gs = TOO_EARLY;
            showScreen(TFT_ORANGE, TFT_BLACK, "EARLY!", "BtnA to Retry");
        } else if (millis() >= goAt) {
            gs = GO;
            goAt = millis();
            showScreen(TFT_GREEN, TFT_BLACK, "GO!!", "HIT BtnA NOW");
        }
    } else if (gs == GO) {
        if (M5.BtnA.wasPressed()) {
            lastMs = millis() - goAt;
            char buf[32];
            snprintf(buf, sizeof(buf), "%lu ms", (unsigned long)lastMs);
            if (lastMs < bestMs) {
                bestMs = lastMs;
                prefs.begin("reflex", false);
                prefs.putUInt("best", bestMs);
                prefs.end();
            }
            gs = RESULT;
            showScreen(TFT_NAVY, TFT_WHITE, buf, "BtnA to Play Again");
        }
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP15_Reaction_Time_Game
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `enum GameState` guarantees pressing `BtnA` during red (`WAIT_RANDOM`) catches false starts immediately.
- Saving `bestMs` in NVS turns this into a fun classroom leaderboard challenge across sessions.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How accurate is `millis()` vs `micros()` when measuring human reaction time (~200ms)? Explain why `fillScreen()` speed matters for fair scoring."
- **Verify Against Real Hardware:** Test pressing early (turns orange), waiting for green (measures ms), and rebooting to verify `Best:` survived power loss.
- **Interactive YouTube Challenge:** Display the average of the player's last 3 valid attempts.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP16.

---

[⬅️ EP14](episode_14_notes.md) | [🏠 Home](../README.md) | [EP16 ➡️](episode_16_notes.md)
