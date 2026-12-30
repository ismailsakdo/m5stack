[⬅️ EP33](episode_33_notes.md) | [🏠 Home](../README.md) | [EP35 ➡️](episode_35_notes.md)

# EP34: Building a Single-Button TV / AC Toggle Remote

> Package a clean single-button NEC toggle sender with `BtnA` trigger, visual TX confirmation LED icon, and cooldown lock.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP34_Single_Button_Remote/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Design an ergonomic pocket remote UI with large touch/button targets.
- Prevent accidental double-toggling with a transmission cooldown.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP34_Single_Button_Remote/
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

// Verify IR_TX pin from docs.m5stack.com before enabling real hardware output
#define VERIFIED_IR_TX_PIN -1

// Replace with your captured NEC Address & Command
const uint8_t TARGET_ADDR = 0x00;
const uint8_t CMD_POWER   = 0x45;
uint32_t txCount = 0;
uint32_t lastTx = 0;

void transmitNEC(uint8_t addr, uint8_t cmd) {
#if VERIFIED_IR_TX_PIN >= 0
    auto mark = [](uint32_t us) { ledcWrite(0, 85); delayMicroseconds(us); ledcWrite(0, 0); };
    uint8_t b[4] = {addr, (uint8_t)~addr, cmd, (uint8_t)~cmd};
    mark(9000); delayMicroseconds(4500);
    for (int i = 0; i < 4; i++) {
        for (int k = 0; k < 8; k++) {
            mark(560);
            delayMicroseconds(((b[i] >> k) & 1) ? 1690 : 560);
        }
    }
    mark(560);
#endif
}

void drawUI(bool firing) {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillCircle(120, 56, 36, firing ? TFT_RED : TFT_DARKCYAN);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, firing ? TFT_RED : TFT_DARKCYAN);
    M5.Display.setCursor(98, 49);
    M5.Display.print("PWR");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(10, 110);
    M5.Display.printf("Addr:0x%02X Cmd:0x%02X | Sent:%lu", TARGET_ADDR, CMD_POWER, (unsigned long)txCount);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Speaker.end();
    M5.Display.setRotation(1);
#if VERIFIED_IR_TX_PIN >= 0
    ledcSetup(0, 38000, 8);
    ledcAttachPin(VERIFIED_IR_TX_PIN, 0);
#endif
    drawUI(false);
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed() && (millis() - lastTx > 450)) {
        lastTx = millis();
        txCount++;
        drawUI(true);
        transmitNEC(TARGET_ADDR, CMD_POWER);
        delay(120);
        drawUI(false);
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP34_Single_Button_Remote
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Turning the big center circle red momentarily gives tactile feedback even though infrared light is invisible.
- Keeping `ADDR` and `CMD` as `const uint8_t` constants at the top makes swapping devices effortless.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why do air-conditioner IR remotes send a *full state packet* (temperature + mode + fan speed) instead of a simple 32-bit toggle like a TV?"
- **Verify Against Real Hardware:** Confirm `BtnA` respects the 450ms cooldown and shows red flash + incremented counter.
- **Interactive YouTube Challenge:** Use `BtnB` to send a second command (e.g., Mute `0x47`).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP35.

---

[⬅️ EP33](episode_33_notes.md) | [🏠 Home](../README.md) | [EP35 ➡️](episode_35_notes.md)
