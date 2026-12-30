[⬅️ EP03](episode_3_notes.md) | [🏠 Home](../README.md) | [EP05 ➡️](episode_5_notes.md)

# EP04: Reading Buttons (`BtnA`, `BtnB`) & Debouncing Logic

> Handle short clicks, double clicks, long holds, and software debouncing cleanly using `M5Unified` button events.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9–11 min |
| **Project Folder** | `M5StickS3_EP04_Buttons_Logic/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Distinguish `wasPressed()`, `wasClicked()`, `wasDoubleClicked()`, and `wasHold()`.
- Understand why physical tactile switches bounce and how `M5.update()` debounces them.
- Build a visual button-state indicator on screen.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP04_Buttons_Logic/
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

String lastEvent = "Press BtnA or BtnB";
int counter = 0;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 12);
    M5.Display.printf("Count: %d", counter);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 52);
    M5.Display.println("Last Event:");

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 70);
    M5.Display.println(lastEvent);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
    M5.Display.setCursor(10, 112);
    M5.Display.println("A: +1 | Hold A: Reset | B: -1");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    render();
}

void loop() {
    M5.update();
    bool dirty = false;

    if (M5.BtnA.wasSingleClicked()) {
        counter++;
        lastEvent = "A: Single Click";
        dirty = true;
    } else if (M5.BtnA.wasDoubleClicked()) {
        counter += 10;
        lastEvent = "A: Double (+10)";
        dirty = true;
    } else if (M5.BtnA.wasHold()) {
        counter = 0;
        lastEvent = "A: Hold (Reset)";
        dirty = true;
    }

    if (M5.BtnB.wasPressed()) {
        counter--;
        lastEvent = "B: Pressed (-1)";
        dirty = true;
    }

    if (dirty) render();
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP04_Buttons_Logic
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `M5.update()` must run once per `loop()` without long `delay()` calls — it polls hardware states and timestamps edges for debouncing.
- `wasSingleClicked()` waits briefly to ensure a second click isn't coming, whereas `wasPressed()` fires immediately on edge detection.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare `wasPressed()` vs `wasSingleClicked()` in `M5Unified`. Give one UI example where `wasPressed()` is better and one where `wasSingleClicked()` is better."
- **Verify Against Real Hardware:** Test rapid tapping on `BtnA` vs holding for ~0.5–1s. Note the exact response lag between `wasSingleClicked()` and `wasPressed()`.
- **Interactive YouTube Challenge:** Add a visual red dot indicator in the top-right corner that lights up while `M5.BtnA.isPressed()` is true.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP05.

---

[⬅️ EP03](episode_3_notes.md) | [🏠 Home](../README.md) | [EP05 ➡️](episode_5_notes.md)
