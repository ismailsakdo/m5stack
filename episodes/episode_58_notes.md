[⬅️ EP57](episode_57_notes.md) | [🏠 Home](../README.md) | [EP59 ➡️](episode_59_notes.md)

# EP58: NeoPixel / WS2812 RGB LED Strip Status Indicator (Current Limits)

> Drive addressable WS2812B LEDs using `Adafruit_NeoPixel` while enforcing a safe brightness cap (`<= 50/255`) to keep current modest.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP58_NeoPixel_RGB/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Calculate worst-case NeoPixel draw (`60 mA` per LED at full white!).
- Build clean status scenes: OK (green), WARN (amber), ALERT (red), Chase.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP58_NeoPixel_RGB/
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
    adafruit/Adafruit NeoPixel@^1.12.3
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <Adafruit_NeoPixel.h>

#define VERIFIED_LED_PIN -1
const int NUM_LEDS = 8;
#if VERIFIED_LED_PIN >= 0
Adafruit_NeoPixel strip(NUM_LEDS, VERIFIED_LED_PIN, NEO_GRB + NEO_KHZ800);
#endif

int scene = 0;
const char* sceneNames[] = {"GREEN (OK)", "AMBER (WARN)", "RED (ALERT)", "OFF"};
uint32_t colors[] = {0x00FF00, 0xFFA500, 0xFF0000, 0x000000};

void applyScene() {
#if VERIFIED_LED_PIN >= 0
    for (int i = 0; i < NUM_LEDS; i++) strip.setPixelColor(i, colors[scene]);
    strip.show();
#endif
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 24);
    M5.Display.println("NeoPixel Status");
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 62);
    M5.Display.println(sceneNames[scene]);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(12, 106);
    M5.Display.println("Brightness capped @ 40/255 | BtnA: Next");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    M5.Display.setRotation(1);
#if VERIFIED_LED_PIN >= 0
    strip.begin();
    strip.setBrightness(40); // Safe current limit for Grove power!
    strip.show();
#endif
    applyScene();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) { scene = (scene + 1) % 4; applyScene(); }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP58_NeoPixel_RGB
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- 8 LEDs at full brightness white pull `8 × 60mA ≈ 480 mA` — capping brightness at `40/255` drops that under ~`75 mA` safely!
- Always match `NEO_GRB` vs `NEO_RGB` if red and green appear swapped on your strip.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How many amps does a 30-LED WS2812B strip pull at full white brightness (`255,255,255`)? Suggest power-injection guidelines."
- **Verify Against Real Hardware:** Set `VERIFIED_LED_PIN`, confirm colors match labels (`GREEN`, `AMBER`, `RED`), and check warmth after 2 minutes.
- **Interactive YouTube Challenge:** Sync LED strip color automatically to the microphone dBFS level (EP22)!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP59.

---

[⬅️ EP57](episode_57_notes.md) | [🏠 Home](../README.md) | [EP59 ➡️](episode_59_notes.md)
