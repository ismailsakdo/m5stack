[⬅️ EP12](episode_12_notes.md) | [🏠 Home](../README.md) | [EP14 ➡️](episode_14_notes.md)

# EP13: Screen Brightness Dimmer & Auto-Fade Backlight

> Build a smooth step dimmer with idle auto-dimming to save power and reduce eye strain during night testing.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 8–10 min |
| **Project Folder** | `M5StickS3_EP13_Screen_Brightness/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Adjust backlight PWM level via `M5.Display.setBrightness(0..255)`.
- Implement an inactivity timer that dims gently after 10 seconds and wakes on press.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP13_Screen_Brightness/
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

const uint8_t levels[] = {20, 64, 128, 192, 255};
int idx = 3;
bool dimmed = false;
uint32_t lastActivity = 0;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(12, 16);
    M5.Display.printf("Bright: %d%%", map(levels[idx], 0, 255, 0, 100));

    int barW = map(levels[idx], 0, 255, 0, 210);
    M5.Display.drawRect(14, 58, 212, 20, TFT_WHITE);
    M5.Display.fillRect(15, 59, barW, 18, TFT_CYAN);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(14, 98);
    M5.Display.println("A: Brighter | B: Dimmer");
    M5.Display.setCursor(14, 114);
    M5.Display.println(dimmed ? "State: Auto-Dimmed" : "Auto-dim after 10s idle");
}

void applyLevel(uint8_t val) {
    M5.Display.setBrightness(val);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    applyLevel(levels[idx]);
    lastActivity = millis();
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed()) {
        if (dimmed) {
            dimmed = false;
        } else if (M5.BtnA.wasPressed() && idx < 4) {
            idx++;
        } else if (M5.BtnB.wasPressed() && idx > 0) {
            idx--;
        }
        applyLevel(levels[idx]);
        lastActivity = millis();
        render();
    }
    if (!dimmed && millis() - lastActivity > 10000) {
        dimmed = true;
        applyLevel(15);
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP13_Screen_Brightness
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `setBrightness()` accepts `0` (off) to `255` (max), letting `M5Unified` drive the exact backlight circuit on your StickS3.
- First press while auto-dimmed restores brightness without accidentally changing the level setting.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Rewrite `applyLevel()` to ramp smoothly from the current brightness to the target brightness in steps of 5 without blocking `M5.update()`."
- **Verify Against Real Hardware:** Confirm that level `20` is still faintly readable in a dark room so users don't mistakenly think their StickS3 bricked at `0`.
- **Interactive YouTube Challenge:** Display the remaining seconds until auto-dim (`10s -> 0s`) in the bottom corner.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP14.

---

[⬅️ EP12](episode_12_notes.md) | [🏠 Home](../README.md) | [EP14 ➡️](episode_14_notes.md)
