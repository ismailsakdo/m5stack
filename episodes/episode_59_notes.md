[⬅️ EP58](episode_58_notes.md) | [🏠 Home](../README.md) | [EP60 ➡️](episode_60_notes.md)

# EP59: External Time-of-Flight Distance / Presence Detection Pattern

> Build a clean proximity-zone UI (`FAR`, `NEAR`, `ALERT`) and learn how VL53L0X (`0x29`) laser ToF sensors handle out-of-range timeouts.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP59_ToF_Distance_Pattern/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Guard against invalid ToF spikes (`8190 mm` / `65535 mm`) cleanly.
- Translate millimeter readings into responsive visual zone alerts.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP59_ToF_Distance_Pattern/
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
#include <Wire.h>

#define PORT_A_SDA -1
#define PORT_A_SCL -1
const uint8_t TOF_ADDR = 0x29;

int mockMm = 850;
bool tofDetected = false;

void checkPresence() {
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.beginTransmission(TOF_ADDR);
    tofDetected = (Wire.endTransmission() == 0);
#endif
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    delay(100);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
#endif
    M5.Display.setRotation(1);
    checkPresence();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) mockMm = (mockMm > 600) ? 180 : (mockMm > 150 ? 450 : 950);

    // Replace mockMm with your VL53L0X driver call (e.g., sensor.readRangeSingleMillimeters())
    int mm = mockMm;
    bool valid = (mm > 0 && mm < 2000);
    uint16_t col = !valid ? TFT_DARKGREY : (mm < 250 ? TFT_RED : (mm < 600 ? TFT_YELLOW : TFT_GREEN));
    const char* zone = !valid ? "OUT OF RANGE" : (mm < 250 ? "ALERT (<25cm)" : (mm < 600 ? "NEAR" : "CLEAR"));

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 10);
    M5.Display.printf("TOF PROXIMITY (0x29: %s)", tofDetected ? "ACK" : "DEMO");

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(col, TFT_BLACK);
    M5.Display.setCursor(12, 38);
    if (valid) M5.Display.printf("%d mm", mm);
    else M5.Display.print("--- mm");

    M5.Display.setTextSize(2);
    M5.Display.setCursor(12, 82);
    M5.Display.println(zone);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 114);
    M5.Display.println("BtnA: Cycle Demo Distance Zone");
    delay(150);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP59_ToF_Distance_Pattern
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Optical laser ToF sensors return sentinel error integers (like `8190`) on dark surfaces or bright sunlight — always filter `valid` before triggering alarms!
- Detecting `0x29` via raw `Wire` confirms hardware wiring before installing a heavier VL53L0X driver.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare ultrasonic sensors (HC-SR04) vs laser Time-of-Flight (VL53L0X) for measuring human posture distance at a desk (~50 cm)."
- **Verify Against Real Hardware:** Test cycling `BtnA` across `CLEAR`, `NEAR`, and `ALERT`, then attach a VL53L0X and verify `0x29: ACK`.
- **Interactive YouTube Challenge:** Pair `ALERT` zone with a soft speaker chime from EP26!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP60.

---

[⬅️ EP58](episode_58_notes.md) | [🏠 Home](../README.md) | [EP60 ➡️](episode_60_notes.md)
