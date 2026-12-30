[⬅️ EP15](episode_15_notes.md) | [🏠 Home](../README.md) | [EP17 ➡️](episode_17_notes.md)

# EP16: Serial Monitor Debugging & Structured Logging

> Stop guessing why firmware misbehaves — set up clean timestamped Serial logs and simple verbosity macros on Mac.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP16_Serial_Debugging/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Open the PlatformIO Serial Monitor at `115200` baud over native USB-CDC.
- Create toggleable `LOG_I` / `LOG_W` / `LOG_E` macros using `Serial.printf`.
- Inspect chip info, flash size, free heap, and PSRAM live.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP16_Serial_Debugging/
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

#define DEBUG_LEVEL 3  // 0=OFF, 1=ERR, 2=WARN, 3=INFO

#define LOG_E(fmt, ...) do { if (DEBUG_LEVEL >= 1) Serial.printf("[%8lu][ERR] " fmt "\n", millis(), ##__VA_ARGS__); } while(0)
#define LOG_W(fmt, ...) do { if (DEBUG_LEVEL >= 2) Serial.printf("[%8lu][WRN] " fmt "\n", millis(), ##__VA_ARGS__); } while(0)
#define LOG_I(fmt, ...) do { if (DEBUG_LEVEL >= 3) Serial.printf("[%8lu][INF] " fmt "\n", millis(), ##__VA_ARGS__); } while(0)

uint32_t lastBeat = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    delay(600); // Allow Mac USB-CDC monitor to attach

    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 20);
    M5.Display.println("Serial Logger");
    M5.Display.setTextSize(1);
    M5.Display.setCursor(10, 56);
    M5.Display.println("Open PIO Monitor @ 115200");
    M5.Display.setCursor(10, 76);
    M5.Display.println("BtnA: Info | BtnB: Simulate Error");

    LOG_I("Chip: %s | Rev: %d | Cores: %d", ESP.getChipModel(), ESP.getChipRevision(), ESP.getChipCores());
    LOG_I("Flash: %u bytes | Free Heap: %u | Free PSRAM: %u", ESP.getFlashChipSize(), ESP.getFreeHeap(), ESP.getFreePsram());
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        LOG_I("BtnA OK | Batt=%d%% | FreeHeap=%u", M5.Power.getBatteryLevel(), ESP.getFreeHeap());
    }
    if (M5.BtnB.wasPressed()) {
        LOG_W("Simulated warning: threshold high");
        LOG_E("Simulated error: check sensor connection");
    }
    if (millis() - lastBeat >= 5000) {
        lastBeat = millis();
        LOG_I("Heartbeat uptime=%lus", millis() / 1000UL);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP16_Serial_Debugging
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `delay(600)` after `Serial.begin()` gives macOS time to enumerate the USB-CDC port so startup logs aren't lost.
- Setting `DEBUG_LEVEL 0` strips noisy serial prints cleanly before deploying to production.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Give me a beginner debugging checklist for reading ESP32-S3 Serial crash output (`Guru Meditation Error` and `Backtrace:`) without pasting sensitive credentials."
- **Verify Against Real Hardware:** Open the PlatformIO Monitor icon (plug icon) in VS Code. Confirm `Chip: ESP32-S3`, `Free Heap`, and `Free PSRAM` print cleanly.
- **Interactive YouTube Challenge:** Log battery millivolts every time it changes by more than 20 mV.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP17.

---

[⬅️ EP15](episode_15_notes.md) | [🏠 Home](../README.md) | [EP17 ➡️](episode_17_notes.md)
