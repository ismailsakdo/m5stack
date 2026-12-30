[⬅️ EP54](episode_54_notes.md) | [🏠 Home](../README.md) | [EP56 ➡️](episode_56_notes.md)

# EP55: Multi-Sensor Environmental Station UI (Indoor Comfort Dashboard)

> Build a clean 4-tile environmental dashboard displaying Temperature, Humidity, Light, and Battery with comfort color coding.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP55_Indoor_Comfort_Station/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Design a balanced 2×2 metric card layout on the compact 240×135 TFT.
- Evaluate indoor comfort ranges cleanly (temp + humidity indicators).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP55_Indoor_Comfort_Station/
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

M5Canvas spr(&M5.Display);

void drawTile(int x, int y, const char* label, const char* val, uint16_t color) {
    spr.fillRoundRect(x, y, 112, 50, 6, TFT_BLACK);
    spr.drawRoundRect(x, y, 112, 50, 6, color);
    spr.setTextSize(1);
    spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    spr.setCursor(x + 8, y + 6);
    spr.print(label);
    spr.setTextSize(2);
    spr.setTextColor(color, TFT_BLACK);
    spr.setCursor(x + 8, y + 24);
    spr.print(val);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
}

void loop() {
    M5.update();
    // Demo values — plug in SHT3x (EP51) and BH1750 (EP54) functions here!
    float tempC = 25.4f;
    float rh    = 58.0f;
    float lux   = 320.0f;
    int batt    = M5.Power.getBatteryLevel();

    char tStr[16], hStr[16], lStr[16], bStr[16];
    snprintf(tStr, sizeof(tStr), "%.1f C", tempC);
    snprintf(hStr, sizeof(hStr), "%.0f %%", rh);
    snprintf(lStr, sizeof(lStr), "%.0f lx", lux);
    snprintf(bStr, sizeof(bStr), "%d %%", batt);

    spr.fillSprite(TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(8, 6);
    spr.println("COMFORT STATION  |  2x2 SPRITE UI");

    drawTile(6,   24, "TEMP",     tStr, (tempC >= 20 && tempC <= 26) ? TFT_GREEN : TFT_ORANGE);
    drawTile(122, 24, "HUMIDITY", hStr, (rh >= 40 && rh <= 60) ? TFT_GREEN : TFT_YELLOW);
    drawTile(6,   79, "LIGHT",    lStr, (lux >= 250) ? TFT_CYAN : TFT_YELLOW);
    drawTile(122, 79, "BATTERY",  bStr, (batt > 30) ? TFT_GREEN : TFT_RED);
    spr.pushSprite(0, 0);
    delay(500);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP55_Indoor_Comfort_Station
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using reusable `drawTile()` coordinates gives a crisp pro-looking dashboard with zero overlap on a 1.14" TFT.
- Color-coded borders draw attention instantly to out-of-range parameters.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add a warning banner row at the bottom when humidity exceeds `70% RH` (mold risk advisory)."
- **Verify Against Real Hardware:** Confirm all 4 tiles fit cleanly inside `240x135` pixels with equal margins.
- **Interactive YouTube Challenge:** Wire real SHT3x + BH1750 calls from EP51 and EP54 right into `loop()`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP56.

---

[⬅️ EP54](episode_54_notes.md) | [🏠 Home](../README.md) | [EP56 ➡️](episode_56_notes.md)
