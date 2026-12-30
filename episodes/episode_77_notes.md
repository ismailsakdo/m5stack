[⬅️ EP76](episode_76_notes.md) | [🏠 Home](../README.md) | [EP78 ➡️](episode_78_notes.md)

# EP77: Building a Mobile-Friendly HTML Control Dashboard (`PROGMEM`)

> Serve a dark-mode responsive HTML+JavaScript dashboard straight out of StickS3 Flash (`PROGMEM`) with live polling and remote control button.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP77_Embedded_HTML_UI/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Embed raw HTML safely in flash memory using `R"rawliteral(...)rawliteral"`.
- Call `/telemetry` every 2s via `fetch()` without reloading the page.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP77_Embedded_HTML_UI/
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
#include <WebServer.h>
#include <ArduinoJson.h>

const char* SSID = "YOUR_24GHZ_WIFI_NAME";
const char* PASS = "YOUR_WIFI_PASSWORD";

WebServer server(80);
bool ledFlag = false;

const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
<title>StickS3 Dashboard</title>
<style>body{font-family:sans-serif;background:#111;color:#eee;text-align:center;padding:24px}
.card{background:#222;padding:18px;border-radius:12px;max-width:320px;margin:12px auto}
button{padding:12px 24px;border:0;border-radius:8px;background:#00b894;color:#fff;font-size:16px}</style>
</head><body><h2>StickS3 Live</h2>
<div class="card"><h1 id="batt">--%</h1><p id="info">Loading...</p></div>
<button onclick="fetch('/toggle',{method:'POST'}).then(tick)">Toggle Alert</button>
<script>async function tick(){let r=await fetch('/telemetry');let d=await r.json();
document.getElementById('batt').innerText=d.batt+'%';
document.getElementById('info').innerText=d.mv+' mV | Alert: '+(d.alert?'ON':'OFF');}
setInterval(tick,2000);tick();</script></body></html>
)rawliteral";

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    WiFi.begin(SSID, PASS);
    uint32_t t0 = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(250);

    server.on("/", []() { server.send(200, "text/html", INDEX_HTML); });
    server.on("/telemetry", []() {
        JsonDocument d;
        d["batt"] = M5.Power.getBatteryLevel();
        d["mv"]   = M5.Power.getBatteryVoltage();
        d["alert"] = ledFlag;
        String s; serializeJson(d, s);
        server.send(200, "application/json", s);
    });
    server.on("/toggle", HTTP_POST, []() {
        ledFlag = !ledFlag;
        M5.Display.fillScreen(ledFlag ? TFT_RED : TFT_BLACK);
        M5.Display.setCursor(10, 50);
        M5.Display.setTextSize(2);
        M5.Display.println(ledFlag ? "WEB ALERT ON!" : "WEB ALERT OFF");
        server.send(200, "text/plain", "ok");
    });
    server.begin();
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setCursor(10, 50);
    M5.Display.printf("Open http://%s", WiFi.localIP().toString().c_str());
}

void loop() {
    M5.update();
    server.handleClient();
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP77_Embedded_HTML_UI
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Storing HTML inside `PROGMEM` keeps precious internal SRAM free for sensors, sprites, and Wi-Fi buffers.
- Separating `/` (UI shell) from `/telemetry` (JSON data) avoids heavy page reloads.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add a clean SVG battery gauge bar into `INDEX_HTML` without loading any external CDN fonts or scripts (so it works 100% offline!)."
- **Verify Against Real Hardware:** Open your StickS3 IP on your phone — watch live battery update and tap **Toggle Alert** to flip the TFT red/black!
- **Interactive YouTube Challenge:** Print a QR code for `http://<ip>` on the screen so guests can connect in one tap.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP78.

---

[⬅️ EP76](episode_76_notes.md) | [🏠 Home](../README.md) | [EP78 ➡️](episode_78_notes.md)
