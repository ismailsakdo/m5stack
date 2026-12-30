[⬅️ EP63](episode_63_notes.md) | [🏠 Home](../README.md) | [EP65 ➡️](episode_65_notes.md)

# EP64: Captive Portal Setup with `WiFiManager` (`StickS3-Setup`)

> Eliminate hard-coded Wi-Fi credentials forever by broadcasting a `StickS3-Setup` hotspot portal so any phone can configure Wi-Fi in seconds.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP64_WiFiManager_Portal/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Use `tzapu/WiFiManager` to launch a non-brickable setup hotspot with timeout.
- Pair the portal screen with a scannable hint and hold-button factory reset.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP64_WiFiManager_Portal/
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
    tzapu/WiFiManager@^2.0.17
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFiManager.h>

WiFiManager wm;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 14);
    M5.Display.println("Starting WiFiManager...");
    M5.Display.setCursor(10, 34);
    M5.Display.println("AP: StickS3-Setup (192.168.4.1)");

    wm.setConfigPortalTimeout(180); // 3 min safety timeout
    bool ok = wm.autoConnect("StickS3-Setup");

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(ok ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.setCursor(10, 26);
    M5.Display.println(ok ? "Wi-Fi Ready!" : "Portal Timeout");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 68);
    M5.Display.printf("IP: %s", ok ? WiFi.localIP().toString().c_str() : "Offline");
    M5.Display.setCursor(10, 108);
    M5.Display.println("Hold BtnA (2s): Reset Saved Wi-Fi");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasHold()) {
        wm.resetSettings();
        M5.Display.fillScreen(TFT_ORANGE);
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_BLACK, TFT_ORANGE);
        M5.Display.setCursor(10, 50);
        M5.Display.println("Cleared! Rebooting");
        delay(1000);
        ESP.restart();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP64_WiFiManager_Portal
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Saved Wi-Fi credentials persist safely in ESP32 NVS automatically — next boot connects instantly without launching `StickS3-Setup`.
- Setting `setConfigPortalTimeout(180)` prevents an orphaned device from hanging forever after a power blip.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I add a password to the `StickS3-Setup` captive portal AP and display a `WIFI:T:WPA;S:StickS3-Setup;P:...;;` QR code on screen (EP18)?"
- **Verify Against Real Hardware:** Connect your phone to `StickS3-Setup`, choose your 2.4GHz network, save, and verify auto-connect after unplugging/replugging.
- **Interactive YouTube Challenge:** Display a QR code pointing to `http://192.168.4.1` while the portal is active!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP65.

---

[⬅️ EP63](episode_63_notes.md) | [🏠 Home](../README.md) | [EP65 ➡️](episode_65_notes.md)
