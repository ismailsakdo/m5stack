[⬅️ EP34](episode_34_notes.md) | [🏠 Home](../README.md) | [EP36 ➡️](episode_36_notes.md)

# EP35: Multi-Device IR Menu Prototype (Verify Before Deploying)

> Build a clean 4-button IR command deck using a `struct` table (Power, Vol+, Vol-, Mute) — ready for verified pins and captured codes.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP35_Multi_IR_Menu/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Map multiple remote commands cleanly inside a data array.
- Combine menu navigation (`BtnB`) with command transmission (`BtnA`).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP35_Multi_IR_Menu/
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

#define VERIFIED_IR_TX_PIN -1

struct IrCmd { const char* name; uint8_t addr; uint8_t cmd; uint16_t color; };
IrCmd deck[] = {
    {"POWER",  0x00, 0x45, TFT_RED},
    {"VOL +",  0x00, 0x15, TFT_GREEN},
    {"VOL -",  0x00, 0x07, TFT_ORANGE},
    {"MUTE",   0x00, 0x47, TFT_CYAN}
};
int sel = 0;

void drawDeck(bool active) {
    M5.Display.fillScreen(TFT_BLACK);
    for (int i = 0; i < 4; i++) {
        int x = (i % 2) * 116 + 8;
        int y = (i / 2) * 52 + 10;
        uint16_t bg = (i == sel) ? (active ? TFT_WHITE : deck[i].color) : TFT_DARKGREY;
        uint16_t fg = (i == sel) ? TFT_BLACK : TFT_WHITE;
        M5.Display.fillRoundRect(x, y, 108, 44, 6, bg);
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(fg, bg);
        M5.Display.setCursor(x + 14, y + 14);
        M5.Display.print(deck[i].name);
    }
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(8, 120);
    M5.Display.println("B: Select   |   A: Send IR Command");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Speaker.end();
    M5.Display.setRotation(1);
    drawDeck(false);
}

void loop() {
    M5.update();
    if (M5.BtnB.wasPressed()) { sel = (sel + 1) % 4; drawDeck(false); }
    if (M5.BtnA.wasPressed()) {
        drawDeck(true);
        // Hook transmitNEC(deck[sel].addr, deck[sel].cmd) here once VERIFIED_IR_TX_PIN is set
        delay(120);
        drawDeck(false);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP35_Multi_IR_Menu
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using a 2×2 button grid maximizes readability on the compact 240×135 screen.
- Separating the command table (`deck[]`) from UI code lets you swap TV/projector/fan profiles without rewriting graphics.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add support for long-pressing `BtnB` to switch between two profiles (`Living Room TV` and `Classroom Projector`)."
- **Verify Against Real Hardware:** Test navigating all 4 tiles and confirm highlight inversion when `BtnA` fires.
- **Interactive YouTube Challenge:** Load your own captured projector or fan codes from EP33 into `deck[]`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP36.

---

[⬅️ EP34](episode_34_notes.md) | [🏠 Home](../README.md) | [EP36 ➡️](episode_36_notes.md)
