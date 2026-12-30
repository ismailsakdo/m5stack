[⬅️ EP06](episode_6_notes.md) | [🏠 Home](../README.md) | [EP08 ➡️](episode_8_notes.md)

# EP07: Mini-Project – Multi-Mode Click Counter

> Turn your StickS3 into a tally counter supporting step sizes (+1, +5, +10), undo, and hold-to-reset.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9 min |
| **Project Folder** | `M5StickS3_EP07_Click_Counter/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Separate data state (`count`, `stepSize`) from rendering (`drawUI`).
- Add safe reset confirmation via hold gesture.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP07_Click_Counter/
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

int count = 0;
int steps[] = {1, 5, 10};
int stepIdx = 0;
M5Canvas spr(&M5.Display);

void drawUI() {
    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, spr.width(), 22, TFT_DARKCYAN);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    spr.setCursor(8, 7);
    spr.printf("TALLY COUNTER  |  STEP: +%d", steps[stepIdx]);

    spr.setTextSize(5);
    spr.setTextColor(TFT_GREEN, TFT_BLACK);
    spr.setCursor(16, 42);
    spr.printf("%d", count);

    spr.setTextSize(1);
    spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    spr.setCursor(8, 114);
    spr.println("A:+Step  HoldA:Reset  B:StepMode");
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
    if (M5.BtnA.wasSingleClicked()) {
        count += steps[stepIdx];
        drawUI();
    } else if (M5.BtnA.wasHold()) {
        count = 0;
        drawUI();
    }
    if (M5.BtnB.wasPressed()) {
        stepIdx = (stepIdx + 1) % 3;
        drawUI();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP07_Click_Counter
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using an `M5Canvas` sprite prevents the large `textSize(5)` digit from blinking when incremented quickly.
- Separating `stepIdx` into a lookup array (`{1, 5, 10}`) keeps cycling trivial via modulo (`% 3`).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Modify this counter to add a target goal (e.g., 50) with a horizontal progress bar across the bottom of the sprite."
- **Verify Against Real Hardware:** Click rapidly 10 times, switch step size with `BtnB`, then hold `BtnA` to ensure accidental quick taps never wipe the tally.
- **Interactive YouTube Challenge:** Display a small battery percentage indicator in the top-right corner of the blue header bar.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP08.

---

[⬅️ EP06](episode_6_notes.md) | [🏠 Home](../README.md) | [EP08 ➡️](episode_8_notes.md)
