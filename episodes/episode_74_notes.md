[⬅️ EP73](episode_73_notes.md) | [🏠 Home](../README.md) | [EP75 ➡️](episode_75_notes.md)

# EP74: MQTT Last Will & Testament (LWT) & Offline Status

> Let the MQTT broker automatically notify dashboards the instant your StickS3 loses power or drops off Wi-Fi using LWT retained messages.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP74_MQTT_LWT_Buffer/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Configure `mqtt.connect(id, willTopic, qos, retain, willMsg)`.
- Understand why `retained = true` lets late-joining dashboards see real online/offline health.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP74_MQTT_LWT_Buffer/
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
const char* STATUS_TOPIC = "drsyazwan/sticks3/health";

WiFiClient net;
PubSubClient mqtt(net);

bool connectWithLWT() {
    String id = "StickS3LWT-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    // Broker publishes "offline" automatically if keep-alive fails!
    bool ok = mqtt.connect(id.c_str(), STATUS_TOPIC, 1, true, "offline");
    if (ok) {
        mqtt.publish(STATUS_TOPIC, "online", true); // Retained!
    }
    return ok;
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    mqtt.setServer("test.mosquitto.org", 1883);
    mqtt.setKeepAlive(15); // Detect ungraceful drop fast
}

void loop() {
    M5.update();
    if (WiFi.status() == WL_CONNECTED) {
        if (!mqtt.connected()) connectWithLWT();
        mqtt.loop();
    }
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(mqtt.connected() ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.setCursor(10, 22);
    M5.Display.println(mqtt.connected() ? "LWT ARMED: ONLINE" : "DISCONNECTED");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 68);
    M5.Display.println("Unplug USB-C -> broker sends 'offline'");
    M5.Display.setCursor(10, 88);
    M5.Display.println("KeepAlive: 15s (retained=true)");
    delay(400);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP74_MQTT_LWT_Buffer
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Even when someone yanks the battery or USB cable with zero graceful shutdown, the broker publishes `offline` once `1.5 × keepAlive` seconds pass.
- Setting `retained = true` ensures newly opened phone dashboards see the latest node status immediately.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I buffer 20 unsent telemetry structs inside a RAM ring buffer (EP84) while Wi-Fi is down and flush them cleanly once MQTT reconnects?"
- **Verify Against Real Hardware:** Observe `online` in MQTT Explorer, unplug USB-C, wait ~23 seconds, and watch it flip cleanly to `offline`!
- **Interactive YouTube Challenge:** Also publish `uptime_s` on graceful reboot before calling `ESP.restart()`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP75.

---

[⬅️ EP73](episode_73_notes.md) | [🏠 Home](../README.md) | [EP75 ➡️](episode_75_notes.md)
