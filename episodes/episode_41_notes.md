[⬅️ EP40](episode_40_notes.md) | [🏠 Home](../README.md) | [EP42 ➡️](episode_42_notes.md)

# EP41: Grove Port Anatomy, Voltage Rules & Pinout Verification

> Decode the 4 Grove wires (GND, 5V, Yellow, White), learn the 3.3V logic rule for ESP32-S3, and build a hardware pre-flight checklist screen.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 9 min |
| **Project Folder** | `M5StickS3_EP41_Grove_Port_Anatomy/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Identify the 4 Grove Port A conductors: Black (GND), Red (5V), Yellow (Pin 1/SDA), White (Pin 2/SCL).
- Remember the golden rule: Grove power is 5V, **GPIO logic MUST stay ≤ 3.3V**.
- Verify exact SDA/SCL numbers from your StickS3 casing label before coding.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP41_Grove_Port_Anatomy/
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

void drawWire(int y, uint16_t wireColor, const char* name, const char* rule) {
    M5.Display.fillRect(12, y, 28, 12, wireColor);
    M5.Display.drawRect(12, y, 28, 12, TFT_DARKGREY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(48, y + 2);
    M5.Display.printf("%-8s -> %s", name, rule);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    M5.Display.fillRect(0, 0, 240, 22, TFT_DARKGREEN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    M5.Display.setCursor(8, 7);
    M5.Display.println("GROVE PORT A PRE-FLIGHT CHECK");

    drawWire(32, TFT_BLACK,  "BLACK",  "GND (0V reference)");
    drawWire(50, TFT_RED,    "RED",    "5V OUT (via setExtOutput)");
    drawWire(68, TFT_YELLOW, "YELLOW", "Signal 1 (SDA) - 3.3V ONLY!");
    drawWire(86, TFT_WHITE,  "WHITE",  "Signal 2 (SCL) - 3.3V ONLY!");

    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(12, 110);
    M5.Display.println("Read case label / docs.m5stack.com");
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP41_Grove_Port_Anatomy
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Applying 5V logic straight into an ESP32-S3 GPIO pin can permanently damage the chip — always check if a sensor breaks out 3.3V logic or includes a level shifter.
- Official M5Stack Grove Units (HY2.0-4P) already incorporate safe 3.3V-compatible interfaces or regulators.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Give me a pre-wiring safety checklist for plugging an unknown generic 5V sensor module into an ESP32-S3 Grove port."
- **Verify Against Real Hardware:** Visually inspect the sticker/engraving on the StickS3 and write down your verified `PORT_A_SDA` and `PORT_A_SCL` GPIO numbers.
- **Interactive YouTube Challenge:** Use `BtnA` to toggle between the wiring guide and a warning page showing common reverse-polarity mistakes.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP42.

---

[⬅️ EP40](episode_40_notes.md) | [🏠 Home](../README.md) | [EP42 ➡️](episode_42_notes.md)
