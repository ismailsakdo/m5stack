[⬅️ EP09](episode_9_notes.md) | [🏠 Home](../README.md) | [EP11 ➡️](episode_11_notes.md)

# EP10: Phase 1 Mid-Point Menu Launcher (UI Navigation)

> Combine a clean vertical list menu with highlight cursor, button navigation, and lightweight mini-app dispatch.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP10_Menu_Launcher/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement a reusable menu UI (`BtnB` moves down, `BtnA` selects/exits).
- Organize screen views using `enum AppState`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP10_Menu_Launcher/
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

enum AppState { MENU, APP_BATTERY, APP_BADGE, APP_RANDOM };
AppState state = MENU;

const char* items[] = {"Battery Monitor", "Channel Badge", "Lucky Number"};
const int NUM_ITEMS = 3;
int selected = 0;
int lucky = 0;
M5Canvas spr(&M5.Display);

void drawMenu() {
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, spr.width(), 24, TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(10, 8);
    spr.println("StickS3 Launcher  |  B:Move A:Open");

    for (int i = 0; i < NUM_ITEMS; i++) {
        int y = 34 + i * 30;
        if (i == selected) {
            spr.fillRoundRect(8, y, 224, 24, 4, TFT_DARKCYAN);
            spr.setTextColor(TFT_WHITE, TFT_DARKCYAN);
        } else {
            spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
        }
        spr.setTextSize(2);
        spr.setCursor(18, y + 4);
        spr.println(items[i]);
    }
    spr.pushSprite(0, 0);
}

void drawApp() {
    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
    spr.setCursor(10, 118);
    spr.println("Press BtnA to return to Menu");

    spr.setTextSize(2);
    if (state == APP_BATTERY) {
        spr.setTextColor(TFT_GREEN, TFT_BLACK);
        spr.setCursor(16, 40);
        spr.printf("Batt: %d%%\n", M5.Power.getBatteryLevel());
        spr.setCursor(16, 70);
        spr.printf("%d mV", M5.Power.getBatteryVoltage());
    } else if (state == APP_BADGE) {
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(16, 45);
        spr.println("Dr. Syazwan AI");
        spr.setTextSize(1);
        spr.setCursor(16, 75);
        spr.println("M5Stack 100-Episode Series");
    } else if (state == APP_RANDOM) {
        spr.setTextColor(TFT_YELLOW, TFT_BLACK);
        spr.setCursor(16, 45);
        spr.printf("Lucky #: %d", lucky);
    }
    spr.pushSprite(0, 0);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(M5.Display.width(), M5.Display.height());
    drawMenu();
}

void loop() {
    M5.update();
    if (state == MENU) {
        if (M5.BtnB.wasPressed()) { selected = (selected + 1) % NUM_ITEMS; drawMenu(); }
        if (M5.BtnA.wasPressed()) {
            if (selected == 0) state = APP_BATTERY;
            else if (selected == 1) state = APP_BADGE;
            else { state = APP_RANDOM; lucky = (esp_random() % 100) + 1; }
            drawApp();
        }
    } else {
        if (M5.BtnA.wasPressed()) { state = MENU; drawMenu(); }
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP10_Menu_Launcher
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Tracking `AppState` keeps menu logic completely decoupled from individual mini-apps.
- Returning to `MENU` on `BtnA` gives every sub-app a predictable, beginner-friendly exit gesture.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Suggest a clean way to scale this menu to 8 items with scrolling so rows never go below `y = 135`."
- **Verify Against Real Hardware:** Cycle through all 3 items, open each, and confirm returning to `MENU` restores the previous highlight cursor.
- **Interactive YouTube Challenge:** Add a 4th item (`System Info`) displaying `ESP.getChipModel()` and free heap bytes.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP11.

---

[⬅️ EP09](episode_9_notes.md) | [🏠 Home](../README.md) | [EP11 ➡️](episode_11_notes.md)
