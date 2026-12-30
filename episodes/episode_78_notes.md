[⬅️ EP77](episode_77_notes.md) | [🏠 Home](../README.md) | [EP79 ➡️](episode_79_notes.md)

# EP78: Consuming an External REST API (Live Weather / Status Fetch)

> Fetch live local weather from the free, no-key **Open-Meteo** API over HTTPS and display temperature + wind speed right on your desk StickS3!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP78_REST_API_Client/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Issue HTTPS `GET` requests safely with `HTTPClient` and handle error codes.
- Parse nested JSON fields cleanly using `ArduinoJson` v7.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP78_REST_API_Client/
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
    bblanchon/ArduinoJson@^7.2.0
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";
// Example coordinates (Penang, MY) — update to your own city!
const char* API_URL = "https://api.open-meteo.com/v1/forecast?latitude=5.41&longitude=100.33&current=temperature_2m,relative_humidity_2m,wind_speed_10m";

void fetchWeather() {
    if (WiFi.status() != WL_CONNECTED) return;
    WiFiClientSecure c;
    c.setInsecure(); // Workshop demo only — pin CA cert for production
    HTTPClient http;
    http.begin(c, API_URL);
    int code = http.GET();

    M5.Display.fillScreen(TFT_BLACK);
    if (code == 200) {
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, http.getString());
        if (!err) {
            float t = doc["current"]["temperature_2m"];
            int rh  = doc["current"]["relative_humidity_2m"];
            float w = doc["current"]["wind_speed_10m"];
            M5.Display.setTextSize(1);
            M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
            M5.Display.setCursor(10, 10);
            M5.Display.println("LIVE WEATHER (Open-Meteo)");
            M5.Display.setTextSize(3);
            M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
            M5.Display.setCursor(10, 38);
            M5.Display.printf("%.1f C", t);
            M5.Display.setTextSize(1);
            M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
            M5.Display.setCursor(10, 86);
            M5.Display.printf("Humidity: %d%% | Wind: %.1f km/h", rh, w);
        }
    } else {
        M5.Display.setTextColor(TFT_RED, TFT_BLACK);
        M5.Display.setCursor(10, 50);
        M5.Display.printf("API Error: %d", code);
    }
    http.end();
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(250);
    fetchWeather();
}

void loop() {
    M5.update();
    static uint32_t last = 0;
    if (M5.BtnA.wasPressed() || millis() - last > 10UL * 60UL * 1000UL) {
        last = millis();
        fetchWeather();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP78_REST_API_Client
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Open-Meteo requires zero API keys — ideal for student workshops with no secret leakage risk!
- Always inspect `DeserializationError err` before reading JSON keys so partial responses never crash the UI.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I use an `ArduinoJson` v7 `Filter` to parse only `current.temperature_2m` and save SRAM on huge API responses?"
- **Verify Against Real Hardware:** Replace latitude/longitude with your hometown coordinates and press `BtnA` to refresh.
- **Interactive YouTube Challenge:** Display outdoor vs indoor temp side-by-side once your SHT3x (EP51) is attached!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP79.

---

[⬅️ EP77](episode_77_notes.md) | [🏠 Home](../README.md) | [EP79 ➡️](episode_79_notes.md)
