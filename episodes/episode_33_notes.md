[⬅️ EP32](episode_32_notes.md) | [🏠 Home](../README.md) | [EP34 ➡️](episode_34_notes.md)

# EP33: Capturing & Decoding IR Remote Pulse Trains

> Read incoming mark/space durations from an IR receiver pin and display decoded raw pulse lengths so you can clone real remote buttons.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 12–14 min |
| **Project Folder** | `M5StickS3_EP33_IR_Capture_Decode/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Capture microsecond pulse edge widths using `pulseIn()` safely with timeout.
- Log raw arrays over Serial Monitor for inspection and replay.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP33_IR_Capture_Decode/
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

// SET TO YOUR VERIFIED IR_RX GPIO (check docs.m5stack.com for StickS3)
#define VERIFIED_IR_RX_PIN -1

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Speaker.end();
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println("IR Pulse Capture");

#if VERIFIED_IR_RX_PIN >= 0
    pinMode(VERIFIED_IR_RX_PIN, INPUT);
#endif
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(VERIFIED_IR_RX_PIN >= 0 ? TFT_GREEN : TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 56);
    M5.Display.println(VERIFIED_IR_RX_PIN >= 0 ? "Point remote & press button" : "Set VERIFIED_IR_RX_PIN first!");
}

void loop() {
    M5.update();
#if VERIFIED_IR_RX_PIN >= 0
    if (digitalRead(VERIFIED_IR_RX_PIN) == LOW) {
        uint32_t edges[68];
        int count = 0;
        uint32_t t0 = micros();
        bool last = LOW;
        while (count < 68 && (micros() - t0) < 90000) {
            bool cur = digitalRead(VERIFIED_IR_RX_PIN);
            if (cur != last) {
                edges[count++] = micros() - t0;
                last = cur;
            }
        }
        M5.Display.fillRect(10, 82, 220, 36, TFT_BLACK);
        M5.Display.setCursor(10, 86);
        M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
        M5.Display.printf("Captured %d edges!", count);
        Serial.printf("IR edges (%d): ", count);
        for (int i = 0; i < count; i++) Serial.printf("%lu,", (unsigned long)edges[i]);
        Serial.println();
        delay(200);
    }
#endif
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP33_IR_Capture_Decode
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- IR receiver modules pull their signal **LOW** whenever 38kHz modulated light hits them (active-low!).
- Recording timestamp transitions into `edges[]` avoids losing fast 560µs pulses to slow `Serial.print()` calls inside the loop.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Write a small Python script to parse comma-separated IR edge timestamps and calculate each HIGH/LOW duration in microseconds."
- **Verify Against Real Hardware:** Once `VERIFIED_IR_RX_PIN` is set, press a TV remote power button and inspect ~66–67 edges over Serial Monitor.
- **Interactive YouTube Challenge:** Display the first mark width (`edges[0]`) on screen to distinguish NEC (~9000µs) from Sony (~2400µs).

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP34.

---

[⬅️ EP32](episode_32_notes.md) | [🏠 Home](../README.md) | [EP34 ➡️](episode_34_notes.md)
