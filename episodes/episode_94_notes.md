[⬅️ EP93](episode_93_notes.md) | [🏠 Home](../README.md) | [EP95 ➡️](episode_95_notes.md)

# EP94: Building a Bare-Metal Multi-Class Softmax Classifier (`weights.h`)

> Classify StickS3 posture cleanly into 3 states (`FLAT`, `UPRIGHT`, `TILTED`) using matrix-vector multiplication + numerically stable Softmax!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP94_BareMetal_Logistic_Classifier/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement 3-class linear scoring (`W * x + b`) + Softmax in plain C++.
- Show class probability bars live on screen.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP94_BareMetal_Logistic_Classifier/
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

const char* CLASSES[3] = {"FLAT", "UPRIGHT", "TILTED"};
// Hand-crafted/exportable 3x3 weights over [ax, ay, az]
const float W[3][3] = {
    { 0.0f,  0.0f,  4.0f},  // FLAT -> az ~ 1g
    { 0.0f,  4.0f,  0.0f},  // UPRIGHT -> ay ~ 1g
    { 4.0f,  0.0f,  0.0f}   // TILTED -> ax ~ 1g
};
const float B[3] = {-1.0f, -1.0f, -1.0f};

void softmax3(const float z[3], float p[3]) {
    float mx = max(z[0], max(z[1], z[2]));
    float sum = 0.0f;
    for (int i = 0; i < 3; i++) { p[i] = expf(z[i] - mx); sum += p[i]; }
    for (int i = 0; i < 3; i++) p[i] /= sum;
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    float x[3] = {fabsf(ax), fabsf(ay), fabsf(az)};
    float z[3], p[3];
    for (int c = 0; c < 3; c++) {
        z[c] = B[c] + W[c][0]*x[0] + W[c][1]*x[1] + W[c][2]*x[2];
    }
    softmax3(z, p);

    int best = 0;
    for (int i = 1; i < 3; i++) if (p[i] > p[best]) best = i;

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 10);
    M5.Display.printf("PRED: %s", CLASSES[best]);

    for (int i = 0; i < 3; i++) {
        int y = 44 + i * 28;
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.setCursor(10, y + 4);
        M5.Display.printf("%-8s", CLASSES[i]);
        M5.Display.drawRect(66, y, 130, 16, TFT_DARKGREY);
        M5.Display.fillRect(68, y + 2, (int)(p[i] * 126), 12, i == best ? TFT_GREEN : TFT_BLUE);
        M5.Display.setCursor(202, y + 4);
        M5.Display.printf("%2.0f%%", p[i] * 100.0f);
    }
    delay(80);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP94_BareMetal_Logistic_Classifier
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Subtracting `mx` before `expf()` prevents floating-point `inf`/`NaN` overflow in Softmax!
- This exact matrix-vector kernel generalizes straight to any `N_IN × N_CLASSES` linear head exported from Python.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Check what happens to `CLASSES[best]` when `ax, ay, az` are all `0.57g` (45° diagonal). Suggest adding a confidence threshold (`p[best] < 0.55 -> UNCERTAIN`)."
- **Verify Against Real Hardware:** Rotate the StickS3 flat, upright, and sideways — verify each horizontal bar snaps smoothly toward `80%+`.
- **Interactive YouTube Challenge:** Display `UNCERTAIN` whenever top probability falls below `60%`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP95.

---

[⬅️ EP93](episode_93_notes.md) | [🏠 Home](../README.md) | [EP95 ➡️](episode_95_notes.md)
