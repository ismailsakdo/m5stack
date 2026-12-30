[⬅️ EP43](episode_43_notes.md) | [🏠 Home](../README.md) | [EP45 ➡️](episode_45_notes.md)

# EP44: External Digital Outputs (LEDs, Buzzers & PWM Dimming via LEDC)

> Drive an external Grove LED unit smoothly with hardware PWM breathing (`ledc`) — no flickering software loops.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP44_External_Digital_PWM/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Configure ESP32-S3 LEDC PWM channel, frequency (`5000 Hz`), and 8-bit duty cycle.
- Note why `espressif32@6.12.0` uses `ledcSetup()` + `ledcAttachPin()` (Arduino v2.x API).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP44_External_Digital_PWM/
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

#define VERIFIED_EXT_OUT_PIN -1
const int PWM_CH = 1;
int duty = 0;
int step = 5;
bool breathe = true;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(12, 20);
    M5.Display.printf("PWM Duty: %d/255", duty);

    int bar = map(duty, 0, 255, 0, 212);
    M5.Display.drawRect(14, 58, 212, 20, TFT_WHITE);
    M5.Display.fillRect(16, 60, max(0, bar - 4), 16, TFT_ORANGE);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(14, 102);
    M5.Display.printf("Mode: %s | BtnA: Toggle Auto", breathe ? "BREATHE" : "MANUAL");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    M5.Display.setRotation(1);
#if VERIFIED_EXT_OUT_PIN >= 0
    ledcSetup(PWM_CH, 5000, 8);
    ledcAttachPin(VERIFIED_EXT_OUT_PIN, PWM_CH);
#endif
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) breathe = !breathe;
    if (!breathe && M5.BtnB.wasPressed()) duty = (duty + 51) % 256;

    if (breathe) {
        duty += step;
        if (duty >= 255 || duty <= 0) step = -step;
        duty = constrain(duty, 0, 255);
    }
#if VERIFIED_EXT_OUT_PIN >= 0
    ledcWrite(PWM_CH, duty);
#endif
    render();
    delay(25);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP44_External_Digital_PWM
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Arduino-ESP32 v2.x (`espressif32@6.12.0`) uses `ledcSetup` / `ledcAttachPin`, whereas Arduino-ESP32 v3.x merged them into `ledcAttach(pin, freq, res)`. Pinning versions avoids AI confusion!
- Always put a current-limiting resistor (220Ω–330Ω) in series with bare LEDs.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Spot the difference between Arduino-ESP32 v2.x and v3.x `ledc` PWM APIs. Which one matches `platform = espressif32@6.12.0`?"
- **Verify Against Real Hardware:** Watch the simulated bar smoothly breathe; set `VERIFIED_EXT_OUT_PIN` to breathe a real external LED module.
- **Interactive YouTube Challenge:** Use the live microphone dBFS level (EP22) to drive LED brightness proportionally!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP45.

---

[⬅️ EP43](episode_43_notes.md) | [🏠 Home](../README.md) | [EP45 ➡️](episode_45_notes.md)
