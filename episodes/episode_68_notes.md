[⬅️ EP67](episode_67_notes.md) | [🏠 Home](../README.md) | [EP69 ➡️](episode_69_notes.md)

# EP68: Creating a Custom BLE GATT Service & Notify Characteristic

> Stream live battery + IMU readings straight to your smartphone using a custom BLE GATT Service with `READ` and `NOTIFY` properties.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP68_BLE_GATT_Notify/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Define clean custom 128-bit UUIDs for a Service and Characteristic.
- Push live JSON telemetry notifications to connected clients every 1s.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP68_BLE_GATT_Notify/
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
static const char* CHR_UUID = "beb5483e-36e1-4688-b7f5-ea07361b26a8";

NimBLECharacteristic* pChr = nullptr;
NimBLEServer* pServer = nullptr;
uint32_t lastSend = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    NimBLEDevice::init("StickS3-Sensor");
    pServer = NimBLEDevice::createServer();
    NimBLEService* pSvc = pServer->createService(SVC_UUID);
    pChr = pSvc->createCharacteristic(
        CHR_UUID,
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY
    );
    pChr->setValue("{\"batt\":0}");
    pSvc->start();

    NimBLEAdvertising* pAdv = NimBLEDevice::getAdvertising();
    pAdv->addServiceUUID(SVC_UUID);
    pAdv->setScanResponse(true);
    pAdv->start();
}

void loop() {
    M5.update();
    bool connected = (pServer->getConnectedCount() > 0);
    if (millis() - lastSend >= 1000) {
        lastSend = millis();
        float ax, ay, az;
        M5.Imu.update();
        M5.Imu.getAccel(&ax, &ay, &az);
        int batt = M5.Power.getBatteryLevel();

        char payload[64];
        snprintf(payload, sizeof(payload), "{\"batt\":%d,\"az\":%.2f}", batt, az);
        pChr->setValue(payload);
        if (connected) pChr->notify();

        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(connected ? TFT_GREEN : TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(10, 18);
        M5.Display.println(connected ? "BLE CONNECTED" : "WAITING PHONE...");
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, 62);
        M5.Display.println(payload);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(10, 96);
        M5.Display.println("Enable NOTIFY in nRF Connect");
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP68_BLE_GATT_Notify
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `NOTIFY` pushes fresh readings automatically to subscribers without the phone repeatedly polling.
- Keep BLE notification payloads compact (ideally `<= 20` bytes default MTU, or negotiate larger MTU for longer JSON).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How do I encode `batt` + `az` into a 4-byte binary BLE struct instead of JSON to stay safely within the default 20-byte MTU?"
- **Verify Against Real Hardware:** Connect via **nRF Connect**, expand Service `4fafc201...`, tap the triple-arrow Notify icon, and watch live JSON update every second.
- **Interactive YouTube Challenge:** Restart advertising inside `NimBLEServerCallbacks::onDisconnect()` so phones can reconnect after walking out of range!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP69.

---

[⬅️ EP67](episode_67_notes.md) | [🏠 Home](../README.md) | [EP69 ➡️](episode_69_notes.md)
