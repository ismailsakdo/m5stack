[⬅️ EP04](episode_4_notes.md) | [🏠 Home](../README.md) | [EP06 ➡️](episode_6_notes.md)

# EP05: Power Management, Battery Level & Charging Status

> Build a live battery telemetry widget showing percentage, voltage (mV), charging state, and a color-coded bar.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP05_Battery_Power/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Read battery percentage (`getBatteryLevel()`), millivolts (`getBatteryVoltage()`), and charge state.
- Draw a dynamic battery icon that shifts green → yellow → red.
- Avoid guessing PMIC registers by using `M5.Power` safely.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP05_Battery_Power/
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

uint32_t lastRead = 0;

void drawBattery(int level, int mv, int chgState) {
    M5.Display.fillScreen(TFT_BLACK);

    uint16_t color = TFT_GREEN;
    if (level < 20) color = TFT_RED;
    else if (level < 50) color = TFT_YELLOW;

    // Battery body outline
    M5.Display.drawRoundRect(20, 20, 120, 48, 6, TFT_WHITE);
    M5.Display.fillRect(140, 34, 8, 20, TFT_WHITE);

    int clamped = constrain(level, 0, 100);
    int fillW = map(clamped, 0, 100, 0, 112);
    if (fillW > 0) M5.Display.fillRoundRect(24, 24, fillW, 40, 4, color);

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(160, 35);
    if (level < 0) M5.Display.print("N/A");
    else M5.Display.printf("%d%%", clamped);

    M5.Display.setTextSize(1);
    M5.Display.setCursor(20, 86);
    M5.Display.printf("Voltage: %d mV (%.2f V)", mv, mv / 1000.0f);

    const char* status = "Unknown";
    if (chgState == (int)m5::Power_Class::is_charging) status = "CHARGING";
    else if (chgState == (int)m5::Power_Class::is_discharging) status = "DISCHARGING";

    M5.Display.setCursor(20, 106);
    M5.Display.setTextColor(color, TFT_BLACK);
    M5.Display.printf("State: %s", status);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    drawBattery(M5.Power.getBatteryLevel(), M5.Power.getBatteryVoltage(), (int)M5.Power.isCharging());
}

void loop() {
    M5.update();
    if (millis() - lastRead >= 1000 || M5.BtnA.wasPressed()) {
        drawBattery(M5.Power.getBatteryLevel(), M5.Power.getBatteryVoltage(), (int)M5.Power.isCharging());
        lastRead = millis();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP05_Battery_Power
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Li-Po percentage is estimated from cell voltage (roughly 3.3V empty to 4.2V full), so unplugging USB drops voltage briefly under load.
- Comparing `isCharging()` against `m5::Power_Class::is_charging` avoids treating `charge_unknown` (`2`) as `true`.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does a raw C++ `if (M5.Power.isCharging())` check produce a subtle bug when the enum returns `charge_unknown = 2`? Rewrite it safely."
- **Verify Against Real Hardware:** Unplug USB-C briefly (if charged) and observe voltage drop and state change from `CHARGING` to `DISCHARGING`. Plug back in and confirm recovery.
- **Interactive YouTube Challenge:** Print a serial CSV row (`ms,level,mv,state`) every 5 seconds so you can plot a real charge curve in Python or Excel.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP06.

---

[⬅️ EP04](episode_4_notes.md) | [🏠 Home](../README.md) | [EP06 ➡️](episode_6_notes.md)
