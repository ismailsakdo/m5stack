[⬅️ EP19](episode_19_notes.md) | [🏠 Home](../README.md) | [EP21 ➡️](episode_21_notes.md)

# EP20: Phase 1 Capstone – Pocket Companion Dashboard

> Celebrate Phase 1 by combining Sprites, buttons, battery telemetry, brightness presets, NVS save, QR badge, and Pomodoro into one clean Pocket Companion.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 15 min |
| **Project Folder** | `M5StickS3_EP20_Phase1_Capstone/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Integrate 4 functional screens into one responsive, flicker-free firmware.
- Persist user brightness across reboots using `Preferences`.
- Verify zero blocking delays across the entire app.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP20_Phase1_Capstone/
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

enum Page { HOME, TIMER, QR_CARD, SETTINGS };
Page currentPage = HOME;

Preferences prefs;
M5Canvas spr(&M5.Display);

uint8_t brightLevels[] = {40, 120, 220};
int bIdx = 1;
uint32_t pomoSec = 25 * 60;
bool pomoRun = false;
uint32_t lastTick = 0;
uint32_t lastUi = 0;

void drawHome() {
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 24, TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(8, 8);
    spr.printf("COMPANION  |  %d%%  |  %lu KB", M5.Power.getBatteryLevel(), (unsigned long)(ESP.getFreeHeap() / 1024));

    spr.setTextSize(2);
    spr.setTextColor(TFT_CYAN, TFT_BLACK);
    spr.setCursor(12, 42);
    spr.println("Phase 1 Complete!");
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(12, 72);
    spr.printf("Voltage: %d mV | Bright: %d", M5.Power.getBatteryVoltage(), brightLevels[bIdx]);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(12, 114);
    spr.println("B: Next Page  |  A: Page Action");
    spr.pushSprite(0, 0);
}

void drawTimer() {
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 24, pomoRun ? TFT_RED : TFT_DARKCYAN);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, pomoRun ? TFT_RED : TFT_DARKCYAN);
    spr.setCursor(8, 8);
    spr.printf("POMODORO  |  %s", pomoRun ? "RUNNING" : "PAUSED");
    spr.setTextSize(4);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(52, 48);
    spr.printf("%02lu:%02lu", (unsigned long)(pomoSec / 60), (unsigned long)(pomoSec % 60));
    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(12, 114);
    spr.println("A: Start/Pause  HoldA: Reset  B: Next");
    spr.pushSprite(0, 0);
}

void drawQR() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(10, 10, 116, 116, TFT_WHITE);
    M5.Display.qrcode("https://github.com/ismailsakdo/m5stack", 14, 14, 108);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(136, 40);
    M5.Display.println("Scan for Code");
    M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
    M5.Display.setCursor(136, 104);
    M5.Display.println("B: Next Page");
}

void drawSettings() {
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 24, TFT_ORANGE);
    spr.setTextSize(1);
    spr.setTextColor(TFT_BLACK, TFT_ORANGE);
    spr.setCursor(8, 8);
    spr.println("SETTINGS (Saved to NVS)");
    spr.setTextSize(2);
    spr.setTextColor(TFT_WHITE, TFT_BLACK);
    spr.setCursor(12, 50);
    spr.printf("Bright: %d/255", brightLevels[bIdx]);
    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(12, 114);
    spr.println("A: Cycle & Save  |  B: Home");
    spr.pushSprite(0, 0);
}

void render() {
    if (currentPage == HOME) drawHome();
    else if (currentPage == TIMER) drawTimer();
    else if (currentPage == QR_CARD) drawQR();
    else drawSettings();
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    prefs.begin("companion", false);
    bIdx = prefs.getUChar("bidx", 1) % 3;
    prefs.end();
    M5.Display.setBrightness(brightLevels[bIdx]);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnB.wasPressed()) {
        currentPage = (Page)(((int)currentPage + 1) % 4);
        render();
    }
    if (currentPage == TIMER) {
        if (M5.BtnA.wasSingleClicked()) { pomoRun = !pomoRun; lastTick = millis(); render(); }
        if (M5.BtnA.wasHold()) { pomoRun = false; pomoSec = 25 * 60; render(); }
    } else if (currentPage == SETTINGS && M5.BtnA.wasPressed()) {
        bIdx = (bIdx + 1) % 3;
        M5.Display.setBrightness(brightLevels[bIdx]);
        prefs.begin("companion", false);
        prefs.putUChar("bidx", bIdx);
        prefs.end();
        render();
    }

    if (pomoRun && millis() - lastTick >= 1000) {
        lastTick += 1000;
        if (pomoSec > 0) pomoSec--; else pomoRun = false;
        if (currentPage == TIMER) render();
    }
    if (currentPage == HOME && millis() - lastUi >= 1500) {
        lastUi = millis();
        drawHome();
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP20_Phase1_Capstone
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Every lesson from EP01–EP19 is visible here: `M5Canvas` sprites, `enum Page`, non-blocking `millis()` timer, NVS persistence, QR code quiet zone, and safe heap display.
- Switching between Sprite pages and direct `qrcode()` avoids extra sprite memory overhead.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How would you refactor this Phase 1 Capstone into `include/pages.h` and `src/pages.cpp` so each page lives in its own maintainable function?"
- **Verify Against Real Hardware:** Cycle through all 4 pages, start Pomodoro, switch to Home and back (confirm timer kept ticking!), set Brightness, reboot, and confirm setting persisted.
- **Interactive YouTube Challenge:** Prepare for Phase 2! Add a teaser placeholder page named `Sensors Soon`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP21.

---

[⬅️ EP19](episode_19_notes.md) | [🏠 Home](../README.md) | [EP21 ➡️](episode_21_notes.md)
