[⬅️ EP75](episode_75_notes.md) | [🏠 Home](../README.md) | [EP77 ➡️](episode_77_notes.md)

# EP76: Hosting a Lean Local Web Server (`/telemetry` JSON API)

> Expose a crisp local HTTP JSON endpoint (`http://<ip>/telemetry`) directly from your StickS3 with zero cloud dependencies.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP76_Local_WebServer_API/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Use built-in `WebServer.h` on port `80`.
- Serve live `application/json` data using `ArduinoJson` v7.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP76_Local_WebServer_API/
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
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";

WebServer server(80);
uint32_t reqCount = 0;

void handleTelemetry() {
    reqCount++;
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    JsonDocument doc;
    doc["device"] = "M5Stack-StickS3";
    doc["batt"]   = M5.Power.getBatteryLevel();
    doc["mv"]     = M5.Power.getBatteryVoltage();
    doc["az"]     = az;
    doc["heap"]   = ESP.getFreeHeap();
    doc["hits"]   = reqCount;
    String out;
    serializeJson(doc, out);
    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", out);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(250);

    server.on("/telemetry", HTTP_GET, handleTelemetry);
    server.on("/", HTTP_GET, []() {
        server.send(200, "text/plain", "StickS3 Ready! Try GET /telemetry");
    });
    server.begin();

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 20);
    M5.Display.println("LOCAL JSON API SERVER");
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 48);
    M5.Display.printf("http://%s/telemetry", WiFi.localIP().toString().c_str());
}

void loop() {
    M5.update();
    server.handleClient();
    delay(2);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP76_Local_WebServer_API
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `Access-Control-Allow-Origin: *` allows local browser dashboards (or Streamlit/React apps) to fetch `/telemetry` cleanly.
- Calling `server.handleClient()` frequently guarantees snappy sub-20ms API responses.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How do I test `http://<ip>/telemetry` from macOS Terminal using `curl` and pretty-print it with `python3 -m json.tool`?"
- **Verify Against Real Hardware:** Open `http://<stick-ip>/telemetry` in Safari/Chrome on your Mac or phone on the same Wi-Fi network.
- **Interactive YouTube Challenge:** Render a scannable QR code (EP18) right on the screen pointing straight to `http://<ip>/telemetry`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP77.

---

[⬅️ EP75](episode_75_notes.md) | [🏠 Home](../README.md) | [EP77 ➡️](episode_77_notes.md)
