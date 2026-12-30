[⬅️ EP71](episode_71_notes.md) | [🏠 Home](../README.md) | [EP73 ➡️](episode_73_notes.md)

# EP72: Publishing Structured JSON Telemetry (`ArduinoJson` v7 + `PubSubClient`)

> Bundle battery, heap, IMU magnitude, and uptime into one crisp JSON payload using `ArduinoJson` v7 and publish cleanly over MQTT.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP72_MQTT_JSON_ArduinoJson/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Build structured JSON with `JsonDocument` (ArduinoJson v7 API — no deprecated `StaticJsonDocument`!).
- Serialize directly into a fixed `char` buffer safely.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP72_MQTT_JSON_ArduinoJson/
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
    knolleary/PubSubClient@^2.8
    bblanchon/ArduinoJson@^7.2.0
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "test.mosquitto.org";

WiFiClient net;
PubSubClient mqtt(net);
uint32_t lastPub = 0;

void publishTelemetry() {
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    JsonDocument doc;
    doc["device"] = "StickS3";
    doc["batt"]   = M5.Power.getBatteryLevel();
    doc["mv"]     = M5.Power.getBatteryVoltage();
    doc["imu_g"]  = roundf(sqrtf(ax*ax + ay*ay + az*az) * 100.0f) / 100.0f;
    doc["heap"]   = ESP.getFreeHeap();
    doc["up_s"]   = millis() / 1000UL;

    char buf[192];
    size_t len = serializeJson(doc, buf, sizeof(buf));
    if (mqtt.connected()) mqtt.publish("drsyazwan/sticks3/telemetry", buf, len);

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(8, 10);
    M5.Display.printf("PUB (%u B) | MQTT:%s", (unsigned)len, mqtt.connected() ? "OK" : "OFF");
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(8, 34);
    M5.Display.println(buf);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    mqtt.setServer(MQTT_HOST, 1883);
    mqtt.setBufferSize(512);
    publishTelemetry();
}

void loop() {
    M5.update();
    if (WiFi.status() == WL_CONNECTED) {
        if (!mqtt.connected()) {
            String id = "StickS3-" + String((uint32_t)ESP.getEfuseMac(), HEX);
            mqtt.connect(id.c_str());
        }
        mqtt.loop();
    }
    if (millis() - lastPub >= 3000 || M5.BtnA.wasPressed()) {
        lastPub = millis();
        publishTelemetry();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP72_MQTT_JSON_ArduinoJson
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Notice `mqtt.setBufferSize(512)`! By default `PubSubClient` silently drops any packet larger than 256 bytes (including topic headers!).
- ArduinoJson v7 unified `StaticJsonDocument` and `DynamicJsonDocument` into one clean `JsonDocument`.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does `PubSubClient::publish()` return `false` when my JSON string hits 240 bytes even though `buf` fits? Explain `MQTT_MAX_PACKET_SIZE`."
- **Verify Against Real Hardware:** Verify live JSON renders cleanly inside MQTT Explorer with zero truncated braces.
- **Interactive YouTube Challenge:** Parse the same JSON string back in Python using `paho-mqtt` and log rows to CSV!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP73.

---

[⬅️ EP71](episode_71_notes.md) | [🏠 Home](../README.md) | [EP73 ➡️](episode_73_notes.md)
