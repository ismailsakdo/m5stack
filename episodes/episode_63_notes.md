[⬅️ EP62](episode_62_notes.md) | [🏠 Home](../README.md) | [EP64 ➡️](episode_64_notes.md)

# EP63: Wi-Fi Auto-Reconnect & Exponential Backoff Logic

> Keep your IoT node alive across router reboots without hammering Wi-Fi or draining the battery with non-blocking exponential backoff.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP63_WiFi_AutoReconnect/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Replace blocking `while (WiFi.status() != WL_CONNECTED)` loops inside `loop()`.
- Double retry intervals (`2s -> 4s -> 8s -> ... -> 60s max`) when offline.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP63_WiFi_AutoReconnect/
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
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFi.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";

uint32_t retryIntervalMs = 2000;
uint32_t lastAttemptMs = 0;
uint32_t drops = 0;
bool wasConnected = false;

void render() {
    bool ok = (WiFi.status() == WL_CONNECTED);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(ok ? TFT_GREEN : TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println(ok ? "ONLINE" : "RECONNECTING...");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 58);
    M5.Display.printf("Drops: %lu | Next Backoff: %lus", (unsigned long)drops, (unsigned long)(retryIntervalMs / 1000));
    M5.Display.setCursor(10, 80);
    M5.Display.printf("IP: %s", ok ? WiFi.localIP().toString().c_str() : "none");
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 110);
    M5.Display.println("BtnA: Force Immediate Retry");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.mode(WIFI_STA);
    WiFi.begin(SSID, PASS);
    lastAttemptMs = millis();
    render();
}

void loop() {
    M5.update();
    bool ok = (WiFi.status() == WL_CONNECTED);

    if (ok && !wasConnected) {
        wasConnected = true;
        retryIntervalMs = 2000; // Reset backoff once connected
        render();
    } else if (!ok && wasConnected) {
        wasConnected = false;
        drops++;
        render();
    }

    if (!ok && (M5.BtnA.wasPressed() || millis() - lastAttemptMs >= retryIntervalMs)) {
        lastAttemptMs = millis();
        WiFi.reconnect();
        retryIntervalMs = min((uint32_t)60000, retryIntervalMs * 2);
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP63_WiFi_AutoReconnect
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Exponential backoff avoids flooding an overloaded router or draining battery in an elevator/dead zone.
- Resetting `retryIntervalMs = 2000` on reconnect ensures future dropouts recover quickly.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does adding a tiny random 'jitter' (e.g., `+ random(0, 1000)`) prevent 50 IoT sensors from slamming a router at the exact same millisecond after a power outage?"
- **Verify Against Real Hardware:** Enter a wrong SSID first to observe backoff stepping `2s -> 4s -> 8s -> 16s`, then test valid credentials.
- **Interactive YouTube Challenge:** Add a visual heartbeat counter that ticks smoothly even while Wi-Fi is offline!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP64.

---

[⬅️ EP62](episode_62_notes.md) | [🏠 Home](../README.md) | [EP64 ➡️](episode_64_notes.md)
