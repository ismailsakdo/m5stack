[⬅️ EP53](episode_53_notes.md) | [🏠 Home](../README.md) | [EP55 ➡️](episode_55_notes.md)

# EP54: Ambient Light Sensing & Adaptive Brightness (BH1750 Pattern)

> Read real Lux values from a BH1750 (`0x23`) over raw `Wire` and automatically dim/brighten the StickS3 TFT display to match room light.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP54_Light_Sensor_BH1750/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Trigger Continuous High-Res Mode (`0x10`) and convert 2 bytes via `raw / 1.2` to Lux.
- Map Lux smoothly to `M5.Display.setBrightness()`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP54_Light_Sensor_BH1750/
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
const uint8_t BH1750_ADDR = 0x23;

float readLux() {
#if PORT_A_SDA < 0 || PORT_A_SCL < 0
    return -1.0f;
#else
    if (Wire.requestFrom(BH1750_ADDR, (uint8_t)2) != 2) return -1.0f;
    uint16_t raw = ((uint16_t)Wire.read() << 8) | Wire.read();
    return raw / 1.2f;
#endif
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    delay(100);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
    Wire.beginTransmission(BH1750_ADDR);
    Wire.write(0x10); // Continuous High-Res Mode (1 lux resolution)
    Wire.endTransmission();
#endif
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    float lux = readLux();
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 12);
    M5.Display.println("BH1750 LUX & AUTO-BRIGHTNESS");

    if (lux >= 0) {
        uint8_t bri = constrain((int)map((long)min(lux, 800.0f), 0, 800, 28, 255), 28, 255);
        M5.Display.setBrightness(bri);
        M5.Display.setTextSize(3);
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(12, 42);
        M5.Display.printf("%.1f lx", lux);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(12, 92);
        M5.Display.printf("Screen Brightness: %u / 255", bri);
    } else {
        M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
        M5.Display.setCursor(12, 54);
        M5.Display.println("Attach BH1750 (0x23) & set SDA/SCL");
    }
    delay(300);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP54_Light_Sensor_BH1750
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- BH1750 outputs direct calibrated illuminance in Lux (`raw / 1.2`) without needing lookup tables.
- Setting minimum brightness to `28` keeps the display legible in a pitch-black room.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I add dead-band hysteresis so backlight brightness doesn't flicker under noisy fluorescent 50Hz/60Hz office lamps?"
- **Verify Against Real Hardware:** Cover the BH1750 sensor with your palm (screen dims), then shine a phone flashlight (screen brightens).
- **Interactive YouTube Challenge:** Classify room lighting: `<50 lx` Dim, `50–300 lx` Indoor, `300–500 lx` Office/Study, `>500 lx` Bright!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP55.

---

[⬅️ EP53](episode_53_notes.md) | [🏠 Home](../README.md) | [EP55 ➡️](episode_55_notes.md)
