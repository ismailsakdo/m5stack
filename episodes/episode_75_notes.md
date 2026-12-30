[⬅️ EP74](episode_74_notes.md) | [🏠 Home](../README.md) | [EP76 ➡️](episode_76_notes.md)

# EP75: Sending Telemetry to a Cloud Webhook / Google Apps Script

> POST JSON sensor telemetry securely over HTTPS (`WiFiClientSecure` + `HTTPClient`) straight into a free Google Sheet via Apps Script!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP75_Webhook_GoogleSheets/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Handle Google Apps Script 302 redirects cleanly (`HTTPC_STRICT_FOLLOW_REDIRECTS`).
- Keep endpoint URLs out of public GitHub commits.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP75_Webhook_GoogleSheets/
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
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";
const char* WEBHOOK_URL = "https://script.google.com/macros/s/YOUR_DEPLOY_ID/exec";

int lastCode = 0;

void sendRow() {
    if (WiFi.status() != WL_CONNECTED) return;
    WiFiClientSecure client;
    client.setInsecure(); // Workshop demo only! Pin root CA in production!

    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(client, WEBHOOK_URL);
    http.addHeader("Content-Type", "application/json");

    JsonDocument doc;
    doc["batt"] = M5.Power.getBatteryLevel();
    doc["mv"]   = M5.Power.getBatteryVoltage();
    doc["up_s"] = millis() / 1000UL;
    String body;
    serializeJson(doc, body);

    lastCode = http.POST(body);
    http.end();
}

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor((lastCode >= 200 && lastCode < 400) ? TFT_GREEN : TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 22);
    M5.Display.printf("HTTP Code: %d", lastCode);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 66);
    M5.Display.println("BtnA: POST Telemetry Row to Sheet");
    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(10, 102);
    M5.Display.println("Reminder: Use Root CA cert for prod!");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        sendRow();
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP75_Webhook_GoogleSheets
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Google Apps Script returns HTTP `302` redirecting to `script.googleusercontent.com` — without `HTTPC_STRICT_FOLLOW_REDIRECTS`, ESP32 fails to complete the request.
- Ethical Security Note: `setInsecure()` skips TLS cert verification for quick classroom demos — replace with `client.setCACert(ROOT_CA)` for real deployments!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Write a 12-line Google Apps Script `doPost(e)` function that appends timestamp, `batt`, `mv`, and `up_s` into a Google Sheet tab named `Logs`."
- **Verify Against Real Hardware:** Replace `WEBHOOK_URL` with your deployed Apps Script URL and verify a new row appears after pressing `BtnA`.
- **Interactive YouTube Challenge:** Switch to batch-logging every 60 seconds so you stay well inside Google Apps Script daily quotas!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP76.

---

[⬅️ EP74](episode_74_notes.md) | [🏠 Home](../README.md) | [EP76 ➡️](episode_76_notes.md)
