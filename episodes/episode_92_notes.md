[⬅️ EP91](episode_91_notes.md) | [🏠 Home](../README.md) | [EP93 ➡️](episode_93_notes.md)

# EP92: Rule-Based vs Z-Score Anomaly Detection (On-Device Alerts)

> Flag abnormal vibration or shock spikes automatically using an online statistical **Z-Score** ($z = |x - \mu| / \sigma$) calibrated right on the StickS3!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP92_ZScore_Anomaly/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Calibrate baseline mean ($\mu$) and standard deviation ($\sigma$) on `BtnA`.
- Trigger anomaly alerts cleanly whenever $|z| > 3.0$.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP92_ZScore_Anomaly/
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

float mu = 1.00f, sigma = 0.05f;
bool calibrated = false;

void calibrateBaseline() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 46);
    M5.Display.println("Calibrating...");
    double s1 = 0, s2 = 0;
    const int N = 50;
    for (int i = 0; i < N; i++) {
        float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
        float m = sqrtf(ax*ax + ay*ay + az*az);
        s1 += m; s2 += (double)m * m;
        delay(20);
    }
    mu = s1 / N;
    double var = max(0.0001, (s2 / N) - (mu * mu));
    sigma = max(0.02f, (float)sqrt(var));
    calibrated = true;
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    calibrateBaseline();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) calibrateBaseline();

    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    float mag = sqrtf(ax*ax + ay*ay + az*az);
    float z = fabsf(mag - mu) / sigma;
    bool anom = (z > 3.0f);

    M5.Display.fillScreen(anom ? TFT_MAROON : TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(anom ? TFT_YELLOW : TFT_GREEN, anom ? TFT_MAROON : TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println(anom ? "ANOMALY (>3s)!" : "NORMAL BASELINE");

    M5.Display.setTextSize(3);
    M5.Display.setCursor(10, 52);
    M5.Display.printf("Z = %.2f", z);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, anom ? TFT_MAROON : TFT_BLACK);
    M5.Display.setCursor(10, 100);
    M5.Display.printf("mu=%.2fg sig=%.2fg | BtnA: Recal", mu, sigma);
    delay(80);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP92_ZScore_Anomaly
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Clamping `sigma >= 0.02f` prevents division-by-zero or hyper-sensitive false alarms when resting on a rock-solid concrete desk.
- Before deploying heavy neural nets, always benchmark against interpretable statistical baselines like Z-Score!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Explain Welford's online algorithm for updating mean and variance continuously without storing all past samples."
- **Verify Against Real Hardware:** Keep StickS3 flat during calibration (`NORMAL`), then tap the table gently to watch `Z` jump past `3.0`!
- **Interactive YouTube Challenge:** Display a running anomaly counter that persists across loops.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP93.

---

[⬅️ EP91](episode_91_notes.md) | [🏠 Home](../README.md) | [EP93 ➡️](episode_93_notes.md)
