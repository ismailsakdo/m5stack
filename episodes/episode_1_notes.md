— Start of Series | [🏠 Home](../README.md) | [EP02 ➡️](episode_2_notes.md)

# EP01: Zero to First Boot (VS Code + PlatformIO on Mac)

> Install PlatformIO on macOS VS Code, build the manual folder structure, configure ESP32-S3 flags, and flash your first screen output.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP01_HelloWorld/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Install the PlatformIO IDE extension in VS Code on macOS without extra serial drivers.
- Create a lean two-file project manually (`platformio.ini` + `src/main.cpp`).
- Flash firmware to the M5Stack StickS3 via native USB-CDC (`/dev/cu.usbmodem...`).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP01_HelloWorld/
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

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    // Configure 135x240 landscape display
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 20);
    M5.Display.println("StickS3 Ready!");

    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 55);
    M5.Display.println("EP01: Hello AI");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 100);
    M5.Display.printf("Screen: %dx%d px\n", M5.Display.width(), M5.Display.height());
}

void loop() {
    M5.update();
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP01_HelloWorld
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `platform = espressif32@6.12.0` pins the Arduino-ESP32 v2.x toolchain so future library updates never silently break your workshop.
- `-DARDUINO_USB_CDC_ON_BOOT=1` routes `Serial` through the ESP32-S3 native USB-C port — essential for macOS recognition.
- `M5.begin(cfg)` auto-initializes the StickS3 display, power rails, and buttons without guessing raw GPIO numbers.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain what each line in this `platformio.ini` for ESP32-S3 (`qio_opi`, `BOARD_HAS_PSRAM`, `ARDUINO_USB_CDC_ON_BOOT=1`) does in plain beginner English. Do not add extra libraries."
- **Verify Against Real Hardware:** Confirm your USB-C cable carries data (not charge-only). If upload hangs, hold the side/power button until the green LED blinks (Download Mode), release, and press Upload (`->`).
- **Interactive YouTube Challenge:** Change the second line to display your own channel name or initials, swap `TFT_GREEN` to `TFT_ORANGE`, and re-upload.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP02.

---

— Start of Series | [🏠 Home](../README.md) | [EP02 ➡️](episode_2_notes.md)
