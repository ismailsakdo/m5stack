[⬅️ EP60](episode_60_notes.md) | [🏠 Home](../README.md) | [EP62 ➡️](episode_62_notes.md)

# EP61: Switching to `huge_app.csv` & Wi-Fi Fundamentals on ESP32-S3

> Upgrade `platformio.ini` to `huge_app.csv` for large Wi-Fi/BLE stacks, scan nearby 2.4GHz networks, and display signal strength (RSSI).

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP61_WiFi_Basics/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Explain why `huge_app.csv` gives ~3MB app partition instead of hitting 'Sketch too big'.
- Scan 2.4GHz Wi-Fi APs cleanly using `WiFi.scanNetworks()` (no 5GHz on ESP32-S3!).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP61_WiFi_Basics/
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

void doScan() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 7);
    M5.Display.println("2.4GHz WI-FI SCANNER  |  Scanning...");

    int n = WiFi.scanNetworks();
    M5.Display.fillRect(0, 22, 240, 113, TFT_BLACK);
    int show = min(n, 5);
    for (int i = 0; i < show; i++) {
        int y = 30 + i * 20;
        int rssi = WiFi.RSSI(i);
        uint16_t col = (rssi > -60) ? TFT_GREEN : (rssi > -75 ? TFT_YELLOW : TFT_ORANGE);
        M5.Display.setTextColor(col, TFT_BLACK);
        M5.Display.setCursor(8, y);
        M5.Display.printf("%4d dBm ", rssi);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        String ssid = WiFi.SSID(i);
        if (ssid.length() > 22) ssid = ssid.substring(0, 22);
        M5.Display.print(ssid);
    }
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(8, 120);
    M5.Display.printf("Found %d networks | BtnA: Rescan", n);
    WiFi.scanDelete();
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    doScan();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) doScan();
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP61_WiFi_Basics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- ESP32-S3 supports **2.4GHz Wi-Fi only** — if your router splits 5GHz and 2.4GHz SSIDs, always pick the 2.4GHz name!
- Calling `WiFi.scanDelete()` frees internal heap used to store scan results.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare `default_8MB.csv` vs `huge_app.csv` partition layouts. What trade-off happens if you want OTA updates later (`EP79`)?"
- **Verify Against Real Hardware:** Confirm nearby routers appear with realistic RSSI (`-40` very strong to `-90` very weak).
- **Interactive YouTube Challenge:** Display a small lock icon `[L]` beside secured networks (`WiFi.encryptionType(i) != WIFI_AUTH_OPEN`).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP62.

---

[⬅️ EP60](episode_60_notes.md) | [🏠 Home](../README.md) | [EP62 ➡️](episode_62_notes.md)
