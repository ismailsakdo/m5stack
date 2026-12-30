[⬅️ EP10](episode_10_notes.md) | [🏠 Home](../README.md) | [EP12 ➡️](episode_12_notes.md)

# EP11: Deep Sleep Basics & Power Budget Awareness

> Save battery life dramatically by shutting down the display and entering timed ESP32-S3 deep sleep.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP11_DeepSleep_Basics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Compare Active vs Light Sleep vs Deep Sleep current draw concepts.
- Trigger timed deep sleep using `esp_sleep_enable_timer_wakeup()` and `esp_deep_sleep_start()`.
- Check wakeup cause safely via `esp_sleep_get_wakeup_cause()`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP11_DeepSleep_Basics/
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

const uint64_t SLEEP_SECONDS = 10;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println(cause == ESP_SLEEP_WAKEUP_TIMER ? "Woke: TIMER" : "Cold Boot");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 56);
    M5.Display.printf("Batt: %d%% (%d mV)\n", M5.Power.getBatteryLevel(), M5.Power.getBatteryVoltage());
    M5.Display.setCursor(10, 76);
    M5.Display.println("Sleeping in 4s... (BtnA cancels)");

    uint32_t t0 = millis();
    while (millis() - t0 < 4000) {
        M5.update();
        if (M5.BtnA.wasPressed()) {
            M5.Display.fillRect(0, 74, 240, 24, TFT_BLACK);
            M5.Display.setCursor(10, 76);
            M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
            M5.Display.println("Sleep cancelled! Stay awake.");
            return;
        }
        delay(20);
    }

    M5.Display.sleep();
    M5.Display.setBrightness(0);
    esp_sleep_enable_timer_wakeup(SLEEP_SECONDS * 1000000ULL);
    esp_deep_sleep_start();
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP11_DeepSleep_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Deep sleep resets the CPU on wakeup — execution restarts from `setup()`, NOT where it paused in `loop()`.
- Adding a 4-second cancel window ensures you can still flash new firmware easily over USB-C without racing the sleep timer.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does deep sleep break USB Serial uploads on Mac unless you add a boot delay or enter Download Mode? Explain concisely."
- **Verify Against Real Hardware:** Watch the screen sleep after 4 seconds, wait 10 seconds, and verify it wakes displaying `Woke: TIMER`. Note: USB-C power stays active, so serial reconnect may pause briefly.
- **Interactive YouTube Challenge:** Display the sleep duration countdown (`4... 3... 2... 1...`) before entering deep sleep.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP12.

---

[⬅️ EP10](episode_10_notes.md) | [🏠 Home](../README.md) | [EP12 ➡️](episode_12_notes.md)
