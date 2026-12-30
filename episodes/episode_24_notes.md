[⬅️ EP23](episode_23_notes.md) | [🏠 Home](../README.md) | [EP25 ➡️](episode_25_notes.md)

# EP24: Sound-Activated Clap Switch with Cooldown Timer

> Detect sharp acoustic spikes (claps) while rejecting steady room chatter using spike-vs-ambient delta and a cooldown debounce.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP24_Clap_Switch/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Track a slow ambient baseline alongside instantaneous peak energy.
- Trigger a visual virtual-lamp toggle only on sharp transient claps.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP24_Clap_Switch/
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

static constexpr size_t SAMPLES = 256;
int16_t buf[SAMPLES];
bool lampOn = false;
float ambient = 150.0f;
uint32_t lastClap = 0;

void render(float env) {
    uint16_t bg = lampOn ? TFT_YELLOW : TFT_BLACK;
    uint16_t fg = lampOn ? TFT_BLACK : TFT_WHITE;
    M5.Display.fillScreen(bg);
    M5.Display.setTextSize(3);
    M5.Display.setTextColor(fg, bg);
    M5.Display.setCursor(18, 28);
    M5.Display.println(lampOn ? "LAMP ON" : "LAMP OFF");

    M5.Display.setTextSize(1);
    M5.Display.setCursor(18, 82);
    M5.Display.printf("Spike: %.0f | Ambient: %.0f", env, ambient);
    M5.Display.setCursor(18, 106);
    M5.Display.println("Clap once to toggle (400ms cooldown)");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Speaker.end();
    M5.Mic.begin();
    render(0);
}

void loop() {
    M5.update();
    if (!M5.Mic.record(buf, SAMPLES, 16000)) return;

    int32_t peak = 0;
    for (size_t i = 0; i < SAMPLES; i++) {
        int32_t a = abs((int)buf[i]);
        if (a > peak) peak = a;
    }

    bool clap = (peak > ambient * 6.0f && peak > 4500) && (millis() - lastClap > 400);
    if (clap) {
        lampOn = !lampOn;
        lastClap = millis();
        render(peak);
    } else {
        // Slowly adapt baseline only on non-clap frames
        ambient = 0.96f * ambient + 0.04f * min((float)peak, 2000.0f);
    }
    if (M5.BtnA.wasPressed()) { lampOn = !lampOn; render(peak); }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP24_Clap_Switch
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using a relative multiplier (`peak > ambient * 6.0f`) lets the switch adapt between a silent bedroom and a noisy classroom.
- The 400ms cooldown prevents room echoes of a single clap from immediately toggling the lamp back off.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Upgrade this single-clap detector into a **double-clap** detector (two claps spaced 150ms–650ms apart) using a small state machine."
- **Verify Against Real Hardware:** Test normal talking (should NOT toggle) vs one sharp clap (toggles reliably).
- **Interactive YouTube Challenge:** Connect this toggle flag to a Grove LED module later in Phase 3 (EP44).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP25.

---

[⬅️ EP23](episode_23_notes.md) | [🏠 Home](../README.md) | [EP25 ➡️](episode_25_notes.md)
