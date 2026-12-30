[⬅️ EP95](episode_95_notes.md) | [🏠 Home](../README.md) | [EP97 ➡️](episode_97_notes.md)

# EP96: Sensor Fusion Basics – Combining IMU + Audio Signals

> Reduce false alarms dramatically by fusing two independent senses — requiring elevated **both** sound energy AND vibration before flagging an event!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP96_Sensor_Fusion/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Normalize disparate sensor units (dBFS & dynamic g) onto a `[0, 1]` score scale.
- Combine multimodal scores via weighted fusion with clean explainability.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP96_Sensor_Fusion/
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

int16_t buf[256];
M5Canvas spr(&M5.Display);

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    spr.createSprite(240, 135);
    M5.Speaker.end();
    M5.Mic.begin();
}

void loop() {
    M5.update();
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    float vib = fabsf(sqrtf(ax*ax + ay*ay + az*az) - 1.0f);
    float vibScore = constrain(vib / 0.8f, 0.0f, 1.0f);

    float audioScore = 0.0f;
    if (M5.Mic.record(buf, 256, 16000)) {
        double sq = 0;
        for (int i = 0; i < 256; i++) sq += (double)buf[i] * buf[i];
        float rms = sqrt(sq / 256.0);
        float dbfs = (rms > 1) ? 20.0f * log10f(rms / 32768.0f) : -70.0f;
        audioScore = constrain((dbfs + 55.0f) / 45.0f, 0.0f, 1.0f);
    }

    float fused = 0.55f * vibScore + 0.45f * audioScore;
    bool alert = (fused > 0.65f);

    spr.fillSprite(alert ? TFT_MAROON : TFT_BLACK);
    spr.setTextSize(1);
    spr.setTextColor(TFT_CYAN, alert ? TFT_MAROON : TFT_BLACK);
    spr.setCursor(10, 8);
    spr.printf("MULTIMODAL FUSION  |  %s", alert ? "IMPACT EVENT!" : "MONITORING");

    auto bar = [&](int y, const char* lbl, float v, uint16_t col) {
        spr.setTextColor(TFT_WHITE, alert ? TFT_MAROON : TFT_BLACK);
        spr.setCursor(10, y + 3); spr.print(lbl);
        spr.drawRect(62, y, 166, 16, TFT_DARKGREY);
        spr.fillRect(64, y + 2, (int)(v * 162), 12, col);
    };
    bar(34, "VIB ", vibScore, TFT_ORANGE);
    bar(60, "SND ", audioScore, TFT_CYAN);
    bar(86, "FUSE", fused, alert ? TFT_RED : TFT_GREEN);

    spr.setCursor(10, 114);
    spr.printf("Score: %.2f  (0.55*V + 0.45*S)", fused);
    spr.pushSprite(0, 0);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP96_Sensor_Fusion
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- A loud cough alone won't hit `0.65` if vibration is `0`, and a soft table nudge won't trigger if audio is silent — dual-modality cuts false positives drastically!
- Always display individual modality bars so humans can understand *why* the fused model fired (Explainable AI).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare linear weighted fusion (`0.55*V + 0.45*S`) vs geometric mean (`sqrt(V*S)`) for eliminating single-sensor false alarms."
- **Verify Against Real Hardware:** Test clapping quietly (SND spikes only), gently shaking (VIB spikes only), and tapping desk hard (both spike -> `IMPACT EVENT!`).
- **Interactive YouTube Challenge:** Log fused score spikes to Serial or MQTT JSON (EP72)!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP97.

---

[⬅️ EP95](episode_95_notes.md) | [🏠 Home](../README.md) | [EP97 ➡️](episode_97_notes.md)
