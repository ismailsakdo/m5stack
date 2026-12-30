[⬅️ EP18](episode_18_notes.md) | [🏠 Home](../README.md) | [EP20 ➡️](episode_20_notes.md)

# EP19: Ethical AI Code Review – Catching Hallucinated Pins & Bugs

> A dedicated interactive workshop comparing typical 'AI-slop' firmware mistakes against verified, clean `M5Unified` production code.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12–14 min |
| **Project Folder** | `M5StickS3_EP19_Ethical_AI_Code_Review/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Spot 4 classic AI hallucinations (legacy headers, blocking `delay()`, wrong `isCharging()` check, unguarded redraw flicker).
- Use a structured AI review prompt to audit your own sketches safely.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP19_Ethical_AI_Code_Review/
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

// INTENTIONALLY CLEAN "AFTER" VERSION — Compare against the 4 bugs below:
// Bug 1 (AI Slop): #include <M5StickCPlus.h>   -> Wrong legacy library!
// Bug 2 (AI Slop): delay(2000) in loop()       -> Blocks button events!
// Bug 3 (AI Slop): if (M5.Power.isCharging())  -> True on charge_unknown (2)!
// Bug 4 (AI Slop): fillScreen() every loop     -> Severe TFT flicker!

uint32_t lastUpdate = 0;
int lastBatt = -99;
int lastChg = -99;

void drawDashboard(int batt, int chg) {
    M5.Display.fillRect(0, 26, 240, 109, TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(12, 38);
    M5.Display.printf("Batt: %d%%", batt);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 74);
    const char* s = (chg == (int)m5::Power_Class::is_charging) ? "Charging"
                  : (chg == (int)m5::Power_Class::is_discharging) ? "Discharging"
                  : "Unknown";
    M5.Display.printf("Power State: %s", s);
    M5.Display.setCursor(12, 102);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.println("BtnA: Force Refresh (Non-Blocking)");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 24, TFT_DARKGREEN);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_DARKGREEN);
    M5.Display.setCursor(10, 8);
    M5.Display.println("EP19: AUDITED M5UNIFIED FIRMWARE");
}

void loop() {
    M5.update();
    bool force = M5.BtnA.wasPressed();

    if (force || millis() - lastUpdate >= 1000) {
        lastUpdate = millis();
        int batt = M5.Power.getBatteryLevel();
        int chg = (int)M5.Power.isCharging();
        if (force || batt != lastBatt || chg != lastChg) {
            lastBatt = batt;
            lastChg = chg;
            drawDashboard(batt, chg);
        }
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP19_Ethical_AI_Code_Review
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Dirty-flag rendering (`batt != lastBatt || chg != lastChg`) updates pixels only when values actually change.
- Every bug listed at the top comes from real-world beginner prompts where LLMs mix up legacy `M5StickC` and modern `M5Unified`.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Act as a strict embedded C++ code reviewer for ESP32-S3 (`M5Unified`). Flag any legacy headers, blocking delays, raw unverified GPIO pins, enum bugs, or unnecessary redraws. Return a numbered checklist only."
- **Verify Against Real Hardware:** Paste a deliberately buggy snippet into your AI assistant using the prompt above and see if it catches all 4 issues.
- **Interactive YouTube Challenge:** Ask your viewers in YouTube comments to share the weirdest AI pin hallucination they hit on ESP32!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP20.

---

[⬅️ EP18](episode_18_notes.md) | [🏠 Home](../README.md) | [EP20 ➡️](episode_20_notes.md)
