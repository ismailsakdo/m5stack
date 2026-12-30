[⬅️ EP89](episode_89_notes.md) | [🏠 Home](../README.md) | [EP91 ➡️](episode_91_notes.md)

# EP90: Watchdog Timers (TWDT) & Automatic Fault Recovery

> Arm the ESP32-S3 Task Watchdog Timer (`esp_task_wdt`) so a frozen sensor or infinite loop triggers a clean self-reboot within 5 seconds!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP90_Watchdog_TWDT/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Initialize `esp_task_wdt_init(5, true)` and register `loop()` with `esp_task_wdt_add(NULL)`.
- Test a simulated freeze safely via `BtnA` and confirm automatic hardware recovery.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP90_Watchdog_TWDT/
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
#include <esp_task_wdt.h>
#include <esp_system.h>

const char* resetReasonStr(esp_reset_reason_t r) {
    if (r == ESP_RST_TASK_WDT) return "TASK WATCHDOG RESET!";
    if (r == ESP_RST_POWERON)  return "Normal Power-On";
    if (r == ESP_RST_SW)       return "Software Reset";
    return "Other Reset";
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    esp_reset_reason_t rr = esp_reset_reason();
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(rr == ESP_RST_TASK_WDT ? TFT_RED : TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 16);
    M5.Display.printf("Boot Cause: %s", resetReasonStr(rr));
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 48);
    M5.Display.println("Watchdog armed: 5s timeout");
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 76);
    M5.Display.println("BtnA: Simulate Hang (infinite loop)");

    // Arduino-ESP32 v2.x TWDT API (espressif32@6.12.0)
    esp_task_wdt_init(5, true);
    esp_task_wdt_add(NULL);
}

void loop() {
    M5.update();
    esp_task_wdt_reset(); // "Pet" the watchdog every clean pass

    if (M5.BtnA.wasPressed()) {
        M5.Display.fillScreen(TFT_MAROON);
        M5.Display.setCursor(10, 50);
        M5.Display.setTextSize(2);
        M5.Display.println("HUNG! Wait 5s...");
        while (true) {} // Intentionally starve watchdog!
    }
    vTaskDelay(pdMS_TO_TICKS(50));
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP90_Watchdog_TWDT
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Checking `esp_reset_reason()` at boot proves *why* your field node rebooted — essential diagnostic telemetry for remote IoT!
- Note: `esp_task_wdt_init(5, true)` is the Arduino-ESP32 v2.x signature matching `espressif32@6.12.0`.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How would you report `esp_reset_reason()` over MQTT right on reconnect so you immediately know if a remote sensor hit a brownout or watchdog panic?"
- **Verify Against Real Hardware:** Press `BtnA`, watch screen freeze red for ~5 seconds, then verify automatic reboot displaying **`Boot Cause: TASK WATCHDOG RESET!`**.
- **Interactive YouTube Challenge:** Persist a `wdt_count` integer inside NVS `Preferences` (EP14) whenever `rr == ESP_RST_TASK_WDT`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP91.

---

[⬅️ EP89](episode_89_notes.md) | [🏠 Home](../README.md) | [EP91 ➡️](episode_91_notes.md)
