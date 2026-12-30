[⬅️ EP39](episode_39_notes.md) | [🏠 Home](../README.md) | [EP41 ➡️](episode_41_notes.md)

# EP40: Phase 2 Capstone – Pocket Sensor & Media Multi-Tool

> Unite all built-in StickS3 sensors into one switchable multi-tool: Sound Meter (dBFS), Spirit Level, Step Counter, and Tone Test.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 15 min |
| **Project Folder** | `M5StickS3_EP40_Phase2_Capstone/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Properly arbitrate Mic vs Speaker lifecycle when switching tool modes.
- Combine audio, motion, battery, and sprite rendering seamlessly.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP40_Phase2_Capstone/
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
#include <math.h>

enum Tool { TOOL_DB, TOOL_LEVEL, TOOL_STEPS, TOOL_TONE };
Tool tool = TOOL_DB;
int16_t micBuf[256];
uint32_t steps = 0, lastStep = 0;
bool wasHigh = false;
M5Canvas spr(&M5.Display);

void enterTool(Tool t) {
    tool = t;
    if (t == TOOL_DB) {
        M5.Speaker.stop();
        M5.Speaker.end();
        M5.Mic.begin();
    } else if (t == TOOL_TONE) {
        M5.Mic.end();
        M5.Speaker.begin();
        M5.Speaker.setVolume(64);
    } else {
        M5.Speaker.stop();
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    enterTool(TOOL_DB);
}

void loop() {
    M5.update();
    if (M5.BtnB.wasPressed()) enterTool((Tool)(((int)tool + 1) % 4));

    spr.fillSprite(TFT_BLACK);
    spr.fillRect(0, 0, 240, 20, TFT_NAVY);
    spr.setTextSize(1);
    spr.setTextColor(TFT_WHITE, TFT_NAVY);
    spr.setCursor(8, 6);
    spr.printf("MULTI-TOOL | B:Next | %d%%", M5.Power.getBatteryLevel());

    if (tool == TOOL_DB) {
        float dbfs = -70.0f;
        if (M5.Mic.record(micBuf, 256, 16000)) {
            double sq = 0;
            for (int i = 0; i < 256; i++) sq += (double)micBuf[i] * micBuf[i];
            float rms = sqrt(sq / 256.0);
            dbfs = constrain((rms > 1) ? 20.0f * log10f(rms / 32768.0f) : -70.0f, -70.0f, 0.0f);
        }
        spr.setTextSize(3); spr.setTextColor(TFT_GREEN, TFT_BLACK);
        spr.setCursor(14, 42); spr.printf("%.1f dBFS", dbfs);
        int w = constrain(map((int)dbfs, -70, 0, 0, 212), 0, 212);
        spr.drawRect(14, 92, 212, 18, TFT_WHITE);
        spr.fillRect(16, 94, max(0, w - 4), 14, TFT_CYAN);
    } else if (tool == TOOL_LEVEL) {
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        float p = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;
        float r = atan2f(ay, az) * 180.0f / PI;
        spr.drawCircle(120, 76, 40, TFT_DARKGREY);
        spr.drawCircle(120, 76, 10, (fabsf(p) < 2 && fabsf(r) < 2) ? TFT_GREEN : TFT_WHITE);
        spr.fillCircle(120 + (int)constrain(r, -25, 25), 76 + (int)constrain(p, -25, 25), 7, TFT_YELLOW);
    } else if (tool == TOOL_STEPS) {
        if (M5.BtnA.wasPressed()) steps = 0;
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        float dyn = fabsf(sqrtf(ax * ax + ay * ay + az * az) - 1.0f);
        if (dyn > 0.38f && !wasHigh && millis() - lastStep > 280) { steps++; lastStep = millis(); wasHigh = true; }
        else if (dyn < 0.2f) wasHigh = false;
        spr.setTextSize(4); spr.setTextColor(TFT_ORANGE, TFT_BLACK);
        spr.setCursor(18, 48); spr.printf("%lu steps", (unsigned long)steps);
        spr.setTextSize(1); spr.setCursor(18, 108); spr.print("BtnA: Reset counter");
    } else if (tool == TOOL_TONE) {
        spr.setTextSize(2); spr.setTextColor(TFT_CYAN, TFT_BLACK);
        spr.setCursor(14, 48); spr.println("Speaker Test Ready");
        spr.setTextSize(1); spr.setCursor(14, 88); spr.println("Press BtnA for 1kHz Safe Tone");
        if (M5.BtnA.wasPressed()) M5.Speaker.tone(1000, 200);
    }

    spr.pushSprite(0, 0);
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP40_Phase2_Capstone
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `enterTool()` enforces clean peripheral ownership — guaranteeing zero conflict between `M5.Mic` and `M5.Speaker` when rotating across modes.
- Running this multi-tool showcases every built-in StickS3 input/output before adding external Grove hardware in Phase 3!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I split these 4 tools cleanly into `include/tools.h` and `src/tools.cpp` so `main.cpp` stays under 40 lines?"
- **Verify Against Real Hardware:** Cycle through all 4 tools twice in a row and confirm the Sound Meter still reads live audio right after leaving the Speaker Test!
- **Interactive YouTube Challenge:** Add a brief beep when returning to `TOOL_TONE` and show an uptime clock on screen.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP41.

---

[⬅️ EP39](episode_39_notes.md) | [🏠 Home](../README.md) | [EP41 ➡️](episode_41_notes.md)
