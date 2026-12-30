[⬅️ EP44](episode_44_notes.md) | [🏠 Home](../README.md) | [EP46 ➡️](episode_46_notes.md)

# EP45: Reading External Analog Sensors (ADC1 Safety & Voltage Dividers)

> Read calibrated millivolts (`analogReadMilliVolts`) from potentiometers or analog gas/soil sensors while avoiding Wi-Fi ADC2 conflicts.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP45_External_ADC_Analog/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Prefer `analogReadMilliVolts()` over raw 0–4095 counts for factory-calibrated voltage.
- Choose **ADC1** pins only whenever Wi-Fi will be turned on in Phase 4.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP45_External_ADC_Analog/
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

// Must be a verified 3.3V-safe ADC1 GPIO on ESP32-S3!
#define VERIFIED_ADC1_PIN -1

float smoothMv = 0.0f;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    M5.Display.setRotation(1);
#if VERIFIED_ADC1_PIN >= 0
    analogReadResolution(12);
    analogSetAttenuation(ADC_11db); // Full ~0-3.1V linear range
#endif
}

void loop() {
    M5.update();
    uint32_t mv = 0;
    int raw = 0;
#if VERIFIED_ADC1_PIN >= 0
    raw = analogRead(VERIFIED_ADC1_PIN);
    mv = analogReadMilliVolts(VERIFIED_ADC1_PIN);
#endif
    smoothMv = 0.85f * smoothMv + 0.15f * mv;

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 12);
    M5.Display.println("ANALOG ADC1 MONITOR (Max 3.3V!)");

    M5.Display.setTextSize(3);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(12, 40);
    M5.Display.printf("%.0f mV", smoothMv);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 86);
    M5.Display.printf("Raw 12-bit: %d / 4095", raw);
    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(12, 112);
    M5.Display.println("Use resistor divider for 5V sensors!");
    delay(80);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP45_External_ADC_Analog
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- ESP32 ADC2 pins cannot be used while Wi-Fi is active — sticking to ADC1 pins (`GPIO 1–10` on ESP32-S3, verified on your board!) future-proofs your IoT builds.
- A 5V analog sensor (like MiCS/MQ gas modules) requires a voltage divider (e.g., 10kΩ + 20kΩ) before touching any ESP32-S3 pin.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Calculate the output voltage of a 5.0V sensor connected through a resistor divider with `R1 = 10k` (top) and `R2 = 15k` (to GND). Is it safe for ESP32-S3?"
- **Verify Against Real Hardware:** Measure the sensor output with a multimeter before connecting it to `VERIFIED_ADC1_PIN`.
- **Interactive YouTube Challenge:** Map `0–3000 mV` onto a visual dial bar graph using `M5Canvas`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP46.

---

[⬅️ EP44](episode_44_notes.md) | [🏠 Home](../README.md) | [EP46 ➡️](episode_46_notes.md)
