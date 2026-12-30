[⬅️ EP86](episode_86_notes.md) | [🏠 Home](../README.md) | [EP88 ➡️](episode_88_notes.md)

# EP87: Pinning UI & Sensor Tasks with `xTaskCreatePinnedToCore`

> Spawn a dedicated high-frequency IMU sampling task pinned to Core 0 while keeping TFT rendering smooth on Core 1!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP87_Pinned_Tasks/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Launch a background task safely using `xTaskCreatePinnedToCore()`.
- Share atomic floats cleanly for visualization and compare task counters.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP87_Pinned_Tasks/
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

volatile float sharedAz = 0.0f;
volatile uint32_t sensorTicks = 0;

void sensorTask(void* param) {
    for (;;) {
        float ax, ay, az;
        M5.Imu.update();
        M5.Imu.getAccel(&ax, &ay, &az);
        sharedAz = az;
        sensorTicks++;
        vTaskDelay(pdMS_TO_TICKS(20)); // 50 Hz
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    // Pin sensor loop to Core 0 (stack 4096 bytes)
    xTaskCreatePinnedToCore(sensorTask, "ImuTask", 4096, nullptr, 1, nullptr, 0);
}

void loop() {
    M5.update();
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 12);
    M5.Display.printf("UI Core: %d  |  Sensor Core: 0", xPortGetCoreID());

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 44);
    M5.Display.printf("AZ:%+5.2f g", sharedAz);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 96);
    M5.Display.printf("50Hz Task Samples: %lu", (unsigned long)sensorTicks);
    vTaskDelay(pdMS_TO_TICKS(150));
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP87_Pinned_Tasks
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Note: if Core 0 also uses heavy Wi-Fi/BLE, pin your own compute/sensor tasks to **Core 1** so radios never starve!
- 4096 bytes is a generous safe starter stack — shrink only after checking `uxTaskGetStackHighWaterMark()`.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why could calling `M5.Imu.update()` on Core 0 while another task accesses `M5.Display` or `M5.Power` on Core 1 risk an internal I2C collision? (Teaser for EP89 Mutexes!)"
- **Verify Against Real Hardware:** Observe `50Hz Task Samples` increasing by ~50 every second smoothly even while `loop()` pauses 150ms!
- **Interactive YouTube Challenge:** Display the Sensor Task's free stack watermark inside `loop()` via a `TaskHandle_t`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP88.

---

[⬅️ EP86](episode_86_notes.md) | [🏠 Home](../README.md) | [EP88 ➡️](episode_88_notes.md)
