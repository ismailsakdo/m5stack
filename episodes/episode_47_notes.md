[⬅️ EP46](episode_46_notes.md) | [🏠 Home](../README.md) | [EP48 ➡️](episode_48_notes.md)

# EP47: Building a Live On-Screen I2C Scanner Tool

> Turn your StickS3 into a pocket diagnostic probe that sweeps addresses `0x01–0x7E` on Grove Port A and prints found hex IDs live.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP47_I2C_Scanner/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Initialize `Wire.begin(PORT_A_SDA, PORT_A_SCL)` safely using verified pins.
- Interpret `Wire.endTransmission() == 0` ACK codes cleanly.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP47_I2C_Scanner/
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

// Set to your verified Grove Port A SDA/SCL pins from the StickS3 label!
#define PORT_A_SDA -1
#define PORT_A_SCL -1

void runScan() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKCYAN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKCYAN);
    M5.Display.setCursor(8, 7);
    M5.Display.println("LIVE I2C SCANNER  |  BtnA: Rescan");

#if PORT_A_SDA < 0 || PORT_A_SCL < 0
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 48);
    M5.Display.println("Set PORT_A_SDA & PORT_A_SCL first!");
    M5.Display.setCursor(10, 68);
    M5.Display.println("(Check label/docs.m5stack.com)");
    return;
#else
    int found = 0;
    int y = 32;
    Serial.println("--- I2C Scan Start ---");
    for (uint8_t addr = 1; addr < 127; addr++) {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0) {
            Serial.printf("Found device at 0x%02X\n", addr);
            M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
            M5.Display.setCursor(12 + (found % 3) * 76, y + (found / 3) * 18);
            M5.Display.printf("0x%02X OK", addr);
            found++;
        }
    }
    if (found == 0) {
        M5.Display.setTextColor(TFT_RED, TFT_BLACK);
        M5.Display.setCursor(12, 54);
        M5.Display.println("No I2C devices found! Check wiring.");
    }
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 118);
    M5.Display.printf("Total found: %d  |  SDA:%d SCL:%d", found, PORT_A_SDA, PORT_A_SCL);
#endif
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Power.setExtOutput(true);
    delay(100);
#if PORT_A_SDA >= 0 && PORT_A_SCL >= 0
    Wire.begin(PORT_A_SDA, PORT_A_SCL, 100000);
#endif
    M5.Display.setRotation(1);
    runScan();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) runScan();
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP47_I2C_Scanner
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `100000` Hz (standard mode) works reliably even across longer Grove cables.
- Always run this scanner **first** whenever a new sensor refuses to initialize — it proves power, wiring, and exact address in 1 second!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "What do `Wire.endTransmission()` return codes `1`, `2`, `3`, `4`, and `5` mean on ESP32?"
- **Verify Against Real Hardware:** Plug any Grove I2C unit (BME280, SHT3x, OLED, etc.) and confirm its exact hex address appears in green.
- **Interactive YouTube Challenge:** Also scan `M5.In_I2C` (internal bus) on `BtnB` to compare internal vs external devices!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP48.

---

[⬅️ EP46](episode_46_notes.md) | [🏠 Home](../README.md) | [EP48 ➡️](episode_48_notes.md)
