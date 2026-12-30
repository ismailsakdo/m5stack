[⬅️ EP88](episode_88_notes.md) | [🏠 Home](../README.md) | [EP90 ➡️](episode_90_notes.md)

# EP89: Protecting Shared I2C & Display Resources with Mutexes

> Prevent garbled screens and corrupted I2C transactions when two tasks compete for the exact same peripheral using `xSemaphoreCreateMutex()`.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP89_Mutex_Protection/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Wrap shared SPI/I2C calls with `xSemaphoreTake()` / `xSemaphoreGive()`.
- Understand deadlock rules (always unlock every exit path, never wait forever).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP89_Mutex_Protection/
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

SemaphoreHandle_t displayMutex;

void taskA(void* param) {
    uint32_t c = 0;
    for (;;) {
        if (xSemaphoreTake(displayMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            M5.Display.fillRect(0, 26, 240, 44, TFT_BLACK);
            M5.Display.setTextSize(2);
            M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
            M5.Display.setCursor(10, 38);
            M5.Display.printf("Task A: %lu", (unsigned long)c++);
            xSemaphoreGive(displayMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(180));
    }
}

void taskB(void* param) {
    uint32_t c = 0;
    for (;;) {
        if (xSemaphoreTake(displayMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
            M5.Display.fillRect(0, 74, 240, 44, TFT_BLACK);
            M5.Display.setTextSize(2);
            M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
            M5.Display.setCursor(10, 86);
            M5.Display.printf("Task B: %lu", (unsigned long)c++);
            xSemaphoreGive(displayMutex);
        }
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 7);
    M5.Display.println("MUTEX-PROTECTED DUAL TASK TFT");

    displayMutex = xSemaphoreCreateMutex();
    xTaskCreatePinnedToCore(taskA, "TaskA", 4096, nullptr, 1, nullptr, 1);
    xTaskCreatePinnedToCore(taskB, "TaskB", 4096, nullptr, 1, nullptr, 1);
}

void loop() {
    M5.update();
    vTaskDelay(pdMS_TO_TICKS(50));
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP89_Mutex_Protection
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Without `displayMutex`, Task B could change cursor coordinates or text color halfway through Task A's `printf`, producing scrambled garbage!
- Always pass a finite timeout (`pdMS_TO_TICKS(100)`) instead of `portMAX_DELAY` so deadlocks remain recoverable.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain **priority inversion** and why FreeRTOS Mutexes include priority inheritance (unlike plain Binary Semaphores)."
- **Verify Against Real Hardware:** Observe Task A (green) and Task B (yellow) updating cleanly at different rates with zero overlapping characters.
- **Interactive YouTube Challenge:** Also wrap `M5.Imu.update()` inside a dedicated `i2cMutex`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP90.

---

[⬅️ EP88](episode_88_notes.md) | [🏠 Home](../README.md) | [EP90 ➡️](episode_90_notes.md)
