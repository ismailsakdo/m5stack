[⬅️ EP27](episode_27_notes.md) | [🏠 Home](../README.md) | [EP29 ➡️](episode_29_notes.md)

# EP28: Switching Safely Between Speaker & Microphone (Resource Arbitration)

> Build a clean mini voice-trigger responder that listens on the mic, cleanly hands off hardware to the speaker, plays a reply tone, and switches back.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP28_Mic_Speaker_Switch/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Implement explicit `startListening()` and `playChime()` handoff helpers.
- Prevent acoustic self-triggering when returning from Speaker to Mic mode.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP28_Mic_Speaker_Switch/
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

enum AudioMode { MODE_MIC, MODE_SPK };
AudioMode mode = MODE_MIC;
int16_t buf[256];
uint32_t cooldownUntil = 0;

void switchToMic() {
    M5.Speaker.stop();
    M5.Speaker.end();
    delay(20);
    M5.Mic.begin();
    mode = MODE_MIC;
    cooldownUntil = millis() + 300; // Ignore tail reverb
}

void playAckChime() {
    M5.Mic.end();
    delay(20);
    M5.Speaker.begin();
    M5.Speaker.setVolume(64);
    mode = MODE_SPK;
    M5.Speaker.tone(880, 120);
    delay(150);
    M5.Speaker.tone(1174, 150);
    delay(180);
    switchToMic();
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println("Audio Handoff Demo");
    M5.Display.setTextSize(1);
    M5.Display.setCursor(10, 56);
    M5.Display.println("Clap loud or press BtnA -> Beep Ack");
    switchToMic();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        playAckChime();
        return;
    }

    if (mode == MODE_MIC && millis() >= cooldownUntil && M5.Mic.record(buf, 256, 16000)) {
        int32_t peak = 0;
        for (int i = 0; i < 256; i++) peak = max(peak, (int32_t)abs((int)buf[i]));
        M5.Display.fillRect(10, 86, 220, 24, TFT_BLACK);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        M5.Display.setCursor(10, 90);
        M5.Display.printf("Listening Peak: %ld", (long)peak);

        if (peak > 12000) {
            M5.Display.fillRect(10, 86, 220, 24, TFT_BLACK);
            M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
            M5.Display.setCursor(10, 90);
            M5.Display.println("Triggered! Switching -> Speaker");
            playAckChime();
        }
    }
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP28_Mic_Speaker_Switch
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Only one peripheral owns the shared audio clock at a time — explicit `end()` then `begin()` eliminates silent failures.
- The 300ms `cooldownUntil` stops the speaker's own chime echo from triggering an endless feedback loop!

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why would a naive AI solution calling `M5.Mic.record()` and `M5.Speaker.tone()` in the same `loop()` either fail silently or cause an infinite beep loop?"
- **Verify Against Real Hardware:** Clap loudly — confirm chime plays once and returns cleanly to listening without self-retriggering.
- **Interactive YouTube Challenge:** Display a small badge icon (`MIC` in green / `SPK` in orange) while switching modes.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP29.

---

[⬅️ EP27](episode_27_notes.md) | [🏠 Home](../README.md) | [EP29 ➡️](episode_29_notes.md)
