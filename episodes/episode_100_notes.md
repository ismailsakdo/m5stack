[⬅️ EP99](episode_99_notes.md) | [🏠 Home](../README.md) | 🏁 Series Complete!

# EP100: Final Capstone – Autonomous Edge-AI Multi-Sensor Companion

> The grand finale of our 100-episode journey! Combine POST self-test, FreeRTOS queue, Mutex-protected UI, IMU + Audio fusion, bare-metal anomaly score, Watchdog, NimBLE Beacon, and QR code docs into one cohesive flagship firmware!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐⭐ Capstone |
| **Est. Video Length** | 15–20 min |
| **Project Folder** | `M5StickS3_EP100_Final_Capstone/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Unify Phase 1 (UI/Buttons/Power), Phase 2 (Mic/IMU), Phase 3 (Ext 5V control), Phase 4 (BLE Beacon), and Phase 5 (FreeRTOS/Queue/TinyML/WDT).
- Demonstrate production-grade, transparent, Ethical AI-assisted ESP32-S3 engineering!

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP100_Final_Capstone/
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
board_build.arduino.partitions = huge_app.csv
board_build.arduino.memory_type = qio_opi
monitor_speed = 115200
build_flags =
    -DESP32S3
    -DBOARD_HAS_PSRAM
    -mfix-esp32-psram-cache-issue
    -DARDUINO_USB_CDC_ON_BOOT=1
lib_deps =
    m5stack/M5Unified
    bblanchon/ArduinoJson@^7.2.0
    h2zero/NimBLE-Arduino@^1.4.2
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <NimBLEDevice.h>
#include <esp_task_wdt.h>
#include <math.h>

#define FW_VER "v1.0.0-EP100"

struct FusionFrame {
    float vibScore;
    float sndScore;
    float fused;
    bool alert;
};

QueueHandle_t frameQ;
SemaphoreHandle_t i2cMux;
M5Canvas spr(&M5.Display);
int16_t micBuf[256];
int page = 0; // 0=Live AI, 1=Sys/BLE, 2=QR Repo
uint32_t alertTotal = 0;

// Transparent bare-metal logistic fusion score
float bareMetalScore(float v, float s) {
    float z = 3.2f * v + 2.8f * s - 2.6f;
    return 1.0f / (1.0f + expf(-z));
}

void edgeTask(void* param) {
    for (;;) {
        float ax = 0, ay = 0, az = 1;
        if (xSemaphoreTake(i2cMux, pdMS_TO_TICKS(50)) == pdTRUE) {
            M5.Imu.update();
            M5.Imu.getAccel(&ax, &ay, &az);
            xSemaphoreGive(i2cMux);
        }
        float vib = constrain((fabsf(sqrtf(ax*ax + ay*ay + az*az) - 1.0f)) / 0.8f, 0.0f, 1.0f);

        float snd = 0.0f;
        if (M5.Mic.record(micBuf, 256, 16000)) {
            double sq = 0;
            for (int i = 0; i < 256; i++) sq += (double)micBuf[i] * micBuf[i];
            float rms = sqrt(sq / 256.0);
            float dbfs = (rms > 1) ? 20.0f * log10f(rms / 32768.0f) : -70.0f;
            snd = constrain((dbfs + 55.0f) / 45.0f, 0.0f, 1.0f);
        }

        float prob = bareMetalScore(vib, snd);
        FusionFrame f = {vib, snd, prob, prob > 0.70f};
        xQueueOverwrite(frameQ, &f);
        vTaskDelay(pdMS_TO_TICKS(80));
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    M5.Speaker.end();
    M5.Mic.begin();

    // Start BLE presence beacon
    NimBLEDevice::init("StickS3-EP100");
    NimBLEDevice::getAdvertising()->setName("StickS3-EP100");
    NimBLEDevice::getAdvertising()->start();

    i2cMux = xSemaphoreCreateMutex();
    frameQ = xQueueCreate(1, sizeof(FusionFrame)); // Mailbox queue
    xTaskCreatePinnedToCore(edgeTask, "EdgeAI", 4096, nullptr, 1, nullptr, 1);

    esp_task_wdt_init(6, true);
    esp_task_wdt_add(NULL);
    Serial.printf("Booted %s | FreeHeap=%u\n", FW_VER, ESP.getFreeHeap());
}

void loop() {
    M5.update();
    esp_task_wdt_reset();

    if (M5.BtnB.wasPressed()) page = (page + 1) % 3;
    if (M5.BtnA.wasPressed() && page == 0) alertTotal = 0;

    static FusionFrame cur = {0, 0, 0, false};
    FusionFrame rx;
    if (xQueueReceive(frameQ, &rx, 0) == pdTRUE) {
        if (rx.alert && !cur.alert) alertTotal++;
        cur = rx;
    }

    if (page == 2) {
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.fillRect(10, 10, 115, 115, TFT_WHITE);
        M5.Display.qrcode("https://github.com/ismailsakdo/m5stack", 14, 14, 107);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(134, 34); M5.Display.println("CONGRATS!");
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(134, 54); M5.Display.println("100 / 100");
        M5.Display.setCursor(134, 72); M5.Display.println("Episodes Done!");
        M5.Display.setCursor(134, 104); M5.Display.println("B: Back Home");
        vTaskDelay(pdMS_TO_TICKS(150));
        return;
    }

    spr.fillSprite(cur.alert ? TFT_MAROON : TFT_BLACK);
    spr.fillRect(0, 0, 240, 22, cur.alert ? TFT_RED : TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, cur.alert ? TFT_RED : TFT_NAVY);
    spr.setCursor(8, 7);
    spr.printf("EP100 CAPSTONE | %d%% | B:Page", M5.Power.getBatteryLevel());

    if (page == 0) {
        auto bar = [&](int y, const char* lbl, float v, uint16_t col) {
            spr.setTextColor(TFT_WHITE, cur.alert ? TFT_MAROON : TFT_BLACK);
            spr.setCursor(10, y + 3); spr.print(lbl);
            spr.drawRect(58, y, 170, 15, TFT_DARKGREY);
            spr.fillRect(60, y + 2, (int)(v * 166), 11, col);
        };
        bar(32, "VIB ", cur.vibScore, TFT_ORANGE);
        bar(54, "SND ", cur.sndScore, TFT_CYAN);
        bar(76, "AI  ", cur.fused, cur.alert ? TFT_RED : TFT_GREEN);
        spr.setCursor(10, 104);
        spr.printf("P(Event)=%.2f | Alerts:%lu | A:Clr", cur.fused, (unsigned long)alertTotal);
    } else {
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(10, 32); spr.printf("FW: %s", FW_VER);
        spr.setTextColor(TFT_GREEN, TFT_BLACK);
        spr.setCursor(10, 52); spr.printf("BLE: Adv 'StickS3-EP100'");
        spr.setTextColor(TFT_WHITE, TFT_BLACK);
        spr.setCursor(10, 72); spr.printf("Heap : %u KB (Min %u KB)", ESP.getFreeHeap()/1024U, ESP.getMinFreeHeap()/1024U);
        spr.setCursor(10, 92); spr.printf("PSRAM: %u KB", ESP.getFreePsram()/1024U);
        spr.setCursor(10, 112); spr.println("WDT: 6s | FreeRTOS: Queue+Mutex");
    }
    spr.pushSprite(0, 0);
    vTaskDelay(pdMS_TO_TICKS(60));
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP100_Final_Capstone
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `xQueueOverwrite()` on a size-1 mailbox queue always delivers the very latest AI score cleanly with zero stale backlog!
- You've progressed from a single `Hello AI` screen print in EP01 to a dual-core, mutex-safe, watchdog-guarded, BLE-advertising, bare-metal Edge-AI device in EP100!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How would you extend this EP100 Capstone by adding Wi-Fi MQTT telemetry (EP72) and OTA updates (EP79) safely without exceeding internal heap?"
- **Verify Against Real Hardware:** Cycle all 3 pages (`Live AI`, `Sys/BLE`, `QR`), confirm `StickS3-EP100` appears in nRF Connect, and trigger an alert by clapping while tapping the desk!
- **Interactive YouTube Challenge:** Fork this repo, train your own `weights.h` in Python, build your capstone remix, and tag your release `v1.0.0`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease your viewer remixes!.

---

[⬅️ EP99](episode_99_notes.md) | [🏠 Home](../README.md) | 🏁 Series Complete!
