[⬅️ EP66](episode_66_notes.md) | [🏠 Home](../README.md) | [EP68 ➡️](episode_68_notes.md)

# EP67: Building a Discoverable BLE Beacon (Device Advertising)

> Broadcast your StickS3 name and TX power over BLE so apps like **nRF Connect** detect it immediately across the room.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP67_BLE_Beacon/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Start and stop BLE advertising interactively via `BtnA`.
- Understand Advertising Interval vs Battery Drain trade-offs.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP67_BLE_Beacon/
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

NimBLEAdvertising* pAdv = nullptr;
bool broadcasting = true;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillCircle(120, 52, 24, broadcasting ? TFT_BLUE : TFT_DARKGREY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, broadcasting ? TFT_BLUE : TFT_DARKGREY);
    M5.Display.setCursor(108, 48);
    M5.Display.print("BLE");

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(broadcasting ? TFT_CYAN : TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(12, 86);
    M5.Display.println(broadcasting ? "ADVERTISING..." : "PAUSED");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 114);
    M5.Display.println("BtnA: Toggle Beacon | nRF Connect App");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    NimBLEDevice::init("StickS3-Beacon");
    NimBLEDevice::setPower(ESP_PWR_LVL_P3); // Balanced range/battery
    pAdv = NimBLEDevice::getAdvertising();
    pAdv->setName("StickS3-Beacon");
    pAdv->setScanResponse(true);
    pAdv->start();
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        broadcasting = !broadcasting;
        if (broadcasting) pAdv->start();
        else pAdv->stop();
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP67_BLE_Beacon
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Advertising broadcasts tiny packets on channels 37, 38, and 39 — phones see your device name and RSSI without pairing.
- Using `setScanResponse(true)` ensures long device names fit cleanly beyond the 31-byte base advertisement packet.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I pack a 2-byte temperature value inside BLE Manufacturer Specific Data so a receiver reads it without even connecting?"
- **Verify Against Real Hardware:** Open **nRF Connect** (iOS/Android) and verify `StickS3-Beacon` appears — toggle `BtnA` off and confirm it disappears on refresh.
- **Interactive YouTube Challenge:** Display the BLE MAC address below `ADVERTISING...`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP68.

---

[⬅️ EP66](episode_66_notes.md) | [🏠 Home](../README.md) | [EP68 ➡️](episode_68_notes.md)
