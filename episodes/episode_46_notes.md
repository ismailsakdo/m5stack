[⬅️ EP45](episode_45_notes.md) | [🏠 Home](../README.md) | [EP47 ➡️](episode_47_notes.md)

# EP46: I2C Bus Fundamentals (SDA, SCL, Pull-Ups & Addressing)

> Understand how 2 wires (`SDA` + `SCL`) talk to dozens of smart sensors simultaneously using 7-bit hex addresses.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP46_I2C_Fundamentals/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Explain I2C open-drain pull-ups, master/slave addressing, and ACK/NACK.
- Inspect common M5Stack/environmental sensor addresses (`0x44`, `0x76`, `0x77`, `0x23`, `0x29`).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP46_I2C_Fundamentals/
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

struct KnownI2C { uint8_t addr; const char* chip; };
KnownI2C table[] = {
    {0x23, "BH1750 Light (Lux)"},
    {0x29, "VL53L0X ToF Distance"},
    {0x3C, "SSD1306 OLED Display"},
    {0x40, "HDC1080 / HDC2080 T/H"},
    {0x44, "SHT3x Temp/Humidity"},
    {0x68, "MPU6886 / DS3231"},
    {0x76, "BMP280/BME280/BME680"},
    {0x77, "BME280/BME680 (alt)"}
};
int page = 0;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 7);
    M5.Display.printf("I2C ADDRESS CHEAT SHEET (%d/2)", page + 1);

    for (int i = 0; i < 4; i++) {
        int idx = page * 4 + i;
        int y = 32 + i * 22;
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(10, y);
        M5.Display.printf("0x%02X", table[idx].addr);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(52, y);
        M5.Display.print(table[idx].chip);
    }
    M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
    M5.Display.setCursor(10, 120);
    M5.Display.println("BtnA: Next Page  |  Ready for Scanner!");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) { page = (page + 1) % 2; render(); }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP46_I2C_Fundamentals
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Two sensors can share the exact same Grove hub **as long as their 7-bit I2C addresses differ**.
- If two identical sensors share `0x76`, flip one module's `ADDR` jumper to `0x77` or use a TCA9548A I2C multiplexer.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain what happens electrically on `SDA`/`SCL` if an I2C bus has **no** pull-up resistors vs **too strong** pull-up resistors."
- **Verify Against Real Hardware:** Keep this cheat sheet handy when running EP47's live I2C scanner.
- **Interactive YouTube Challenge:** Add your favorite sensor's I2C address to `table[]`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP47.

---

[⬅️ EP45](episode_45_notes.md) | [🏠 Home](../README.md) | [EP47 ➡️](episode_47_notes.md)
