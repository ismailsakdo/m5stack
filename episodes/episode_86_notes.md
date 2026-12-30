[⬅️ EP85](episode_85_notes.md) | [🏠 Home](../README.md) | [EP87 ➡️](episode_87_notes.md)

# EP86: FreeRTOS Basics – Dual-Core Architecture (`Core 0` vs `Core 1`)

> Discover which CPU core Arduino's `loop()` runs on (`Core 1`), what runs on `Core 0` (Wi-Fi/BLE), and inspect FreeRTOS tick rate.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP86_FreeRTOS_DualCore_Intro/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Query the executing core with `xPortGetCoreID()`.
- Measure task stack headroom with `uxTaskGetStackHighWaterMark(NULL)`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP86_FreeRTOS_DualCore_Intro/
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

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKCYAN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    M5.Display.setCursor(8, 7);
    M5.Display.println("FREERTOS DUAL-CORE INSPECTOR");

    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 36);
    M5.Display.printf("CPU Cores        : %d", ESP.getChipCores());
    M5.Display.setCursor(10, 56);
    M5.Display.printf("setup() Core ID  : %d", xPortGetCoreID());
    M5.Display.setCursor(10, 76);
    M5.Display.printf("Tick Rate (Hz)   : %d", configTICK_RATE_HZ);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 96);
    M5.Display.printf("Stack Free Words : %u", (unsigned)uxTaskGetStackHighWaterMark(NULL));
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(10, 118);
    M5.Display.println("Core 0 = Radio/Sys | Core 1 = App/UI");
}

void loop() {
    M5.update();
    vTaskDelay(pdMS_TO_TICKS(50)); // Friendly RTOS yield!
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP86_FreeRTOS_DualCore_Intro
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `vTaskDelay(pdMS_TO_TICKS(50))` yields the CPU cleanly to lower-priority background tasks and idle watchdogs.
- Remember: ESP32-S3 has **two** Xtensa LX7 cores (`0` and `1`) — Arduino puts `setup()/loop()` on Core `1` by default.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain the difference between `vTaskDelay()` and `delayMicroseconds()` inside a FreeRTOS task."
- **Verify Against Real Hardware:** Confirm screen prints `CPU Cores: 2`, `setup() Core ID: 1`, and `Tick Rate: 1000`.
- **Interactive YouTube Challenge:** Print `uxTaskGetStackHighWaterMark(NULL)` in bytes (`* sizeof(StackType_t)`).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP87.

---

[⬅️ EP85](episode_85_notes.md) | [🏠 Home](../README.md) | [EP87 ➡️](episode_87_notes.md)
