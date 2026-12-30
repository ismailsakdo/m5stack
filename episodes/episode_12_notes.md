[⬅️ EP11](episode_11_notes.md) | [🏠 Home](../README.md) | [EP13 ➡️](episode_13_notes.md)

# EP12: Wake-on-Timer, RTC Check & Persistent Boot Counter (`RTC_DATA_ATTR`)

> Keep lightweight counters alive across deep sleep using RTC slow memory, and verify safely whether external RTC hardware is enabled.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP12_Wake_RTC_Data/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Preserve integers across deep sleep cycles using `RTC_DATA_ATTR`.
- Check `M5.Rtc.isEnabled()` before assuming a dedicated RTC chip exists.
- Compare RTC RAM (resets on power loss) vs Flash NVS (EP14).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP12_Wake_RTC_Data/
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
#include <esp_sleep.h>

RTC_DATA_ATTR uint32_t bootCount = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    bootCount++;

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 14);
    M5.Display.printf("Wake #%lu", (unsigned long)bootCount);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 50);
    M5.Display.printf("External RTC chip: %s", M5.Rtc.isEnabled() ? "YES" : "NO");

    M5.Display.setCursor(10, 72);
    M5.Display.println("BtnA: Sleep 8s & Increment");
    M5.Display.setCursor(10, 92);
    M5.Display.println("BtnB: Reset RTC Counter");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        M5.Display.setCursor(10, 112);
        M5.Display.println("Entering deep sleep...");
        delay(400);
        M5.Display.sleep();
        esp_sleep_enable_timer_wakeup(8ULL * 1000000ULL);
        esp_deep_sleep_start();
    }
    if (M5.BtnB.wasPressed()) {
        bootCount = 0;
        M5.Display.fillRect(10, 14, 220, 24, TFT_BLACK);
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(10, 14);
        M5.Display.print("Wake #0 (Reset)");
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP12_Wake_RTC_Data
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Variables tagged `RTC_DATA_ATTR` live inside ESP32-S3 RTC slow RAM, surviving deep sleep without wearing out flash memory.
- Always query `M5.Rtc.isEnabled()` before calling `getTime()` — never trust an AI assuming every M5 board includes a BM8563 chip.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare `RTC_DATA_ATTR` vs ESP32 `Preferences` (NVS) for saving a counter every 10 seconds over 1 year. Which avoids flash wear-out?"
- **Verify Against Real Hardware:** Press `BtnA` three times (waiting for each 8s wake). Confirm `Wake #2`, `Wake #3`, `Wake #4`, then unplug completely and verify it drops back to `#1`.
- **Interactive YouTube Challenge:** To also wake via a physical button pin (`ext0`/`ext1`), inspect the official M5Stack StickS3 schematic first and document the verified GPIO pin in a comment.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP13.

---

[⬅️ EP11](episode_11_notes.md) | [🏠 Home](../README.md) | [EP13 ➡️](episode_13_notes.md)
