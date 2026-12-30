[⬅️ EP48](episode_48_notes.md) | [🏠 Home](../README.md) | [EP50 ➡️](episode_50_notes.md)

# EP49: Combining Multiple I2C Devices Without Address Conflicts

> Manage a list of expected Grove devices on a shared I2C splitter hub and report ONLINE/OFFLINE health per device.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP49_Multi_I2C_Hub/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Probe multiple known addresses cleanly in a loop.
- Show crisp status indicators when one module drops off the hub.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP49_Multi_I2C_Hub/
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
board_build.arduino.partitions = default_8MB.csv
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
#include <Wire.h>

#define PORT_A_SDA -1
#define PORT_A_SCL -1

struct BusNode { const char* name; uint8_t addr; bool online; };
BusNode nodes[] = {
    {"BH1750 Light", 0x23, false},
    {"SHT3x T/H",    0x44, false},
    {"BME280/680",   0x76, false},
    {"VL53L0X ToF",  0x29, false}
};

void pollNodes() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 7);
    M5.Display.println("MULTI-SENSOR HUB MONITOR");

    for (int i = 0; i < 4; i++) {
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
        Wire.beginTransmission(nodes[i].addr);
        nodes[i].online = (Wire.endTransmission() == 0);
#endif
        int y = 32 + i * 22;
        M5.Display.fillCircle(18, y + 4, 5, nodes[i].online ? TFT_GREEN : TFT_RED);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(32, y);
        M5.Display.printf("%-13s (0x%02X)", nodes[i].name, nodes[i].addr);
        M5.Display.setTextColor(nodes[i].online ? TFT_GREEN : TFT_DARKGREY, TFT_BLACK);
        M5.Display.setCursor(184, y);
        M5.Display.print(nodes[i].online ? "ONLINE" : "OFF");
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    delay(100);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
#endif
    M5.Display.setRotation(1);
    pollNodes();
}

void loop() {
    M5.update();
    static uint32_t t = 0;
    if (M5.BtnA.wasPressed() || millis() - t > 2000) {
        t = millis();
        pollNodes();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP49_Multi_I2C_Hub
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using a `BusNode` status table lets firmware degrade gracefully — if the light sensor disconnects, temperature logging keeps running!
- Avoid long daisy-chained Grove cables (> 1m) without lowering I2C clock speed or adding buffers.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How does a `TCA9548A` / `PaHUB` I2C multiplexer solve two sensors locked to the exact same `0x44` address?"
- **Verify Against Real Hardware:** Plug 2+ different I2C modules into a Grove splitter and confirm green dots appear solely for attached chips.
- **Interactive YouTube Challenge:** Display the total online count (`X/4 ONLINE`) in the top header.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP50.

---

[⬅️ EP48](episode_48_notes.md) | [🏠 Home](../README.md) | [EP50 ➡️](episode_50_notes.md)
