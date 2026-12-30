[⬅️ EP78](episode_78_notes.md) | [🏠 Home](../README.md) | [EP80 ➡️](episode_80_notes.md)

# EP79: Over-The-Air (OTA) Firmware Updates on macOS (`ArduinoOTA`)

> Update your mounted wall StickS3 wirelessly over Wi-Fi from VS Code on Mac — using `min_spiffs.csv` dual-OTA partitions!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP79_ArduinoOTA_Mac/` |
| **Partition Table** | `min_spiffs.csv (OTA)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Switch partition table from `huge_app.csv` (single slot) to `min_spiffs.csv` (two OTA slots!).
- Flash firmware wirelessly via `upload_protocol = espota` in `platformio.ini`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP79_ArduinoOTA_Mac/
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
board_build.arduino.partitions = min_spiffs.csv
board_build.arduino.memory_type = qio_opi
monitor_speed = 115200
build_flags =
    -DESP32S3
    -DBOARD_HAS_PSRAM
    -mfix-esp32-psram-cache-issue
    -DARDUINO_USB_CDC_ON_BOOT=1
lib_deps =
    m5stack/M5Unified
; After first USB flash, uncomment below to push OTA:
; upload_protocol = espota
; upload_port = sticks3-ota.local
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFi.h>
#include <ArduinoOTA.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    while (WiFi.status() != WL_CONNECTED) delay(250);

    ArduinoOTA.setHostname("sticks3-ota");
    // In production, always set ArduinoOTA.setPassword("YOUR_STRONG_PASS");!
    ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
        int pct = (progress * 100) / total;
        M5.Display.fillRect(10, 86, 220, 18, TFT_BLACK);
        M5.Display.fillRect(10, 86, map(pct, 0, 100, 0, 220), 18, TFT_GREEN);
    });
    ArduinoOTA.begin();

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println("OTA READY v1.0");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 56);
    M5.Display.printf("IP: %s | sticks3-ota.local", WiFi.localIP().toString().c_str());
}

void loop() {
    M5.update();
    ArduinoOTA.handle();
    delay(5);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP79_ArduinoOTA_Mac
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- **Crucial catch:** `huge_app.csv` has **NO OTA slot**! Switching to `min_spiffs.csv` (or a custom 8MB OTA CSV) provides `app0` + `app1` so failed flashes never brick your board.
- Remember to include `ArduinoOTA.handle()` in every future firmware version you push wirelessly — otherwise you lock yourself out until you plug USB back in!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Create a custom 8MB ESP32-S3 PlatformIO partition table CSV giving two 3MB OTA app partitions plus 1.9MB LittleFS."
- **Verify Against Real Hardware:** Flash once via USB-C, uncomment `upload_protocol = espota`, change `v1.0` to `v1.1`, and upload wirelessly!
- **Interactive YouTube Challenge:** Add `ArduinoOTA.setPasswordHash(...)` from `include/secrets.h` so only you can flash over LAN.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP80.

---

[⬅️ EP78](episode_78_notes.md) | [🏠 Home](../README.md) | [EP80 ➡️](episode_80_notes.md)
