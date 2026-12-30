[⬅️ EP01](episode_1_notes.md) | [🏠 Home](../README.md) | [EP03 ➡️](episode_3_notes.md)

# EP02: `M5.Display` Basics – Text, Colors, and Screen Rotation

> Explore all four screen rotations, RGB565 colors, text scaling, alignment, and clean screen clearing on the 135×240 TFT.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9–11 min |
| **Project Folder** | `M5StickS3_EP02_Display_Basics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Cycle through rotations `0` to `3` and observe how `width()` and `height()` swap.
- Mix custom colors with `M5.Display.color565(r, g, b)`.
- Overwrite text cleanly without full-screen flicker by passing foreground + background colors.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP02_Display_Basics/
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

uint8_t rot = 1;
uint32_t lastSwitch = 0;

void drawScreen(uint8_t r) {
    M5.Display.setRotation(r);
    M5.Display.fillScreen(TFT_BLACK);

    uint16_t accent = M5.Display.color565(0, 200, 140);
    M5.Display.drawRect(0, 0, M5.Display.width(), M5.Display.height(), accent);

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(accent, TFT_BLACK);
    M5.Display.setCursor(10, 12);
    M5.Display.printf("Rot: %u\n", r);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 42);
    M5.Display.printf("W:%d  H:%d\n", M5.Display.width(), M5.Display.height());

    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 62);
    M5.Display.println("BtnA: Next Rotation");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    drawScreen(rot);
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed() || (millis() - lastSwitch > 5000)) {
        rot = (rot + 1) % 4;
        drawScreen(rot);
        lastSwitch = millis();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP02_Display_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `setRotation(0..3)` rotates coordinates in hardware — `0`/`2` are portrait (`135x240`), `1`/`3` are landscape (`240x135`).
- `color565(r, g, b)` converts familiar 0–255 RGB values into the 16-bit format used by TFT panels.
- Calling `drawScreen()` only when state changes prevents constant redraw flicker.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Write a tiny helper function using `M5.Display.setTextDatum(middle_center)` that centers any title string horizontally and vertically regardless of screen rotation."
- **Verify Against Real Hardware:** Watch the rectangle border on all four rotations — check if any side clips by 1 pixel on your unit and verify `width()` / `height()` match `135` and `240`.
- **Interactive YouTube Challenge:** Modify `accent` so each rotation displays a unique brand color (cyan, orange, magenta, green).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP03.

---

[⬅️ EP01](episode_1_notes.md) | [🏠 Home](../README.md) | [EP03 ➡️](episode_3_notes.md)
