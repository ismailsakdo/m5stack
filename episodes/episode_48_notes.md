[⬅️ EP47](episode_47_notes.md) | [🏠 Home](../README.md) | [EP49 ➡️](episode_49_notes.md)

# EP48: Handling I2C Timeouts, Missing Devices & Bus Recovery

> Build resilient field firmware that detects unplugged Grove sensors, sets `Wire.setTimeOut()`, and power-cycles `setExtOutput` automatically.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP48_I2C_Recovery/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Prevent infinite hangs by configuring `Wire.setTimeOut(50)`.
- Implement automatic power-cycle recovery when consecutive reads fail.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP48_I2C_Recovery/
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
const uint8_t TARGET_ADDR = 0x76; // Example BMP/BME address

int failCount = 0;
int recoveries = 0;
uint32_t lastCheck = 0;

bool pingSensor() {
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.beginTransmission(TARGET_ADDR);
    return (Wire.endTransmission() == 0);
#else
    return false;
#endif
}

void recoverBus() {
    recoveries++;
    M5.Power.setExtOutput(false);
    delay(250);
    M5.Power.setExtOutput(true);
    delay(150);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
    Wire.setTimeOut(50);
#endif
}

void render(bool ok) {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(ok ? TFT_GREEN : TFT_RED, TFT_BLACK);
    M5.Display.setCursor(12, 22);
    M5.Display.println(ok ? "BUS: HEALTHY" : "BUS: FAULT");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 62);
    M5.Display.printf("Target: 0x%02X | Fails: %d | Recoveries: %d", TARGET_ADDR, failCount, recoveries);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 104);
    M5.Display.println("BtnA: Force Power-Cycle Recovery");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    delay(100);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
    Wire.setTimeOut(50);
#endif
    M5.Display.setRotation(1);
    render(pingSensor());
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) { recoverBus(); failCount = 0; render(pingSensor()); }
    if (millis() - lastCheck >= 2000) {
        lastCheck = millis();
        bool ok = pingSensor();
        if (ok) failCount = 0;
        else {
            failCount++;
            if (failCount >= 3) { recoverBus(); failCount = 0; }
        }
        render(ok);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP48_I2C_Recovery
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Real field deployments experience static shocks, loose wires, and brownouts — `failCount >= 3` → `recoverBus()` saves trips to unplug a remote unit.
- `Wire.setTimeOut(50)` ensures a noisy wire never freezes your Watchdog or UI forever.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain the classic 9-clock-pulse I2C bus-clear technique when a slave device holds `SDA` stuck LOW."
- **Verify Against Real Hardware:** Unplug your test sensor briefly, watch `Fails` climb to `3`, see `Recoveries` increment, then plug it back in and confirm recovery.
- **Interactive YouTube Challenge:** Log each recovery event count to NVS `Preferences` (EP14) so you can measure field reliability.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP49.

---

[⬅️ EP47](episode_47_notes.md) | [🏠 Home](../README.md) | [EP49 ➡️](episode_49_notes.md)
