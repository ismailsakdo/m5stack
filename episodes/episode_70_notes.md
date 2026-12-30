[⬅️ EP69](episode_69_notes.md) | [🏠 Home](../README.md) | [EP71 ➡️](episode_71_notes.md)

# EP70: ESP-NOW Basics – Ultra-Fast Peer-to-Peer Without a Router

> Send tiny telemetry structs instantaneously (< 5ms latency) directly between two ESP32/StickS3 boards with **zero Wi-Fi router needed**!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP70_ESP_NOW_Basics/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Pack structured data inside a fixed-size C++ `struct` (< 250 bytes).
- Broadcast or unicast packets using ESP-NOW (`espressif32@6.12.0` v2.x callback signature!).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP70_ESP_NOW_Basics/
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
#include <esp_now.h>

typedef struct {
    uint32_t seq;
    int16_t batt;
    float az;
} TelemetryPacket;

uint8_t broadcastMac[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint32_t txSeq = 0;
volatile bool gotRx = false;
TelemetryPacket lastRx;

// Arduino-ESP32 v2.x callback signature (matches espressif32@6.12.0)
void onRecv(const uint8_t* mac, const uint8_t* data, int len) {
    if (len == sizeof(TelemetryPacket)) {
        memcpy((void*)&lastRx, data, sizeof(TelemetryPacket));
        gotRx = true;
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    if (esp_now_init() != ESP_OK) {
        M5.Display.println("ESP-NOW Init Fail!");
        return;
    }
    esp_now_register_recv_cb(onRecv);

    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, broadcastMac, 6);
    peer.channel = 0;
    peer.encrypt = false;
    esp_now_add_peer(&peer);

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 10);
    M5.Display.printf("MAC: %s", WiFi.macAddress().c_str());
    M5.Display.setCursor(10, 32);
    M5.Display.println("BtnA: Broadcast ESP-NOW Packet");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        TelemetryPacket pkt = {++txSeq, (int16_t)M5.Power.getBatteryLevel(), az};
        esp_now_send(broadcastMac, (uint8_t*)&pkt, sizeof(pkt));
        M5.Display.fillRect(10, 56, 220, 22, TFT_BLACK);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(10, 60);
        M5.Display.printf("TX #%lu  Batt:%d%%  az:%.2f", (unsigned long)pkt.seq, pkt.batt, pkt.az);
    }
    if (gotRx) {
        gotRx = false;
        M5.Display.fillRect(10, 88, 220, 26, TFT_BLACK);
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(10, 92);
        M5.Display.printf("RX #%lu  Batt:%d%%  az:%.2f", (unsigned long)lastRx.seq, lastRx.batt, lastRx.az);
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP70_ESP_NOW_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- ESP-NOW skips TCP/IP and DHCP handshakes — great for remote sensors, wireless scoreboards, or emergency field relays!
- IMPORTANT: Arduino-ESP32 v3.x changed `onRecv` first parameter to `const esp_now_recv_info*`. Because we pinned `espressif32@6.12.0`, our `const uint8_t* mac` signature compiles cleanly!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does AI-generated ESP-NOW code fail to compile half the time? Explain the v2.x vs v3.x `esp_now_register_recv_cb` breaking change."
- **Verify Against Real Hardware:** Flash the exact same sketch onto any two ESP32 boards — pressing `BtnA` on one updates `RX #` instantaneously on the other!
- **Interactive YouTube Challenge:** Switch from broadcast MAC (`FF:FF...`) to a peer's unicast MAC address with encryption.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP71.

---

[⬅️ EP69](episode_69_notes.md) | [🏠 Home](../README.md) | [EP71 ➡️](episode_71_notes.md)
