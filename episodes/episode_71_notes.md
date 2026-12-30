[⬅️ EP70](episode_70_notes.md) | [🏠 Home](../README.md) | [EP72 ➡️](episode_72_notes.md)

# EP71: MQTT Fundamentals – Topics, Brokers & First Connection

> Understand Publish/Subscribe architecture, design a clean topic tree (`sticks3/<id>/telemetry`), and connect safely to an MQTT broker.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP71_MQTT_Fundamentals/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Explain Broker, Publisher, Subscriber, Topic wildcards (`+`, `#`), and QoS 0/1.
- Connect to a local Mosquitto broker or public sandbox broker cleanly.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP71_MQTT_Fundamentals/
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

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "test.mosquitto.org"; // Public demo only! Never send private data!
const int   MQTT_PORT = 1883;

WiFiClient net;
PubSubClient mqtt(net);
uint32_t lastPub = 0;

void reconnectMqtt() {
    String clientId = "StickS3-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqtt.connect(clientId.c_str())) {
        mqtt.publish("drsyazwan/sticks3/status", "online");
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(250);
    mqtt.setServer(MQTT_HOST, MQTT_PORT);
}

void loop() {
    M5.update();
    if (WiFi.status() == WL_CONNECTED) {
        if (!mqtt.connected()) reconnectMqtt();
        mqtt.loop();
    }

    if (mqtt.connected() && millis() - lastPub >= 5000) {
        lastPub = millis();
        String msg = String(M5.Power.getBatteryLevel());
        mqtt.publish("drsyazwan/sticks3/battery", msg.c_str());
    }

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(mqtt.connected() ? TFT_GREEN : TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(10, 22);
    M5.Display.println(mqtt.connected() ? "MQTT: CONNECTED" : "MQTT: OFFLINE");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 66);
    M5.Display.printf("Broker: %s:%d", MQTT_HOST, MQTT_PORT);
    M5.Display.setCursor(10, 88);
    M5.Display.println("Topic: drsyazwan/sticks3/battery");
    delay(250);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP71_MQTT_Fundamentals
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `mqtt.loop()` must run regularly to handle keep-alive pings (`PINGREQ`/`PINGRESP`) and incoming messages.
- Public test brokers (`test.mosquitto.org`) are world-readable — use TLS (`8883`) + auth for real deployments!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Design a clean hierarchical MQTT topic scheme for 10 classrooms each having 1 StickS3 monitoring temperature, sound, and status."
- **Verify Against Real Hardware:** Watch your topic live using **MQTT Explorer** on macOS.
- **Interactive YouTube Challenge:** Append the last 4 hex digits of `ESP.getEfuseMac()` to your topic so two students don't overwrite each other!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP72.

---

[⬅️ EP70](episode_70_notes.md) | [🏠 Home](../README.md) | [EP72 ➡️](episode_72_notes.md)
