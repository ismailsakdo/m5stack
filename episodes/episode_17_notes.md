[⬅️ EP16](episode_16_notes.md) | [🏠 Home](../README.md) | [EP18 ➡️](episode_18_notes.md)

# EP17: Refactoring into Modular Headers (`.h` / `.cpp` Architecture)

> Break a growing `main.cpp` into clean, reusable files inside `include/` and `src/` — the foundation for all Phase 4 & 5 projects.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12–14 min |
| **Project Folder** | `M5StickS3_EP17_Modular_Headers/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Separate declarations (`include/ui_helpers.h`) from implementation (`src/ui_helpers.cpp`).
- Use `#pragma once` header guards to avoid duplicate-definition compiler errors.
- Keep `main.cpp` readable as a high-level orchestrator.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP17_Modular_Headers/
├── platformio.ini
├── include/ui_helpers.h
├── src/ui_helpers.cpp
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

#### `include/ui_helpers.h`
```cpp
#pragma once
#include <M5Unified.h>

void drawHeaderBar(const char* title, uint16_t color);
void drawCenteredValue(const char* label, const char* value, uint16_t valColor);
```

#### `src/ui_helpers.cpp`
```cpp
#include "ui_helpers.h"

void drawHeaderBar(const char* title, uint16_t color) {
    M5.Display.fillRect(0, 0, M5.Display.width(), 24, color);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_BLACK, color);
    M5.Display.setCursor(10, 8);
    M5.Display.print(title);
}

void drawCenteredValue(const char* label, const char* value, uint16_t valColor) {
    M5.Display.fillRect(0, 26, M5.Display.width(), M5.Display.height() - 26, TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(14, 40);
    M5.Display.print(label);

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(valColor, TFT_BLACK);
    M5.Display.setCursor(14, 62);
    M5.Display.print(value);
}
```

```cpp
#include <M5Unified.h>
#include "ui_helpers.h"

int page = 0;

void renderPage() {
    char buf[32];
    if (page == 0) {
        drawHeaderBar("MODULAR UI  |  Page 1/2", TFT_CYAN);
        snprintf(buf, sizeof(buf), "%d%%", M5.Power.getBatteryLevel());
        drawCenteredValue("Battery Level", buf, TFT_GREEN);
    } else {
        drawHeaderBar("MODULAR UI  |  Page 2/2", TFT_ORANGE);
        snprintf(buf, sizeof(buf), "%u KB", ESP.getFreeHeap() / 1024U);
        drawCenteredValue("Free Internal Heap", buf, TFT_YELLOW);
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    renderPage();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        page = (page + 1) % 2;
        renderPage();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP17_Modular_Headers
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- PlatformIO automatically compiles every `.cpp` inside `src/` and adds `include/` to the header search path.
- Putting declarations in `.h` and code in `.cpp` avoids linker `multiple definition` errors.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Review this split between `ui_helpers.h`, `ui_helpers.cpp`, and `main.cpp`. Explain why function bodies shouldn't normally live in `.h` files without `inline`."
- **Verify Against Real Hardware:** Build with `pio run` and confirm clean compilation with zero linker errors. Toggle pages with `BtnA`.
- **Interactive YouTube Challenge:** Add a third helper `drawFooterBar(const char* hint)` to `ui_helpers.h/.cpp`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP18.

---

[⬅️ EP16](episode_16_notes.md) | [🏠 Home](../README.md) | [EP18 ➡️](episode_18_notes.md)
