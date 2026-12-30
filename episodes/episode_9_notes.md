[⬅️ EP08](episode_8_notes.md) | [🏠 Home](../README.md) | [EP10 ➡️](episode_10_notes.md)

# EP09: Mini-Project – Interactive Dice Roller

> Generate fair random numbers using the ESP32-S3 hardware RNG (`esp_random()`), animate the roll, and render crisp die pips.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9 min |
| **Project Folder** | `M5StickS3_EP09_Dice_Roller/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Use hardware entropy (`esp_random()`) instead of predictable `rand()`.
- Draw vector die pips dynamically for values `1` through `6`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP09_Dice_Roller/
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
#include <esp_system.h>

int dieValue = 6;
bool rolling = false;
uint32_t rollEnd = 0;
uint32_t lastFrame = 0;
M5Canvas spr(&M5.Display);

void drawDieFace(int cx, int cy, int size, int val) {
    int half = size / 2;
    int off = size / 4;
    spr.fillRoundRect(cx - half, cy - half, size, size, 12, TFT_WHITE);
    spr.drawRoundRect(cx - half, cy - half, size, size, 12, TFT_DARKGREY);

    int r = 7;
    auto pip = [&](int dx, int dy) { spr.fillCircle(cx + dx, cy + dy, r, TFT_BLACK); };

    if (val % 2 == 1) pip(0, 0);
    if (val >= 2) { pip(-off, -off); pip(off, off); }
    if (val >= 4) { pip(off, -off); pip(-off, off); }
    if (val == 6) { pip(-off, 0); pip(off, 0); }
}

void drawUI() {
    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(10, 12);
    spr.println(rolling ? "Rolling..." : "Press BtnA to Roll");

    drawDieFace(120, 72, 82, dieValue);

    spr.setTextSize(2);
    spr.setTextColor(TFT_YELLOW, TFT_BLACK);
    spr.setCursor(185, 62);
    spr.printf("%d", dieValue);
    spr.pushSprite(0, 0);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(M5.Display.width(), M5.Display.height());
    drawUI();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed() && !rolling) {
        rolling = true;
        rollEnd = millis() + 650;
        lastFrame = 0;
    }

    if (rolling && millis() - lastFrame >= 65) {
        dieValue = (esp_random() % 6) + 1;
        lastFrame = millis();
        drawUI();
        if (millis() >= rollEnd) {
            rolling = false;
            drawUI();
        }
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP09_Dice_Roller
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `esp_random()` uses the ESP32-S3 hardware true random number generator rather than a fixed software seed.
- The lambda `pip(dx, dy)` computes all 6 standard die faces in just 4 readable `if` statements.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain why modulo bias happens when computing `esp_random() % 6` and why for a 32-bit unsigned integer it is negligible (less than 1 in 700 million)."
- **Verify Against Real Hardware:** Roll 30 times and verify all faces `1–6` draw symmetrical pips with no overlap.
- **Interactive YouTube Challenge:** Use `BtnB` to toggle between D6 (pip mode) and D20 (large numeric RPG die mode).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP10.

---

[⬅️ EP08](episode_8_notes.md) | [🏠 Home](../README.md) | [EP10 ➡️](episode_10_notes.md)
