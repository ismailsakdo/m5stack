[⬅️ EP81](episode_81_notes.md) | [🏠 Home](../README.md) | [EP83 ➡️](episode_83_notes.md)

# EP82: Designing Clean Finite State Machines (`enum class` + Switch)

> Replace tangled nested `if/else` spaghetti flags with a textbook `enum class` Finite State Machine (FSM) for reliable device workflows.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP82_Finite_State_Machines/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Model `IDLE → ARMED → SAMPLING → ALERT → COOLDOWN` transitions cleanly.
- Log every state transition explicitly for transparent debugging.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP82_Finite_State_Machines/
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

enum class State { IDLE, ARMED, SAMPLING, ALERT, COOLDOWN };
State state = State::IDLE;
uint32_t stateEnteredAt = 0;

const char* stateName(State s) {
    switch (s) {
        case State::IDLE:     return "IDLE";
        case State::ARMED:    return "ARMED";
        case State::SAMPLING: return "SAMPLING";
        case State::ALERT:    return "ALERT";
        case State::COOLDOWN: return "COOLDOWN";
    }
    return "?";
}

uint16_t stateColor(State s) {
    switch (s) {
        case State::IDLE:     return TFT_DARKGREY;
        case State::ARMED:    return TFT_CYAN;
        case State::SAMPLING: return TFT_GREEN;
        case State::ALERT:    return TFT_RED;
        case State::COOLDOWN: return TFT_ORANGE;
    }
    return TFT_WHITE;
}

void goTo(State next) {
    if (next == state) return;
    Serial.printf("FSM: %s -> %s\n", stateName(state), stateName(next));
    state = next;
    stateEnteredAt = millis();
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 28, stateColor(state));
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_BLACK, stateColor(state));
    M5.Display.setCursor(10, 6);
    M5.Display.print(stateName(state));
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 62);
    M5.Display.println("BtnA: Advance/Ack | Shake in SAMPLING -> ALERT");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(1);
    stateEnteredAt = millis();
    goTo(State::ARMED);
}

void loop() {
    M5.update();
    uint32_t elapsed = millis() - stateEnteredAt;
    float ax, ay, az; M5.Imu.update(); M5.Imu.getAccel(&ax, &ay, &az);
    float mag = sqrtf(ax*ax + ay*ay + az*az);

    switch (state) {
        case State::IDLE:
            if (M5.BtnA.wasPressed()) goTo(State::ARMED);
            break;
        case State::ARMED:
            if (elapsed > 1500 || M5.BtnA.wasPressed()) goTo(State::SAMPLING);
            break;
        case State::SAMPLING:
            if (mag > 1.8f) goTo(State::ALERT);
            if (M5.BtnB.wasPressed()) goTo(State::IDLE);
            break;
        case State::ALERT:
            if (M5.BtnA.wasPressed() || elapsed > 5000) goTo(State::COOLDOWN);
            break;
        case State::COOLDOWN:
            if (elapsed > 3000) goTo(State::SAMPLING);
            break;
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP82_Finite_State_Machines
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using strongly typed `enum class State` prevents accidental integer mixing and forces exhaustive `switch` checks.
- Centralizing transitions inside `goTo()` guarantees screen redraws and Serial logs stay in sync with internal logic.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Draw an ASCII state-transition diagram for this 5-state FSM (`IDLE`, `ARMED`, `SAMPLING`, `ALERT`, `COOLDOWN`) and identify any unreachable states."
- **Verify Against Real Hardware:** Watch `ARMED -> SAMPLING`, shake StickS3 to trip `ALERT`, press `BtnA` to acknowledge into `COOLDOWN`, then confirm auto-return to `SAMPLING`.
- **Interactive YouTube Challenge:** Trigger a soft speaker chime on entry into `ALERT`.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP83.

---

[⬅️ EP81](episode_81_notes.md) | [🏠 Home](../README.md) | [EP83 ➡️](episode_83_notes.md)
