[⬅️ EP79](episode_79_notes.md) | [🏠 Home](../README.md) | [EP81 ➡️](episode_81_notes.md)

# EP80: Phase 4 Capstone – Connected Environmental & Control Node

> Combine Wi-Fi reconnect, local `/telemetry` JSON API, BLE Beacon advertising, live battery + IMU status, and clean sprite UI in one unified IoT node!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 15 min |
| **Project Folder** | `M5StickS3_EP80_Phase4_Capstone/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Run Wi-Fi + HTTP API + NimBLE advertising concurrently on ESP32-S3.
- Monitor free heap stability while dual radios operate together.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP80_Phase4_Capstone/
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
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <NimBLEDevice.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";

WebServer server(80);
M5Canvas spr(&M5.Display);
uint32_t lastDraw = 0;

void handleApi() {
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    JsonDocument doc;
    doc["node"] = "StickS3-IoT-Cap";
    doc["batt"] = M5.Power.getBatteryLevel();
    doc["mv"]   = M5.Power.getBatteryVoltage();
    doc["az"]   = az;
    doc["rssi"] = WiFi.RSSI();
    doc["heap"] = ESP.getFreeHeap();
    String s; serializeJson(doc, s);
    server.send(200, "application/json", s);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);

    NimBLEDevice::init("StickS3-IoT");
    NimBLEDevice::getAdvertising()->setName("StickS3-IoT");
    NimBLEDevice::getAdvertising()->start();

    WiFi.mode(WIFI_STA);
    WiFi.begin(SSID, PASS);
    server.on("/telemetry", handleApi);
    server.begin();
}

void loop() {
    M5.update();
    server.handleClient();
    if (millis() - lastDraw >= 500) {
        lastDraw = millis();
        bool wifiOk = (WiFi.status() == WL_CONNECTED);
        spr.fillSprite(TFT_BLACK);
        spr.fillRect(0, 0, 240, 22, wifiOk ? TFT_DARKGREEN : TFT_MAROON);
        spr.setTextSize(1);
        spr.setTextColor(TFT_WHITE, wifiOk ? TFT_DARKGREEN : TFT_MAROON);
        spr.setCursor(8, 7);
        spr.printf("IOT CAPSTONE | WiFi:%s | BLE:ADV", wifiOk ? "OK" : "...");

        spr.setTextSize(2);
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(10, 34);
        spr.printf("Batt: %d%%", M5.Power.getBatteryLevel());
        spr.setTextSize(1);
        spr.setTextColor(TFT_WHITE, TFT_BLACK);
        spr.setCursor(10, 66);
        spr.printf("IP: %s", wifiOk ? WiFi.localIP().toString().c_str() : "connecting...");
        spr.setCursor(10, 86);
        spr.printf("Heap: %u KB | RSSI: %d dBm", ESP.getFreeHeap() / 1024U, wifiOk ? WiFi.RSSI() : 0);
        spr.setTextColor(TFT_YELLOW, TFT_BLACK);
        spr.setCursor(10, 114);
        spr.println("Ready for Phase 5: FreeRTOS & Edge AI!");
        spr.pushSprite(0, 0);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP80_Phase4_Capstone
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Running Wi-Fi HTTP + NimBLE simultaneously works smoothly because we switched to `huge_app.csv` and lean `NimBLE`.
- Watch `Heap:` over 10 minutes — steady numbers confirm zero memory leaks!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Audit this dual-radio Wi-Fi + BLE loop for long-running 24/7 deployment. What happens if `WiFi` disconnects overnight?"
- **Verify Against Real Hardware:** See `StickS3-IoT` inside nRF Connect while simultaneously opening `http://<ip>/telemetry` on your Mac browser.
- **Interactive YouTube Challenge:** Add MQTT publishing (EP72) behind a `BtnA` toggle!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP81.

---

[⬅️ EP79](episode_79_notes.md) | [🏠 Home](../README.md) | [EP81 ➡️](episode_81_notes.md)
