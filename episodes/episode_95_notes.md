[⬅️ EP94](episode_94_notes.md) | [🏠 Home](../README.md) | [EP96 ➡️](episode_96_notes.md)

# EP95: Running a Tiny Dense Neural Network (MLP Forward Pass & Timing)

> Execute a genuine 2-layer Dense Neural Network (`4 -> 6 ReLU -> 2 Sigmoid`) from scratch in pure C++ and benchmark exact microsecond latency!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP95_Tiny_Dense_MLP/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement dense layer dot-products + ReLU activation in < 25 lines of C++.
- Benchmark inference speed using `micros()` right on the ESP32-S3.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP95_Tiny_Dense_MLP/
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

// Toy 4 -> 6 (ReLU) -> 2 (Sigmoid) MLP skeleton (replace with exported Python weights!)
const float W1[6][4] = {
    { 0.5f,-0.2f, 0.8f, 0.1f}, {-0.4f, 0.9f, 0.1f,-0.3f},
    { 0.2f, 0.3f,-0.7f, 0.6f}, { 0.9f,-0.1f, 0.2f, 0.2f},
    {-0.3f, 0.4f, 0.5f,-0.5f}, { 0.1f,-0.8f, 0.3f, 0.7f}
};
const float B1[6] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
const float W2[2][6] = {
    { 0.6f, 0.2f,-0.4f, 0.7f, 0.1f,-0.2f},
    {-0.5f, 0.8f, 0.5f,-0.3f, 0.2f, 0.6f}
};
const float B2[2] = {-0.2f, -0.1f};

void mlpForward(const float x[4], float out[2]) {
    float h[6];
    for (int j = 0; j < 6; j++) {
        float acc = B1[j];
        for (int i = 0; i < 4; i++) acc += W1[j][i] * x[i];
        h[j] = (acc > 0.0f) ? acc : 0.0f; // ReLU
    }
    for (int k = 0; k < 2; k++) {
        float acc = B2[k];
        for (int j = 0; j < 6; j++) acc += W2[k][j] * h[j];
        out[k] = 1.0f / (1.0f + expf(-acc)); // Sigmoid
    }
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
}

void loop() {
    M5.update();
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    float mag = sqrtf(ax*ax + ay*ay + az*az);
    float x[4] = {ax, ay, az, mag - 1.0f};
    float y[2];

    uint32_t t0 = micros();
    mlpForward(x, y);
    uint32_t dt = micros() - t0;

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_PURPLE);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_PURPLE);
    M5.Display.setCursor(8, 7);
    M5.Display.printf("TINY MLP (4->6->2) | %lu us", (unsigned long)dt);

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 42);
    M5.Display.printf("Out[0]: %.3f", y[0]);
    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 74);
    M5.Display.printf("Out[1]: %.3f", y[1]);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(10, 112);
    M5.Display.println("Pure C++ floats | ~160 bytes weights");
    delay(120);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP95_Tiny_Dense_MLP
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Total model weight size = `(24 + 6 + 12 + 2) * 4 bytes = 176 bytes`! Compare that with a multi-hundred-KB inference framework.
- Every layer runs purely on stack arrays (`float h[6]`) with zero dynamic allocations.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Write a PyTorch/Keras export snippet that writes a trained `4 -> 6 -> 2` MLP straight into `W1`, `B1`, `W2`, `B2` C++ `constexpr` arrays."
- **Verify Against Real Hardware:** Observe microsecond timing (`us`) and tilt StickS3 to watch both neural outputs respond instantaneously.
- **Interactive YouTube Challenge:** Quantize `W1`/`W2` to `int8_t` with a scale factor and measure speedup!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP96.

---

[⬅️ EP94](episode_94_notes.md) | [🏠 Home](../README.md) | [EP96 ➡️](episode_96_notes.md)
