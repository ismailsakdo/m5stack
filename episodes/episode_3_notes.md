[⬅️ EP02](episode_2_notes.md) | [🏠 Home](../README.md) | [EP04 ➡️](episode_4_notes.md)

# EP03: Drawing Shapes, Sprites (`M5Canvas`), and Flicker-Free UI

> Build smooth animations without flashing by drawing shapes into an off-screen `M5Canvas` buffer and pushing it in one frame.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10–12 min |
| **Project Folder** | `M5StickS3_EP03_Shapes_and_Sprites/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Draw geometric primitives: `fillRoundRect`, `fillCircle`, `drawLine`, and `fillTriangle`.
- Create an off-screen `M5Canvas` sprite matching the screen dimensions.
- Measure real FPS and understand why direct `fillScreen()` flickers.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP03_Shapes_and_Sprites/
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

M5Canvas canvas(&M5.Display);
float ballX = 40, ballY = 67;
float vx = 2.6f, vy = 1.9f;
const int radius = 10;
uint32_t frameCount = 0;
uint32_t fpsTimer = 0;
uint32_t currentFps = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    canvas.createSprite(M5.Display.width(), M5.Display.height());
    fpsTimer = millis();
}

void loop() {
    M5.update();

    ballX += vx;
    ballY += vy;
    if (ballX - radius <= 2 || ballX + radius >= canvas.width() - 2) vx = -vx;
    if (ballY - radius <= 22 || ballY + radius >= canvas.height() - 2) vy = -vy;

    // 1. Draw everything to off-screen RAM buffer
    canvas.fillSprite(TFT_BLACK);
    canvas.fillRoundRect(0, 0, canvas.width(), 20, 4, TFT_NAVY);
    canvas.setTextSize(1);
    canvas.setTextColor(TFT_WHITE, TFT_NAVY);
    canvas.setCursor(8, 6);
    canvas.printf("Sprite Demo  |  %lu FPS", (unsigned long)currentFps);

    canvas.drawRect(1, 21, canvas.width() - 2, canvas.height() - 22, TFT_DARKGREY);
    canvas.fillCircle((int)ballX, (int)ballY, radius, TFT_CYAN);
    canvas.drawCircle((int)ballX, (int)ballY, radius + 3, TFT_GREEN);

    // 2. Push complete frame in one SPI transfer
    canvas.pushSprite(0, 0);

    frameCount++;
    if (millis() - fpsTimer >= 1000) {
        currentFps = frameCount;
        frameCount = 0;
        fpsTimer = millis();
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP03_Shapes_and_Sprites
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `M5Canvas` allocates a RAM framebuffer (`240 x 135 x 2 bytes ≈ 64.8 KB`). Because ESP32-S3 has plenty of RAM + PSRAM, this is effortless.
- Drawing shapes off-screen and calling `pushSprite(0, 0)` eliminates the blank black flash between clearing and redrawing.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How much RAM does an `M5Canvas` sprite of size `240x135` use at 16-bit color depth vs 8-bit (`setColorDepth(8)`)? Show the math and explain when 8-bit helps."
- **Verify Against Real Hardware:** Observe the FPS readout on screen. Toggle `canvas.setColorDepth(8)` in `setup()` and measure whether FPS rises or color banding appears.
- **Interactive YouTube Challenge:** Add a second bouncing ball (orange) and pause/resume movement when `BtnA` is pressed.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP04.

---

[⬅️ EP02](episode_2_notes.md) | [🏠 Home](../README.md) | [EP04 ➡️](episode_4_notes.md)
