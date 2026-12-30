[⬅️ EP72](episode_72_notes.md) | [🏠 Home](../README.md) | [EP74 ➡️](episode_74_notes.md)

# EP73: Subscribing to MQTT Command Topics (Remote Alerts & Controls)

> Turn your StickS3 into a remote desktop notifier by subscribing to an MQTT command topic (`alert`, `clear`, custom text).

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP73_MQTT_Subscribe/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Register `mqtt.setCallback()` and subscribe right after connecting.
- Trigger screen banners and speaker pings safely from remote MQTT publishes.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP73_MQTT_Subscribe/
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
const char* CMD_TOPIC = "drsyazwan/sticks3/cmd";

WiFiClient net;
PubSubClient mqtt(net);
String latestMsg = "Waiting for command...";
bool alertActive = false;

void onMessage(char* topic, byte* payload, unsigned int length) {
    String msg;
    for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
    latestMsg = msg;
    alertActive = msg.startsWith("ALERT");
    if (alertActive) M5.Speaker.tone(1000, 180);

    M5.Display.fillScreen(alertActive ? TFT_RED : TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, alertActive ? TFT_RED : TFT_BLACK);
    M5.Display.setCursor(10, 12);
    M5.Display.printf("TOPIC: %s", topic);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, alertActive ? TFT_RED : TFT_BLACK);
    M5.Display.setCursor(10, 46);
    M5.Display.println(latestMsg);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(60);

    WiFi.begin(SSID, PASS);
    mqtt.setServer("test.mosquitto.org", 1883);
    mqtt.setCallback(onMessage);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.println("Subscribing...");
}

void loop() {
    M5.update();
    if (WiFi.status() == WL_CONNECTED) {
        if (!mqtt.connected()) {
            String id = "StickS3Sub-" + String((uint32_t)ESP.getEfuseMac(), HEX);
            if (mqtt.connect(id.c_str())) mqtt.subscribe(CMD_TOPIC);
        }
        mqtt.loop();
    }
    if (M5.BtnA.wasPressed()) {
        alertActive = false;
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setCursor(10, 50);
        M5.Display.println("Cleared locally");
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP73_MQTT_Subscribe
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Always re-call `mqtt.subscribe(CMD_TOPIC)` every time `mqtt.connect()` reconnects (clean session resets old subscriptions!).
- Always verify incoming lengths before processing payloads in untrusted networks.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I prevent an unauthorized stranger from turning on my classroom alert on a public broker? List 3 security steps (auth, private broker, TLS)."
- **Verify Against Real Hardware:** Publish `ALERT: Meeting Now!` to `drsyazwan/sticks3/cmd` via MQTT Explorer and confirm red screen + chime!
- **Interactive YouTube Challenge:** Add JSON command support (`{"bright":80}`) using `ArduinoJson` v7.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP74.

---

[⬅️ EP72](episode_72_notes.md) | [🏠 Home](../README.md) | [EP74 ➡️](episode_74_notes.md)
