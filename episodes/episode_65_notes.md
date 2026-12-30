[⬅️ EP64](episode_64_notes.md) | [🏠 Home](../README.md) | [EP66 ➡️](episode_66_notes.md)

# EP65: NTP Network Time Sync & Live Local Clock (Timezone Setup)

> Sync exact atomic time over Wi-Fi using `configTime()` and build a crisp desktop clock with timezone offset (`UTC+8` Malaysia/MYT example).

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP65_NTP_Clock/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Fetch network time cleanly with built-in ESP32 `configTime()` (no extra library!).
- Format hours, minutes, seconds, and date using `strftime()`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP65_NTP_Clock/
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
#include <time.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";
const long GMT_OFFSET_SEC = 8 * 3600; // UTC+8 (adjust for your timezone)
const int  DST_OFFSET_SEC = 0;

M5Canvas spr(&M5.Display);
uint32_t lastDraw = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);

    WiFi.begin(SSID, PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(250);
    configTime(GMT_OFFSET_SEC, DST_OFFSET_SEC, "pool.ntp.org", "time.google.com");
}

void loop() {
    M5.update();
    if (millis() - lastDraw >= 500) {
        lastDraw = millis();
        struct tm ti;
        spr.fillSprite(TFT_BLACK);
        if (getLocalTime(&ti, 50)) {
            char hms[16], ymd[24];
            strftime(hms, sizeof(hms), "%H:%M:%S", &ti);
            strftime(ymd, sizeof(ymd), "%a, %d %b %Y", &ti);
            spr.setTextSize(4);
            spr.setTextColor(TFT_CYAN, TFT_BLACK);
            spr.setCursor(22, 34);
            spr.print(hms);
            spr.setTextSize(1);
            spr.setTextColor(TFT_WHITE, TFT_BLACK);
            spr.setCursor(24, 88);
            spr.print(ymd);
        } else {
            spr.setTextSize(2);
            spr.setTextColor(TFT_YELLOW, TFT_BLACK);
            spr.setCursor(16, 54);
            spr.print("Waiting for NTP...");
        }
        spr.setTextSize(1);
        spr.setTextColor(TFT_DARKGREY, TFT_BLACK);
        spr.setCursor(10, 118);
        spr.printf("Wi-Fi: %s", WiFi.status() == WL_CONNECTED ? "OK" : "OFF");
        spr.pushSprite(0, 0);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP65_NTP_Clock
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Once synced, the ESP32-S3 internal clock keeps ticking smoothly even if Wi-Fi disconnects temporarily.
- Swap `GMT_OFFSET_SEC` to match your region or use POSIX TZ strings (`setenv("TZ", ...)` + `tzset()`) for automatic Daylight Saving Time!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How do I replace fixed `GMT_OFFSET_SEC` with a POSIX `TZ` string for automatic DST transitions using `configTzTime()`?"
- **Verify Against Real Hardware:** Compare displayed seconds against your smartphone clock — verify alignment within ±1 second.
- **Interactive YouTube Challenge:** Display a tiny charging indicator + battery percentage in the top-right corner.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP66.

---

[⬅️ EP64](episode_64_notes.md) | [🏠 Home](../README.md) | [EP66 ➡️](episode_66_notes.md)
