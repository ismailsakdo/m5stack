[⬅️ EP68](episode_68_notes.md) | [🏠 Home](../README.md) | [EP70 ➡️](episode_70_notes.md)

# EP69: Two-Way BLE Control – Writing Commands from a Smartphone App

> Receive text commands (`ON`, `OFF`, `BEEP`, custom message) written from your smartphone to control the StickS3 screen and speaker wirelessly.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP69_BLE_Control_Write/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement `NimBLECharacteristicCallbacks::onWrite()` safely without blocking the BLE stack.
- Process incoming flags inside `loop()` cleanly on the main task.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP69_BLE_Control_Write/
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
    h2zero/NimBLE-Arduino@^1.4.2
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <NimBLEDevice.h>

static const char* SVC_UUID = "4fafc201-1fb5-459e-8fcc-c5c9c331914b";
static const char* RX_UUID  = "6e400002-b5a3-f393-e0a9-e50e24dcca9e";

volatile bool hasNewCmd = false;
String cmdBuf = "";
bool lightOn = false;

class CmdCallbacks : public NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic* pChr) override {
        std::string val = pChr->getValue();
        if (!val.empty()) {
            cmdBuf = String(val.c_str());
            cmdBuf.trim();
            hasNewCmd = true;
        }
    }
};

void render(const char* lastCmd) {
    uint16_t bg = lightOn ? TFT_GREEN : TFT_BLACK;
    uint16_t fg = lightOn ? TFT_BLACK : TFT_WHITE;
    M5.Display.fillScreen(bg);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(fg, bg);
    M5.Display.setCursor(10, 22);
    M5.Display.println(lightOn ? "STATE: ON" : "STATE: OFF");
    M5.Display.setTextSize(1);
    M5.Display.setCursor(10, 68);
    M5.Display.printf("Last CMD: %s", lastCmd);
    M5.Display.setCursor(10, 102);
    M5.Display.println("Send: ON | OFF | BEEP via nRF Connect");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(64);

    NimBLEDevice::init("StickS3-Control");
    NimBLEServer* srv = NimBLEDevice::createServer();
    NimBLEService* svc = srv->createService(SVC_UUID);
    NimBLECharacteristic* rx = svc->createCharacteristic(
        RX_UUID, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
    );
    rx->setCallbacks(new CmdCallbacks());
    svc->start();
    NimBLEDevice::getAdvertising()->addServiceUUID(SVC_UUID);
    NimBLEDevice::getAdvertising()->start();
    render("none");
}

void loop() {
    M5.update();
    if (hasNewCmd) {
        hasNewCmd = false;
        String c = cmdBuf;
        c.toUpperCase();
        if (c == "ON") lightOn = true;
        else if (c == "OFF") lightOn = false;
        else if (c == "BEEP") M5.Speaker.tone(900, 180);
        render(c.c_str());
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP69_BLE_Control_Write
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Never call `M5.Display` drawing functions directly inside `onWrite()` — set a flag (`hasNewCmd = true`) and handle rendering safely in `loop()`!
- Allowing `WRITE_NR` (Write Without Response) makes quick mobile button taps snappy.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Point out any thread-safety concern with sharing `String cmdBuf` between the BLE callback and `loop()`. Suggest switching to a fixed `char` buffer or FreeRTOS queue (EP88)."
- **Verify Against Real Hardware:** In **nRF Connect**, write UTF-8 text `ON`, `OFF`, and `BEEP` to characteristic `6e400002...`.
- **Interactive YouTube Challenge:** Display any arbitrary custom message (like `HELLO!`) sent from your phone right on screen.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP70.

---

[⬅️ EP68](episode_68_notes.md) | [🏠 Home](../README.md) | [EP70 ➡️](episode_70_notes.md)
