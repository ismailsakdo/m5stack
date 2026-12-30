[⬅️ EP51](episode_51_notes.md) | [🏠 Home](../README.md) | [EP53 ➡️](episode_53_notes.md)

# EP52: Barometric Pressure & Altitude Probe (BMP280 / BME280 Chip ID)

> Detect whether your `0x76`/`0x77` breakout is truly a BMP280 (`0x58`), BME280 (`0x60`), or BME680 (`0x61`), and learn the hypsometric altitude formula.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP52_Pressure_Altitude_BMP/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Read Bosch Chip ID register `0xD0` directly over I2C.
- Convert hPa pressure to approximate relative altitude (meters).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP52_Pressure_Altitude_BMP/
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
#include <math.h>

#define PORT_A_SDA -1
#define PORT_A_SCL -1

uint8_t readChipId(uint8_t addr) {
#if PORT_A_SDA < 0 || PORT_A_SCL < 0
    return 0;
#else
    Wire.beginTransmission(addr);
    Wire.write(0xD0);
    if (Wire.endTransmission(false) != 0) return 0;
    if (Wire.requestFrom(addr, (uint8_t)1) != 1) return 0;
    return Wire.read();
#endif
}

const char* identify(uint8_t id) {
    if (id == 0x58) return "BMP280 (T+P)";
    if (id == 0x60) return "BME280 (T+H+P)";
    if (id == 0x61) return "BME680 (T+H+P+VOC)";
    return "Not detected";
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
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 10);
    M5.Display.println("BOSCH SENSOR CHIP-ID IDENTIFIER");

    uint8_t id76 = readChipId(0x76);
    uint8_t id77 = readChipId(0x77);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 38);
    M5.Display.printf("0x76 -> ID 0x%02X : %s", id76, identify(id76));
    M5.Display.setCursor(10, 60);
    M5.Display.printf("0x77 -> ID 0x%02X : %s", id77, identify(id77));

    float sampleHpa = 1009.5f; // Sea-level standard = 1013.25 hPa
    float altM = 44330.0f * (1.0f - powf(sampleHpa / 1013.25f, 0.1903f));
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 96);
    M5.Display.printf("Example %.1f hPa -> %.1f m ASL", sampleHpa, altM);
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP52_Pressure_Altitude_BMP
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Sellers often mislabel BMP280 boards as BME280 — reading register `0xD0` catches fakes in seconds before debugging humidity code for hours!
- Once identified, attach `Adafruit_BME280` or `Adafruit_BMP280` to read factory-trimmed temperature and pressure.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does local weather pressure shifting from `1013 hPa` to `1005 hPa` change calculated barometric altitude by ~67 meters even when your desk didn't move?"
- **Verify Against Real Hardware:** Plug in any Bosch barometric module and verify exact `0x58`, `0x60`, or `0x61` ID readout.
- **Interactive YouTube Challenge:** Use `BtnA` to set current pressure as `0.0 m` ground reference for floor-change measurement in an elevator.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP53.

---

[⬅️ EP51](episode_51_notes.md) | [🏠 Home](../README.md) | [EP53 ➡️](episode_53_notes.md)
