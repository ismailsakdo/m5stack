[⬅️ EP87](episode_87_notes.md) | [🏠 Home](../README.md) | [EP89 ➡️](episode_89_notes.md)

# EP88: Thread-Safe Data Passing with FreeRTOS Queues (`xQueueSend`)

> Replace fragile shared globals with a real thread-safe FreeRTOS Queue passing structured `SensorSample` frames from Producer to Consumer.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP88_FreeRTOS_Queues/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Create a typed queue using `xQueueCreate(length, sizeof(Struct))`.
- Pass full structs atomically with `xQueueSend()` and `xQueueReceive()`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP88_FreeRTOS_Queues/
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

struct SensorSample {
    uint32_t ms;
    float value;
};

QueueHandle_t q;
uint32_t dropped = 0;
uint32_t received = 0;

void producerTask(void* param) {
    for (;;) {
        SensorSample s = { millis(), (float)(esp_random() % 1000) / 10.0f };
        if (xQueueSend(q, &s, 0) != pdTRUE) dropped++;
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    q = xQueueCreate(16, sizeof(SensorSample));
    xTaskCreatePinnedToCore(producerTask, "Producer", 3072, nullptr, 1, nullptr, 1);
}

void loop() {
    M5.update();
    SensorSample s;
    bool got = false;
    while (xQueueReceive(q, &s, 0) == pdTRUE) {
        received++;
        got = true;
    }
    if (got) {
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(10, 12);
        M5.Display.println("FREERTOS THREAD-SAFE QUEUE");
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(10, 44);
        M5.Display.printf("Last: %.1f", s.value);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, 86);
        M5.Display.printf("Recv: %lu | Dropped: %lu", (unsigned long)received, (unsigned long)dropped);
        M5.Display.setCursor(10, 108);
        M5.Display.printf("Waiting in Q: %u", (unsigned)uxQueueMessagesWaiting(q));
    }
    vTaskDelay(pdMS_TO_TICKS(250));
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP88_FreeRTOS_Queues
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Queues copy struct bytes safely inside the RTOS kernel — zero race conditions even across dual CPU cores!
- Draining with `while (xQueueReceive(...))` empties any backlog cleanly when the UI wakes up.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Upgrade EP69 (BLE `onWrite`) to push incoming commands into a FreeRTOS `QueueHandle_t` instead of a global `String`."
- **Verify Against Real Hardware:** Confirm `Dropped: 0` steadily while `Recv` grows ~10 per second.
- **Interactive YouTube Challenge:** Slow `loop()` to `2000ms` briefly to watch `Dropped` count increment safely without crashing!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP89.

---

[⬅️ EP87](episode_87_notes.md) | [🏠 Home](../README.md) | [EP89 ➡️](episode_89_notes.md)
