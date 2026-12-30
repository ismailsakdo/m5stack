[⬅️ EP96](episode_96_notes.md) | [🏠 Home](../README.md) | [EP98 ➡️](episode_98_notes.md)

# EP97: Power Profiling & Battery-Aware Duty Cycling

> Build smart battery-aware firmware that dims the screen and slows sampling when Li-Po drops below 40% and 20%!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP97_Power_Duty_Cycling/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Switch dynamically between `NORMAL`, `ECO`, and `SURVIVAL` power profiles.
- Estimate battery runtime crudely from active vs sleep duty cycle.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP97_Power_Duty_Cycling/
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

enum class PowerTier { NORMAL, ECO, SURVIVAL };

PowerTier selectTier(int pct) {
    if (pct >= 40) return PowerTier::NORMAL;
    if (pct >= 20) return PowerTier::ECO;
    return PowerTier::SURVIVAL;
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    int pct = M5.Power.getBatteryLevel();
    static int simPct = -1;
    if (M5.BtnA.wasPressed()) simPct = (simPct < 0) ? 35 : (simPct == 35 ? 12 : -1);
    int effective = (simPct >= 0) ? simPct : pct;

    PowerTier tier = selectTier(effective);
    uint8_t bri = (tier == PowerTier::NORMAL) ? 180 : (tier == PowerTier::ECO ? 70 : 25);
    uint32_t periodMs = (tier == PowerTier::NORMAL) ? 250 : (tier == PowerTier::ECO ? 1000 : 3000);
    const char* name = (tier == PowerTier::NORMAL) ? "NORMAL" : (tier == PowerTier::ECO ? "ECO SAVE" : "SURVIVAL");
    uint16_t col = (tier == PowerTier::NORMAL) ? TFT_GREEN : (tier == PowerTier::ECO ? TFT_YELLOW : TFT_RED);

    M5.Display.setBrightness(bri);
    if (tier == PowerTier::SURVIVAL) M5.Power.setExtOutput(false);

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(col, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.printf("TIER: %s", name);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 58);
    M5.Display.printf("Batt: %d%% %s | Bri: %u | Rate: %lums",
        effective, (simPct >= 0 ? "(SIM)" : "(LIVE)"), bri, (unsigned long)periodMs);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 102);
    M5.Display.println("BtnA: Cycle Real -> 35% -> 12% Test");
    delay(periodMs);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP97_Power_Duty_Cycling
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Adding a `BtnA` battery simulation override lets you test low-battery behavior immediately on camera without waiting 6 hours for discharge!
- Shutting off `setExtOutput(false)` in `SURVIVAL` protects the Li-Po from over-discharge caused by external sensors.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Estimate runtime of a 200mAh Li-Po cell if a node draws `80 mA` for 2 seconds per minute and `0.5 mA` in deep sleep for 58 seconds."
- **Verify Against Real Hardware:** Press `BtnA` to simulate `35%` (`ECO SAVE` dims screen) and `12%` (`SURVIVAL` dims low & disables Grove 5V).
- **Interactive YouTube Challenge:** Trigger automatic 60-second deep sleep once real battery dips below `10%`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP98.

---

[⬅️ EP96](episode_96_notes.md) | [🏠 Home](../README.md) | [EP98 ➡️](episode_98_notes.md)
