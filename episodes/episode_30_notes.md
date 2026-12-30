[⬅️ EP29](episode_29_notes.md) | [🏠 Home](../README.md) | [EP31 ➡️](episode_31_notes.md)

# EP30: Audio + Visual Alarm Mini-Project (Timer with Chimes)

> Upgrade the EP08 timer with selectable quick presets (30s, 1m, 5m) and a pulsing red/white alert + chime alarm.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP30_Alarm_Timer/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Build a countdown alarm with pulsing visual + audio completion state.
- Silently dismiss the alarm immediately with any button press.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP30_Alarm_Timer/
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

const uint32_t presets[] = {15, 60, 300};
int pIdx = 0;
uint32_t remain = presets[0];
bool running = false;
bool alarming = false;
uint32_t lastTick = 0;
bool flashState = false;

void render() {
    uint16_t bg = (alarming && flashState) ? TFT_RED : TFT_BLACK;
    M5.Display.fillScreen(bg);
    M5.Display.setTextSize(4);
    M5.Display.setTextColor(TFT_WHITE, bg);
    M5.Display.setCursor(52, 34);
    M5.Display.printf("%02lu:%02lu", (unsigned long)(remain / 60), (unsigned long)(remain % 60));

    M5.Display.setTextSize(1);
    M5.Display.setCursor(12, 98);
    M5.Display.println(alarming ? "TIME UP! Press A or B to dismiss" : "A: Start/Pause  |  B: Preset (15s/1m/5m)");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Mic.end();
    M5.Speaker.begin();
    M5.Speaker.setVolume(72);
    render();
}

void loop() {
    M5.update();
    if (alarming) {
        if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed()) {
            alarming = false;
            running = false;
            remain = presets[pIdx];
            M5.Speaker.stop();
            render();
        } else if (millis() - lastTick >= 350) {
            lastTick = millis();
            flashState = !flashState;
            if (flashState) M5.Speaker.tone(1000, 180);
            render();
        }
        return;
    }

    if (M5.BtnA.wasPressed()) { running = !running; lastTick = millis(); }
    if (M5.BtnB.wasPressed() && !running) {
        pIdx = (pIdx + 1) % 3;
        remain = presets[pIdx];
        render();
    }
    if (running && millis() - lastTick >= 1000) {
        lastTick += 1000;
        if (remain > 0) {
            remain--;
            render();
        } else {
            alarming = true;
            lastTick = millis();
            render();
        }
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP30_Alarm_Timer
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Checking `if (alarming)` early in `loop()` gives the alarm crisp dismiss priority over preset switching.
- Pairing flashing screen + short beep pulses makes alerts accessible for noisy rooms.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I safely auto-shutoff the alarm beep after 30 seconds if nobody is in the room to dismiss it?"
- **Verify Against Real Hardware:** Run the `15s` preset and verify screen flash, audio alert, and instant silence on `BtnA`.
- **Interactive YouTube Challenge:** Use an `M5Canvas` sprite so the flashing digits don't redraw slowly.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP31.

---

[⬅️ EP29](episode_29_notes.md) | [🏠 Home](../README.md) | [EP31 ➡️](episode_31_notes.md)
