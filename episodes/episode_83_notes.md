[⬅️ EP82](episode_82_notes.md) | [🏠 Home](../README.md) | [EP84 ➡️](episode_84_notes.md)

# EP83: Hardware Timers & Safe Interrupt Service Routines (`IRAM_ATTR`)

> Generate ultra-steady microsecond/millisecond ticks using an ESP32-S3 hardware timer (`hw_timer_t`) while obeying strict ISR safety rules.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Advanced |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP83_Hardware_Timer_ISR/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Place ISR callbacks in fast internal RAM via `IRAM_ATTR`.
- Never call `Serial.print()`, `M5.Display`, or `delay()` inside an ISR!

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP83_Hardware_Timer_ISR/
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

hw_timer_t* timer0 = nullptr;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t isrTicks = 0;

void IRAM_ATTR onTimerISR() {
    portENTER_CRITICAL_ISR(&timerMux);
    isrTicks++;
    portEXIT_CRITICAL_ISR(&timerMux);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);

    // Arduino-ESP32 v2.x API (matches espressif32@6.12.0):
    // 80 MHz / 80 prescaler = 1 MHz tick (1 microsecond per count)
    timer0 = timerBegin(0, 80, true);
    timerAttachInterrupt(timer0, &onTimerISR, true);
    timerAlarmWrite(timer0, 100000, true); // 100,000 us = 10 Hz exact!
    timerAlarmEnable(timer0);
}

void loop() {
    M5.update();
    uint32_t snap = 0;
    portENTER_CRITICAL(&timerMux);
    snap = isrTicks;
    portEXIT_CRITICAL(&timerMux);

    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 14);
    M5.Display.println("HARDWARE TIMER 10 Hz (IRAM_ATTR)");
    M5.Display.setTextSize(3);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 46);
    M5.Display.printf("%lu ticks", (unsigned long)snap);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(10, 102);
    M5.Display.printf("Elapsed (calc): %.1f s", snap * 0.1f);
    delay(150);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP83_Hardware_Timer_ISR
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `portMUX_TYPE` spinlocks protect `isrTicks` against torn reads between cores and interrupts.
- Remember: `espressif32@6.12.0` uses Arduino-ESP32 v2.x `timerBegin(0, 80, true)` (v3.x changed this signature — always verify!).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "List the top 4 forbidden operations inside an ESP32 `IRAM_ATTR` interrupt handler and explain what crash occurs if you break them."
- **Verify Against Real Hardware:** Compare `Elapsed (calc)` after 30 seconds against your stopwatch — expect exact drift-free `30.0 s`!
- **Interactive YouTube Challenge:** Reset `isrTicks` safely inside a critical section when `BtnA` is pressed.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP84.

---

[⬅️ EP82](episode_82_notes.md) | [🏠 Home](../README.md) | [EP84 ➡️](episode_84_notes.md)
