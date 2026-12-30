[⬅️ EP37](episode_37_notes.md) | [🏠 Home](../README.md) | [EP39 ➡️](episode_39_notes.md)

# EP38: Digital Spirit Level with Live Bubble Sprite

> Build a super-visual carpenter's bubble level on the StickS3 screen that turns bright green when dead flat within ±1.5°.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP38_Spirit_Level/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Map tilt angles smoothly onto circular bubble pixel coordinates.
- Highlight dead-level accuracy visually using threshold colors.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP38_Spirit_Level/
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

float sx = 0, sy = 0;
M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
}

void loop() {
    M5.update();
    float ax, ay, az;
    M5.Imu.update();
    M5.Imu.getAccel(&ax, &ay, &az);

    float pitch = atan2f(-ax, sqrtf(ay * ay + az * az)) * 180.0f / PI;
    float roll  = atan2f(ay, az) * 180.0f / PI;

    sx = 0.8f * sx + 0.2f * constrain(roll, -30.0f, 30.0f);
    sy = 0.8f * sy + 0.2f * constrain(pitch, -30.0f, 30.0f);

    bool level = (fabsf(pitch) < 1.5f && fabsf(roll) < 1.5f);
    int cx = 120, cy = 67;
    int bx = cx + (int)(sx * 1.6f);
    int by = cy + (int)(sy * 1.6f);

    spr.fillSprite(TFT_BLACK);
    spr.drawCircle(cx, cy, 52, TFT_DARKGREY);
    spr.drawCircle(cx, cy, 14, level ? TFT_GREEN : TFT_WHITE);
    spr.drawFastHLine(cx - 58, cy, 116, TFT_DARKGREY);
    spr.drawFastVLine(cx, cy - 58, 116, TFT_DARKGREY);

    spr.fillCircle(bx, by, 10, level ? TFT_GREEN : TFT_YELLOW);

    spr.setTextSize(1);
    spr.setTextColor(level ? TFT_GREEN : TFT_CYAN, TFT_BLACK);
    spr.setCursor(8, 8);
    spr.printf("P:%+4.1f", pitch);
    spr.setCursor(184, 8);
    spr.printf("R:%+4.1f", roll);
    if (level) {
        spr.setCursor(8, 118);
        spr.print("LEVEL!");
    }
    spr.pushSprite(0, 0);
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP38_Spirit_Level
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `constrain(..., -30, 30)` keeps the bubble inside the outer target ring even when tilted sharply.
- Depending on your unit's physical orientation, you may flip the sign of `sx` or `sy` so the bubble slides uphill like a real water level!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Check whether the bubble moves *toward the higher side* (like a real air bubble) or *toward the lower side* (like a marble), and tell me which sign to invert."
- **Verify Against Real Hardware:** Set the StickS3 flat on a wooden desk and verify the crosshair turns bright green (`LEVEL!`).
- **Interactive YouTube Challenge:** Play a gentle chime once when entering the `LEVEL!` zone.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP39.

---

[⬅️ EP37](episode_37_notes.md) | [🏠 Home](../README.md) | [EP39 ➡️](episode_39_notes.md)
