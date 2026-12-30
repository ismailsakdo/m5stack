[⬅️ EP56](episode_56_notes.md) | [🏠 Home](../README.md) | [EP58 ➡️](episode_58_notes.md)

# EP57: Controlling a Servo Motor with External Power & Angle Limits

> Sweep a micro servo cleanly (10°–170° mechanical safe bounds) using `ESP32Servo` — while respecting external 5V current budget rules.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 3: External Modules & Grove |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP57_Servo_Control/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Clamp servo angles to `[10°, 170°]` to avoid stalling cheap plastic gears against end-stops.
- Explain why high-torque servos need a dedicated 5V battery/adapter sharing common GND.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP57_Servo_Control/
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
    madhephaestus/ESP32Servo@^3.0.5
```

## 4. Complete Firmware (`src/main.cpp`)

```cpp
#include <M5Unified.h>
#include <ESP32Servo.h>

#define VERIFIED_SERVO_PIN -1
Servo srv;
int angle = 90;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(12, 22);
    M5.Display.printf("Servo: %d deg", angle);

    int x = map(angle, 10, 170, 20, 220);
    M5.Display.drawFastHLine(20, 68, 200, TFT_DARKGREY);
    M5.Display.fillCircle(x, 68, 10, TFT_YELLOW);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(12, 96);
    M5.Display.println("A: +20 deg  |  B: -20 deg  |  HoldA: 90");
    M5.Display.setTextColor(TFT_ORANGE, TFT_BLACK);
    M5.Display.setCursor(12, 114);
    M5.Display.println("Use external 5V PSU for large servos!");
}

void setSafeAngle(int a) {
    angle = constrain(a, 10, 170);
#if VERIFIED_SERVO_PIN >= 0
    srv.write(angle);
#endif
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Power.setExtOutput(true);
    M5.Display.setRotation(1);
#if VERIFIED_SERVO_PIN >= 0
    srv.setPeriodHertz(50);
    srv.attach(VERIFIED_SERVO_PIN, 500, 2400);
    srv.write(angle);
#endif
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasSingleClicked()) { setSafeAngle(angle + 20); render(); }
    if (M5.BtnA.wasHold()) { setSafeAngle(90); render(); }
    if (M5.BtnB.wasPressed()) { setSafeAngle(angle - 20); render(); }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP57_Servo_Control
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Hobby servos draw stall spikes over `500–1000 mA` — brownouts reboot the ESP32 if USB/Grove rail sags.
- Stopping at `10°` and `170°` prevents noisy buzzing and stripped micro-servo teeth.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Show how to map IMU tilt angle (EP37) smoothly to servo position (`10..170°`) for a 1-axis self-leveling camera/pointer demo."
- **Verify Against Real Hardware:** Test step angles `70°`, `90°`, `110°` first and confirm StickS3 does not reboot during motion.
- **Interactive YouTube Challenge:** Use a non-blocking step sweeper (`±1°` every `15ms`) for silky smooth robotic arm motion.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP58.

---

[⬅️ EP56](episode_56_notes.md) | [🏠 Home](../README.md) | [EP58 ➡️](episode_58_notes.md)
