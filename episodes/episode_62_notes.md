[⬅️ EP61](episode_61_notes.md) | [🏠 Home](../README.md) | [EP63 ➡️](episode_63_notes.md)

# EP62: Safe Wi-Fi Credentials Management (`secrets.h` & `.gitignore`)

> Never leak home Wi-Fi passwords or API keys onto YouTube or GitHub! Separate credentials cleanly into `include/secrets.h` ignored by Git.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP62_Secrets_Gitignore/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Create `include/secrets.example.h` (committed) and `include/secrets.h` (gitignored).
- Connect cleanly to Wi-Fi and display the assigned IPv4 address on screen.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP62_Secrets_Gitignore/
├── platformio.ini
├── include/secrets.example.h
├── .gitignore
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

#### `include/secrets.example.h`
```cpp
#pragma once
// Copy this file to include/secrets.h and fill in your local credentials.
// NEVER commit include/secrets.h to GitHub!
#define WIFI_SSID "YOUR_24GHZ_WIFI_NAME"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
```

#### `.gitignore`
```gitignore
.pio/
include/secrets.h
.DS_Store
```

```cpp
#include <M5Unified.h>
#include <WiFi.h>

// Copy include/secrets.example.h -> include/secrets.h before flashing!
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets.example.h"
#endif

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 14);
    M5.Display.println("Connecting to 2.4GHz Wi-Fi...");
    M5.Display.setCursor(10, 32);
    M5.Display.printf("SSID: %s", WIFI_SSID); // Safe to show SSID, NEVER print password!

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);

    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 12000) {
        M5.Display.print(".");
        delay(400);
    }

    M5.Display.fillRect(0, 56, 240, 74, TFT_BLACK);
    if (WiFi.status() == WL_CONNECTED) {
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(10, 62);
        M5.Display.println("CONNECTED!");
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, 96);
        M5.Display.printf("IP: %s | RSSI: %d dBm", WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_RED, TFT_BLACK);
        M5.Display.setCursor(10, 62);
        M5.Display.println("Connect Failed");
        M5.Display.setTextSize(1);
        M5.Display.setCursor(10, 96);
        M5.Display.println("Check include/secrets.h");
    }
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP62_Secrets_Gitignore
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `__has_include("secrets.h")` guarantees fresh clones still compile using the safe example file without leaking real secrets.
- Ethical AI rule: **never paste real Wi-Fi passwords, bearer tokens, or private API keys into AI chats**.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Check this `.gitignore` snippet for a PlatformIO project on macOS. What files should NEVER be pushed to a public GitHub repo?"
- **Verify Against Real Hardware:** Run `git status` in VS Code Terminal on Mac and confirm `include/secrets.h` does **NOT** appear as an untracked file.
- **Interactive YouTube Challenge:** Also display the ESP32-S3 MAC address (`WiFi.macAddress()`) on the bottom line.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP63.

---

[⬅️ EP61](episode_61_notes.md) | [🏠 Home](../README.md) | [EP63 ➡️](episode_63_notes.md)
