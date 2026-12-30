[⬅️ EP13](episode_13_notes.md) | [🏠 Home](../README.md) | [EP15 ➡️](episode_15_notes.md)

# EP14: Saving User Settings Permanently with NVS `Preferences`

> Persist theme color, brightness, and boot count in flash memory so settings survive full power-off and unplugging.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP14_NVS_Preferences/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Open, read, write, and close a namespace using ESP32 `Preferences.h`.
- Save flash wear by writing only when a user changes a setting.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP14_NVS_Preferences/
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

Preferences prefs;
uint32_t boots = 0;
uint8_t themeIdx = 0;
const uint16_t themes[] = {TFT_CYAN, TFT_GREEN, TFT_ORANGE, TFT_MAGENTA};
const char* themeNames[] = {"CYAN", "GREEN", "ORANGE", "MAGENTA"};

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 24, themes[themeIdx]);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_BLACK, themes[themeIdx]);
    M5.Display.setCursor(8, 8);
    M5.Display.printf("NVS PREFERENCES  |  Theme: %s", themeNames[themeIdx]);

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 46);
    M5.Display.printf("Total Boots: %lu", (unsigned long)boots);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 96);
    M5.Display.println("BtnA: Save Next Theme");
    M5.Display.setCursor(12, 114);
    M5.Display.println("BtnB: Clear NVS & Restart Counter");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    prefs.begin("sticks3cfg", false);
    boots = prefs.getUInt("boots", 0) + 1;
    themeIdx = prefs.getUChar("theme", 0) % 4;
    prefs.putUInt("boots", boots);
    prefs.end();

    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        themeIdx = (themeIdx + 1) % 4;
        prefs.begin("sticks3cfg", false);
        prefs.putUChar("theme", themeIdx);
        prefs.end();
        render();
    }
    if (M5.BtnB.wasPressed()) {
        prefs.begin("sticks3cfg", false);
        prefs.clear();
        prefs.end();
        boots = 0;
        themeIdx = 0;
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP14_NVS_Preferences
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `Preferences` stores key-value pairs in ESP32 NVS (Non-Volatile Storage) flash — replacing clunky legacy `EEPROM.h` byte offsets.
- Namespace names and keys must be ≤ 15 characters long!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "What happens if a key name in `Preferences.putString()` exceeds 15 characters on ESP32? How would you verify a write actually succeeded?"
- **Verify Against Real Hardware:** Pick `ORANGE`, unplug USB-C completely for 5 seconds, plug back in, and verify `ORANGE` persists and `Total Boots` incremented by 1.
- **Interactive YouTube Challenge:** Also store your chosen brightness level (from EP13) in the same `sticks3cfg` namespace.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP15.

---

[⬅️ EP13](episode_13_notes.md) | [🏠 Home](../README.md) | [EP15 ➡️](episode_15_notes.md)
