[⬅️ EP41](episode_41_notes.md) | [🏠 Home](../README.md) | [EP43 ➡️](episode_43_notes.md)

# EP42: Controlling External 5V Power (`M5.Power.setExtOutput`) Safely

> Toggle the Grove Port A 5V power rail in software so sensors stay unpowered during sleep or fault recovery.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP42_Ext5V_Power_Control/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Turn Grove 5V power ON and OFF cleanly using `M5.Power.setExtOutput(bool)`.
- Query real rail state via `M5.Power.getExtOutput()` and display battery impact.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP42_Ext5V_Power_Control/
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

bool extOn = false;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 24, extOn ? TFT_DARKGREEN : TFT_MAROON);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, extOn ? TFT_DARKGREEN : TFT_MAROON);
    M5.Display.setCursor(10, 8);
    M5.Display.printf("GROVE 5V RAIL  |  %s", extOn ? "ENABLED" : "OFF");

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(extOn ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.setCursor(12, 42);
    M5.Display.printf("setExtOutput(%s)", extOn ? "true" : "false");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 78);
    M5.Display.printf("Reported State: %s | Batt: %d mV",
        M5.Power.getExtOutput() ? "HIGH" : "LOW",
        M5.Power.getBatteryVoltage());

    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 108);
    M5.Display.println("BtnA: Toggle 5V Grove Power");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    // Start safely OFF until explicitly needed
    M5.Power.setExtOutput(false);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        extOn = !extOn;
        M5.Power.setExtOutput(extOn);
        delay(50); // Allow rail capacitor to settle
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP42_Ext5V_Power_Control
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Power-cycling external I2C/gas sensors with `setExtOutput(false)` → wait → `setExtOutput(true)` recovers stuck chips cleanly without resetting the whole ESP32.
- Always turn `setExtOutput(false)` before entering deep sleep (EP11) to prevent quiescent drain.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why should you wait 50–150ms after `M5.Power.setExtOutput(true)` before calling `Wire.beginTransmission()` on an external sensor?"
- **Verify Against Real Hardware:** Plug a simple Grove LED/sensor power LED module into Port A and confirm its power LED switches ON/OFF on `BtnA`.
- **Interactive YouTube Challenge:** Add a safety warning on screen reminding users never to exceed the Grove rail's max current limit with big motors.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP43.

---

[⬅️ EP41](episode_41_notes.md) | [🏠 Home](../README.md) | [EP43 ➡️](episode_43_notes.md)
