[⬅️ EP42](episode_42_notes.md) | [🏠 Home](../README.md) | [EP44 ➡️](episode_44_notes.md)

# EP43: External Digital Inputs (Pull-Up Buttons & PIR Motion Sensors)

> Read an external Grove button, magnetic reed switch, or PIR motion sensor safely using `INPUT_PULLUP` and edge detection.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP43_External_Digital_Input/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Understand why floating pins give random reads without pull-up/pull-down resistors.
- Count rising/falling triggers reliably on a verified external GPIO.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP43_External_Digital_Input/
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

// Verify your Grove signal pin from the StickS3 label/docs before running live!
#define VERIFIED_EXT_IN_PIN -1

uint32_t triggers = 0;
bool prevState = HIGH;

void render(bool active) {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(active ? TFT_GREEN : TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 22);
    M5.Display.println(active ? "SIGNAL: ACTIVE!" : "SIGNAL: IDLE");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 66);
    M5.Display.printf("Trigger Count: %lu", (unsigned long)triggers);
    M5.Display.setCursor(12, 92);
    M5.Display.println(VERIFIED_EXT_IN_PIN >= 0 ? "Reading external pin..." : "Set VERIFIED_EXT_IN_PIN first");
    M5.Display.setCursor(12, 114);
    M5.Display.println("BtnA: Reset counter");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    M5.Display.setRotation(1);
#if VERIFIED_EXT_IN_PIN >= 0
    pinMode(VERIFIED_EXT_IN_PIN, INPUT_PULLUP);
#endif
    render(false);
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) { triggers = 0; render(false); }
#if VERIFIED_EXT_IN_PIN >= 0
    bool state = digitalRead(VERIFIED_EXT_IN_PIN);
    if (state != prevState) {
        delay(20); // Simple switch debounce
        state = digitalRead(VERIFIED_EXT_IN_PIN);
        if (state == LOW && prevState == HIGH) {
            triggers++;
            render(true);
        } else if (state == HIGH) {
            render(false);
        }
        prevState = state;
    }
#endif
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP43_External_Digital_Input
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `INPUT_PULLUP` connects a weak internal resistor to 3.3V so an open switch reads stable `HIGH`, while pressing to GND pulls cleanly `LOW`.
- PIR motion units typically drive `HIGH` when motion occurs — swap `INPUT_PULLUP` to `INPUT` and check `state == HIGH` for PIR sensors.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare active-low (`INPUT_PULLUP`) vs active-high (`INPUT_PULLDOWN`) sensor wiring. Which is safer against electrical noise over a 50cm Grove cable?"
- **Verify Against Real Hardware:** After setting `VERIFIED_EXT_IN_PIN`, shorting signal briefly to GND increments `Trigger Count` cleanly by +1.
- **Interactive YouTube Challenge:** Log exact `millis()` timestamp of each motion event over Serial Monitor.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP44.

---

[⬅️ EP42](episode_42_notes.md) | [🏠 Home](../README.md) | [EP44 ➡️](episode_44_notes.md)
