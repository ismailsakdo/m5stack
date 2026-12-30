[⬅️ EP55](episode_55_notes.md) | [🏠 Home](../README.md) | [EP57 ➡️](episode_57_notes.md)

# EP56: Driving an External Relay Safely (Isolation & Fail-Safe Defaults)

> Control low-voltage DC loads safely via an isolated relay module with active-low awareness, boot fail-safe default OFF, and lockout timer.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP56_Relay_Safety/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Initialize relay outputs **OFF before enabling output mode** to avoid startup glitches.
- Enforce safety disclaimer: beginners should test strictly with **low-voltage 5V/12V DC** loads, never exposed mains AC!

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP56_Relay_Safety/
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

#define VERIFIED_RELAY_PIN -1
const bool ACTIVE_LOW = false; // Check your relay module silkscreen!

bool relayOn = false;
uint32_t lastToggle = 0;

void applyRelay(bool on) {
#if VERIFIED_RELAY_PIN >= 0
    digitalWrite(VERIFIED_RELAY_PIN, (ACTIVE_LOW ? !on : on) ? HIGH : LOW);
#endif
}

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, relayOn ? TFT_RED : TFT_DARKGREY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, relayOn ? TFT_RED : TFT_DARKGREY);
    M5.Display.setCursor(8, 7);
    M5.Display.printf("RELAY CONTROLLER  |  %s", relayOn ? "ENERGIZED" : "SAFE OFF");

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(relayOn ? TFT_RED : TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(18, 42);
    M5.Display.println(relayOn ? "LOAD ON" : "LOAD OFF");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(12, 92);
    M5.Display.println("LOW-VOLTAGE DC TEST LOADS ONLY!");
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 112);
    M5.Display.println("BtnA: Toggle (1s anti-chatter lock)");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
#if VERIFIED_RELAY_PIN >= 0
    // Pre-load OFF level before setting OUTPUT to prevent boot click
    digitalWrite(VERIFIED_RELAY_PIN, ACTIVE_LOW ? HIGH : LOW);
    pinMode(VERIFIED_RELAY_PIN, OUTPUT);
#endif
    M5.Display.setRotation(1);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed() && (millis() - lastToggle >= 1000)) {
        lastToggle = millis();
        relayOn = !relayOn;
        applyRelay(relayOn);
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP56_Relay_Safety
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Writing `digitalWrite()` **before** `pinMode(OUTPUT)` prevents a brief relay click on ESP32 power-up.
- The 1-second anti-chatter lock protects mechanical relay contacts from arcing during frantic button taps.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why do bare relay coils need a flyback diode and transistor/optocoupler instead of plugging straight into an ESP32-S3 GPIO pin?"
- **Verify Against Real Hardware:** Test with an isolated Grove Relay driving a 5V desk fan or LED indicator before anything higher-current.
- **Interactive YouTube Challenge:** Add an automatic max-ON watchdog (e.g., force OFF after 30 minutes).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP57.

---

[⬅️ EP55](episode_55_notes.md) | [🏠 Home](../README.md) | [EP57 ➡️](episode_57_notes.md)
