[⬅️ EP30](episode_30_notes.md) | [🏠 Home](../README.md) | [EP32 ➡️](episode_32_notes.md)

# EP31: Infrared (IR) Basics – Checking Pinout & 38kHz Carrier Theory

> Learn how IR remotes modulate 38kHz infrared light safely — and practice Ethical AI Rule #2 by verifying the StickS3 IR TX/RX pins before driving hardware.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP31_IR_Fundamentals/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Understand why IR LEDs pulse at 38kHz carrier frequency instead of steady DC.
- Verify exact IR TX/RX GPIO assignments from the official M5Stack StickS3 schematic.
- Keep the speaker amplifier disabled if sharing power/interference during IR work.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP31_IR_Fundamentals/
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

// ETHICAL AI RULE #2:
// AI models frequently confuse M5StickC Plus2 (GPIO 19) with M5Stack StickS3!
// Before uncommenting real hardware TX/RX, check the official M5Stack StickS3
// pinout diagram at https://docs.m5stack.com and confirm IR TX / IR RX pins.

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    // Best practice when experimenting with IR timing: silence audio amp
    M5.Speaker.end();

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(10, 14);
    M5.Display.println("IR Safety Check");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 48);
    M5.Display.println("1. Check docs.m5stack.com StickS3");
    M5.Display.setCursor(10, 64);
    M5.Display.println("2. Verify IR_TX and IR_RX GPIOs");
    M5.Display.setCursor(10, 80);
    M5.Display.println("3. Confirm carrier = 38 kHz NEC");
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 108);
    M5.Display.println("BtnA: Preview 38kHz Duty Cycle Info");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        // NEC carrier math: 1 / 38000 Hz = 26.3 microseconds period
        M5.Display.fillRect(0, 96, 240, 38, TFT_BLACK);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.setCursor(10, 102);
        M5.Display.println("38kHz period = 26.3 us (1/3 duty)");
        M5.Display.setCursor(10, 118);
        M5.Display.println("Ready for EP32 real TX!");
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP31_IR_Fundamentals
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Infrared receivers reject constant room sunlight by listening strictly for light blinking at ~38kHz.
- This episode intentionally refuses to hard-code a guessed GPIO pin — modeling the exact verification workflow every viewer should practice with AI.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Give me a comparison prompt asking an AI for the M5Stack StickS3 IR TX/RX pin — then cross-check its answer directly against the official M5Stack StickS3 documentation page."
- **Verify Against Real Hardware:** Record the verified `IR_TX_PIN` and `IR_RX_PIN` in your personal notebook/repo README before moving to EP32.
- **Interactive YouTube Challenge:** View an ordinary TV remote IR LED through your smartphone front camera (no IR filter) to see invisible flashes!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP32.

---

[⬅️ EP30](episode_30_notes.md) | [🏠 Home](../README.md) | [EP32 ➡️](episode_32_notes.md)
