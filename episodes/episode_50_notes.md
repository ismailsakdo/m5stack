[⬅️ EP49](episode_49_notes.md) | [🏠 Home](../README.md) | [EP51 ➡️](episode_51_notes.md)

# EP50: Smoothing External Sensor Readings with Moving Average Filter

> Build a reusable circular-buffer Moving Average class to reject jittery spikes before displaying or logging data.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐ Beginner+ |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP50_Moving_Average_Filter/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Write a fixed-size `MovingAvg<N>` template with zero dynamic heap allocation.
- Compare noisy raw signals vs smoothed output side-by-side visually.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP50_Moving_Average_Filter/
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

template <int N>
class MovingAvg {
    float buf[N] = {0};
    int idx = 0;
    int count = 0;
    float sum = 0.0f;
public:
    float push(float v) {
        if (count == N) sum -= buf[idx];
        else count++;
        buf[idx] = v;
        sum += v;
        idx = (idx + 1) % N;
        return sum / count;
    }
};

MovingAvg<10> avg;
M5Canvas spr(&M5.Display);
float rawHist[120], filtHist[120];
int head = 0;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    for (int i = 0; i < 120; i++) rawHist[i] = filtHist[i] = 25.0f;
}

void loop() {
    M5.update();
    // Simulated noisy room temp (swap with real sensor read!)
    float base = 25.0f + sinf(millis() / 1500.0f) * 1.5f;
    float noise = ((int)(esp_random() % 200) - 100) / 80.0f;
    float raw = base + noise;
    float filt = avg.push(raw);

    rawHist[head] = raw;
    filtHist[head] = filt;
    head = (head + 1) % 120;

    spr.fillSprite(TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_ORANGE, TFT_BLACK);
    spr.setCursor(8, 6);
    spr.printf("RAW: %.2f C", raw);
    spr.setTextColor(TFT_GREEN, TFT_BLACK);
    spr.setCursor(116, 6);
    spr.printf("AVG(10): %.2f C", filt);

    for (int i = 1; i < 120; i++) {
        int a = (head + i - 1) % 120;
        int b = (head + i) % 120;
        int x1 = (i - 1) * 2, x2 = i * 2;
        int ry1 = constrain(120 - (int)((rawHist[a] - 20.0f) * 10.0f), 22, 128);
        int ry2 = constrain(120 - (int)((rawHist[b] - 20.0f) * 10.0f), 22, 128);
        int fy1 = constrain(120 - (int)((filtHist[a] - 20.0f) * 10.0f), 22, 128);
        int fy2 = constrain(120 - (int)((filtHist[b] - 20.0f) * 10.0f), 22, 128);
        spr.drawLine(x1, ry1, x2, ry2, TFT_ORANGE);
        spr.drawLine(x1, fy1, x2, fy2, TFT_GREEN);
    }
    spr.pushSprite(0, 0);
    delay(80);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP50_Moving_Average_Filter
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Tracking a running `sum` makes `push()` $O(1)$ constant time — even for large window sizes like `N=64`.
- Template class `MovingAvg<N>` reuses zero-allocation stack RAM cleanly.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare a Moving Average filter vs a Median Filter when a sensor occasionally outputs one massive glitch spike (`+999°C`)."
- **Verify Against Real Hardware:** Observe the orange raw trace jittering vs the smooth green `AVG(10)` curve tracking the underlying sine wave.
- **Interactive YouTube Challenge:** Feed real IMU acceleration or mic dBFS into `MovingAvg<10>`!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP51.

---

[⬅️ EP49](episode_49_notes.md) | [🏠 Home](../README.md) | [EP51 ➡️](episode_51_notes.md)
