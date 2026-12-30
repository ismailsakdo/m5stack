[⬅️ EP05](episode_5_notes.md) | [🏠 Home](../README.md) | [EP07 ➡️](episode_7_notes.md)

# EP06: Mini-Project – Smart Digital Name Badge

> Combine display layout, shapes, colors, and button cycling to build a conference/classroom pocket name badge with switchable roles.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP06_Digital_Badge/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Store structured card profiles in a C++ `struct` array.
- Switch profiles cleanly using `BtnA` and invert theme with `BtnB`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP06_Digital_Badge/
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

struct BadgeProfile {
    const char* name;
    const char* role;
    const char* tag;
    uint16_t color;
};

BadgeProfile profiles[] = {
    {"Dr. Syazwan", "Maker & Educator", "M5Stack Series", TFT_CYAN},
    {"StickS3 Lab", "ESP32-S3 Workshop", "Ethical AI", TFT_GREEN},
    {"ASK ME!", "IoT & Edge Sensors", "Room: MakerLab", TFT_ORANGE}
};

const int NUM_PROFILES = sizeof(profiles) / sizeof(profiles[0]);
int idx = 0;
bool darkMode = true;

void drawBadge() {
    auto &p = profiles[idx];
    uint16_t bg = darkMode ? TFT_BLACK : TFT_WHITE;
    uint16_t fg = darkMode ? TFT_WHITE : TFT_BLACK;

    M5.Display.fillScreen(bg);
    M5.Display.fillRect(0, 0, M5.Display.width(), 28, p.color);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_BLACK, p.color);
    M5.Display.setCursor(10, 10);
    M5.Display.println(p.tag);

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(fg, bg);
    M5.Display.setCursor(10, 48);
    M5.Display.println(p.name);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(p.color, bg);
    M5.Display.setCursor(10, 82);
    M5.Display.println(p.role);

    M5.Display.setTextColor(TFT_DARKGREY, bg);
    M5.Display.setCursor(10, 118);
    M5.Display.printf("Card %d/%d | A:Next B:Theme", idx + 1, NUM_PROFILES);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    drawBadge();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        idx = (idx + 1) % NUM_PROFILES;
        drawBadge();
    }
    if (M5.BtnB.wasPressed()) {
        darkMode = !darkMode;
        drawBadge();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP06_Digital_Badge
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `struct BadgeProfile` bundles related strings and colors together so adding a 4th card requires only one new line.
- `sizeof(profiles) / sizeof(profiles[0])` automatically calculates array length without hard-coding magic numbers.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add a text-wrapping check or font-size fallback so names longer than 18 characters never overflow a `240px` wide screen."
- **Verify Against Real Hardware:** Cycle through all 3 cards in both dark and light mode. Confirm contrast remains readable under bright desk lighting.
- **Interactive YouTube Challenge:** Personalize the 3 cards for your own event, YouTube handle, or classroom team.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP07.

---

[⬅️ EP05](episode_5_notes.md) | [🏠 Home](../README.md) | [EP07 ➡️](episode_7_notes.md)
