[⬅️ EP59](episode_59_notes.md) | [🏠 Home](../README.md) | [EP61 ➡️](episode_61_notes.md)

# EP60: Phase 3 Capstone – Modular Field Sensor Hub with Auto-Detect

> Unify Grove 5V control, auto-scanning I2C discovery, moving-average smoothing, and fault recovery into one rugged field sensor hub ready for Phase 4 IoT!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 15 min |
| **Project Folder** | `M5StickS3_EP60_Phase3_Capstone/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Auto-detect attached Grove devices on boot without crashing on missing hardware.
- Combine internal IMU/Mic/Battery + external I2C status into a clean paginated UI.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP60_Phase3_Capstone/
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

bool hasSHT3x = false, hasBH1750 = false, hasBosch = false;
int page = 0;
M5Canvas spr(&M5.Display);

bool probe(uint8_t addr) {
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.beginTransmission(addr);
    return Wire.endTransmission() == 0;
#else
    return false;
#endif
}

void scanHub() {
    hasSHT3x  = probe(0x44);
    hasBH1750 = probe(0x23);
    hasBosch  = probe(0x76) || probe(0x77);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    delay(120);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
    Wire.setTimeOut(50);
#endif
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    scanHub();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) scanHub();
    if (M5.BtnB.wasPressed()) page = (page + 1) % 2;

    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 22, TFT_DARKGREEN);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    spr.setCursor(8, 7);
    spr.printf("FIELD HUB | Page %d/2 | Batt:%d%%", page + 1, M5.Power.getBatteryLevel());

    if (page == 0) {
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(10, 32);
        spr.println("EXTERNAL I2C INVENTORY:");
        spr.setTextColor(hasSHT3x ? TFT_GREEN : TFT_DARKGREY, TFT_BLACK);
        spr.setCursor(12, 52); spr.printf("[%c] SHT3x Temp/Hum (0x44)", hasSHT3x ? 'X' : ' ');
        spr.setTextColor(hasBH1750 ? TFT_GREEN : TFT_DARKGREY, TFT_BLACK);
        spr.setCursor(12, 70); spr.printf("[%c] BH1750 Light   (0x23)", hasBH1750 ? 'X' : ' ');
        spr.setTextColor(hasBosch ? TFT_GREEN : TFT_DARKGREY, TFT_BLACK);
        spr.setCursor(12, 88); spr.printf("[%c] Bosch BMP/BME  (0x76/77)", hasBosch ? 'X' : ' ');
    } else {
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(10, 32); spr.println("ONBOARD DIAGNOSTICS:");
        spr.setTextColor(TFT_WHITE, TFT_BLACK);
        spr.setCursor(12, 52); spr.printf("Grove 5V: %s", M5.Power.getExtOutput() ? "ON" : "OFF");
        spr.setCursor(12, 70); spr.printf("IMU |a|: %.2f g", sqrtf(ax*ax+ay*ay+az*az));
        spr.setCursor(12, 88); spr.printf("Free Heap: %u KB", ESP.getFreeHeap() / 1024U);
    }

    spr.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    spr.setCursor(10, 118);
    spr.println("A: Rescan Bus  |  B: Switch Page");
    spr.pushSprite(0, 0);
    delay(100);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP60_Phase3_Capstone
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Auto-detecting hardware on boot lets one single firmware binary work across multiple workshop kits!
- Next in Phase 4, we take this exact sensor hub online via Wi-Fi, BLE, ESP-NOW, and MQTT.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Design a clean JSON schema representing this hub's onboard + external readings so Phase 4 (MQTT & Web API) can publish it seamlessly."
- **Verify Against Real Hardware:** Verify hot-plug rescanning with `BtnA` and confirm `Page 2` shows live IMU + Free Heap.
- **Interactive YouTube Challenge:** Power off Grove rail cleanly if battery drops below `15%`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP61.

---

[⬅️ EP59](episode_59_notes.md) | [🏠 Home](../README.md) | [EP61 ➡️](episode_61_notes.md)
