[⬅️ EP50](episode_50_notes.md) | [🏠 Home](../README.md) | [EP52 ➡️](episode_52_notes.md)

# EP51: Temperature & Humidity Sensing (SHT3x Raw I2C Pattern)

> Read real temperature (°C) and relative humidity (%RH) from an SHT30/SHT31/SHT35 (`0x44`) directly over `Wire` — zero black-box library needed!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP51_Temp_Humidity_SHT3x/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Send a single-shot high-repeatability measurement command (`0x2C, 0x06`).
- Convert 16-bit big-endian raw words into physical °C and %RH using datasheet formulas.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP51_Temp_Humidity_SHT3x/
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
const uint8_t SHT3X_ADDR = 0x44;

bool readSHT3x(float &tempC, float &rh) {
#if PORT_A_SDA < 0 || PORT_A_SCL < 0
    return false;
#else
    Wire.beginTransmission(SHT3X_ADDR);
    Wire.write(0x2C); // Clock stretching enabled, high repeatability
    Wire.write(0x06);
    if (Wire.endTransmission() != 0) return false;
    delay(20);
    if (Wire.requestFrom(SHT3X_ADDR, (uint8_t)6) != 6) return false;
    uint8_t d[6];
    for (int i = 0; i < 6; i++) d[i] = Wire.read();
    uint16_t rawT = ((uint16_t)d[0] << 8) | d[1];
    uint16_t rawH = ((uint16_t)d[3] << 8) | d[4];
    tempC = -45.0f + 175.0f * (rawT / 65535.0f);
    rh    = 100.0f * (rawH / 65535.0f);
    return true;
#endif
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
}

void loop() {
    M5.update();
    float t = 0, h = 0;
    bool ok = readSHT3x(t, h);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 10);
    M5.Display.println("SHT3x TEMP & HUMIDITY (0x44)");
    if (ok) {
        M5.Display.setTextSize(3);
        M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
        M5.Display.setCursor(12, 38);
        M5.Display.printf("%.1f C", t);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(12, 82);
        M5.Display.printf("%.1f %%RH", h);
    } else {
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(12, 54);
        M5.Display.println("Attach SHT3x & set SDA/SCL pins");
    }
    delay(1000);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP51_Temp_Humidity_SHT3x
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Datasheet formula: $T = -45 + 175 \times (\text{rawT}/65535)$ and $RH = 100 \times (\text{rawH}/65535)$.
- Bytes `d[2]` and `d[5]` are CRC-8 checksums — checking them catches noisy cable glitches automatically.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Add the official Sensirion CRC-8 check (polynomial `0x31`, init `0xFF`) for `d[0..1]` and `d[3..4]` so corrupted frames are rejected."
- **Verify Against Real Hardware:** Breathe gently near an attached SHT3x sensor and confirm `%RH` climbs sharply while `°C` nudges up.
- **Interactive YouTube Challenge:** Display Dew Point or Heat Index computed from `t` and `h`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP52.

---

[⬅️ EP50](episode_50_notes.md) | [🏠 Home](../README.md) | [EP52 ➡️](episode_52_notes.md)
