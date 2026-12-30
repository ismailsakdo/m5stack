[⬅️ EP65](episode_65_notes.md) | [🏠 Home](../README.md) | [EP67 ➡️](episode_67_notes.md)

# EP66: BLE Fundamentals & Switching to `NimBLE-Arduino`

> Understand BLE roles (Server/Peripheral vs Client/Central), why `NimBLE` saves huge RAM/Flash over classic `BLEDevice`, and inspect your radio address.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 4: Connectivity – IoT & BLE |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP66_NimBLE_Setup/` |
| **Partition Table** | `huge_app.csv (IoT/BLE)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Initialize `NimBLEDevice` cleanly and inspect the BLE MAC address.
- Compare flash & free heap usage before and after starting NimBLE.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP66_NimBLE_Setup/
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

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    uint32_t heapBefore = ESP.getFreeHeap();
    NimBLEDevice::init("StickS3-BLE");
    uint32_t heapAfter = ESP.getFreeHeap();

    M5.Display.fillRect(0, 0, 240, 22, TFT_BLUE);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLUE);
    M5.Display.setCursor(8, 7);
    M5.Display.println("NIMBLE INITIALIZED (EP66)");

    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 36);
    M5.Display.printf("Name: StickS3-BLE");
    M5.Display.setCursor(10, 56);
    M5.Display.printf("Addr: %s", NimBLEDevice::getAddress().toString().c_str());

    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 82);
    M5.Display.printf("Heap Before: %lu KB", (unsigned long)(heapBefore / 1024));
    M5.Display.setCursor(10, 100);
    M5.Display.printf("Heap After : %lu KB", (unsigned long)(heapAfter / 1024));
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP66_NimBLE_Setup
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `NimBLE-Arduino` cuts RAM and flash usage roughly in half compared to Bluedroid — critical when running BLE alongside Wi-Fi or TinyML!
- Notice we pinned `h2zero/NimBLE-Arduino@^1.4.2` so API signatures remain deterministic.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare Classic Bluetooth vs Bluetooth Low Energy (BLE) for battery-powered sensor nodes. Why do modern phones prefer BLE GATT?"
- **Verify Against Real Hardware:** Note the RAM footprint (`Heap Before - Heap After`) printed directly on screen.
- **Interactive YouTube Challenge:** Log exact delta bytes over Serial Monitor for your class notes.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP67.

---

[⬅️ EP65](episode_65_notes.md) | [🏠 Home](../README.md) | [EP67 ➡️](episode_67_notes.md)
