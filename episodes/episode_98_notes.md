[⬅️ EP97](episode_97_notes.md) | [🏠 Home](../README.md) | [EP99 ➡️](episode_99_notes.md)

# EP98: Fail-Safe Firmware Hardening, Boot Self-Test (POST) & Error Codes

> Run a structured Power-On Self-Test (POST) checking IMU, Battery, PSRAM, Heap, and Reset Cause — displaying crisp error codes on boot!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP98_Hardening_POST/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Verify every critical subsystem on startup before trusting sensor outputs.
- Encode concise bitmask error codes (e.g., `ERR 0x04`) for easy troubleshooting.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP98_Hardening_POST/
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
#include <esp_system.h>

enum PostFlags : uint8_t {
    ERR_NONE  = 0x00,
    ERR_IMU   = 0x01,
    ERR_PSRAM = 0x02,
    ERR_HEAP  = 0x04,
    ERR_BATT  = 0x08
};

uint8_t runPost() {
    uint8_t flags = ERR_NONE;
    if (!M5.Imu.isEnabled())        flags |= ERR_IMU;
    if (ESP.getFreePsram() == 0)    flags |= ERR_PSRAM;
    if (ESP.getFreeHeap() < 60000)  flags |= ERR_HEAP;
    if (M5.Power.getBatteryLevel() >= 0 && M5.Power.getBatteryLevel() < 10) flags |= ERR_BATT;
    return flags;
}

void drawLine(int y, const char* name, bool ok) {
    M5.Display.setTextColor(ok ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.setCursor(12, y);
    M5.Display.printf("[%s] %s", ok ? "OK" : "!!", name);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    uint8_t errs = runPost();

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, errs == 0 ? TFT_DARKGREEN : TFT_MAROON);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, errs == 0 ? TFT_DARKGREEN : TFT_MAROON);
    M5.Display.setCursor(8, 7);
    M5.Display.printf("POST SELF-TEST  |  CODE: 0x%02X", errs);

    drawLine(34, "IMU Subsystem",       !(errs & ERR_IMU));
    drawLine(52, "PSRAM Available",     !(errs & ERR_PSRAM));
    drawLine(70, "Internal Heap >60KB", !(errs & ERR_HEAP));
    drawLine(88, "Battery >= 10%",      !(errs & ERR_BATT));

    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 114);
    M5.Display.printf("Reset Reason Code: %d", (int)esp_reset_reason());
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP98_Hardening_POST
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Bitmask error codes allow multiple simultaneous faults (`0x05` = IMU + Heap) in just one compact byte — great for MQTT/BLE status packets!
- Seeing `[OK]` ticks on startup gives users immediate field confidence.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Generate a short Markdown troubleshooting table mapping `0x01`, `0x02`, `0x04`, and `0x08` POST codes to plain-English fix steps."
- **Verify Against Real Hardware:** Verify all 4 lines show `[OK]` and `CODE: 0x00` on your StickS3.
- **Interactive YouTube Challenge:** Also probe your attached Grove I2C sensor (EP47) as bit `0x10`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP99.

---

[⬅️ EP97](episode_97_notes.md) | [🏠 Home](../README.md) | [EP99 ➡️](episode_99_notes.md)
