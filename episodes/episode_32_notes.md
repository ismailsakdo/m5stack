[⬅️ EP31](episode_31_notes.md) | [🏠 Home](../README.md) | [EP33 ➡️](episode_33_notes.md)

# EP32: Sending Simple NEC IR Commands (Safe Hardware Verification)

> Generate a standards-compliant 38kHz NEC infrared frame using ESP32-S3 hardware PWM (`ledc`) or ESP-IDF RMT once you insert your verified `IR_TX_PIN`.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 2: Built-in Sensors & Media |
| **Difficulty** | ⭐⭐ Intermediate |
| **Est. Video Length** | 12 min |
| **Project Folder** | `M5StickS3_EP32_IR_Send_NEC/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Encode a standard 32-bit NEC frame (Address, ~Address, Command, ~Command).
- Guard unverified pin definitions at compile time (`#error` / explicit define).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP32_IR_Send_NEC/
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

// SET THIS TO THE VERIFIED IR_TX GPIO FROM docs.m5stack.com FOR YOUR STICKS3
// Example placeholder -1 disables hardware TX until verified!
#define VERIFIED_IR_TX_PIN -1

void mark38k(uint32_t us) {
#if VERIFIED_IR_TX_PIN >= 0
    ledcWrite(0, 85); // ~33% duty cycle (8-bit resolution: 85/255)
    delayMicroseconds(us);
    ledcWrite(0, 0);
#endif
}

void space(uint32_t us) {
    delayMicroseconds(us);
}

void sendNEC(uint8_t addr, uint8_t cmd) {
    uint8_t bytes[4] = {addr, (uint8_t)~addr, cmd, (uint8_t)~cmd};
    mark38k(9000);
    space(4500);
    for (int b = 0; b < 4; b++) {
        for (int bit = 0; bit < 8; bit++) {
            mark38k(560);
            space(((bytes[b] >> bit) & 1) ? 1690 : 560);
        }
    }
    mark38k(560);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Speaker.end(); // Keep audio amplifier off during IR TX
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

#if VERIFIED_IR_TX_PIN >= 0
    ledcSetup(0, 38000, 8); // 38 kHz, 8-bit PWM (Arduino-ESP32 v2.x)
    ledcAttachPin(VERIFIED_IR_TX_PIN, 0);
    ledcWrite(0, 0);
#endif

    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 18);
    M5.Display.println("NEC IR Sender");
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(VERIFIED_IR_TX_PIN >= 0 ? TFT_GREEN : TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 56);
    M5.Display.println(VERIFIED_IR_TX_PIN >= 0 ? "Pin Verified - Ready!" : "Set VERIFIED_IR_TX_PIN first!");
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 88);
    M5.Display.println("BtnA: Send NEC (0x00, 0x45)");
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        sendNEC(0x00, 0x45);
        M5.Display.fillRect(10, 108, 220, 20, TFT_BLACK);
        M5.Display.setCursor(10, 110);
        M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
        M5.Display.println(VERIFIED_IR_TX_PIN >= 0 ? "TX Sent!" : "Dry-run simulated (pin=-1)");
    }
    delay(10);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP32_IR_Send_NEC
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- An NEC frame sends a 9ms burst + 4.5ms gap leader, followed by 32 LSB-first bits (`560us` mark + `560us` or `1690us` space).
- For production precision under Wi-Fi/BLE interrupts, switch to ESP-IDF's hardware **RMT** peripheral (discussed in the AI prompt below).

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Compare generating a 38kHz NEC burst with `ledc` + `delayMicroseconds()` vs ESP-IDF `RMT` peripheral. Which one stays glitch-free while Wi-Fi is active?"
- **Verify Against Real Hardware:** Set `VERIFIED_IR_TX_PIN` from the official schematic, test through a smartphone camera (confirm brief purple flash on `BtnA`), then test on a spare NEC LED strip/TV.
- **Interactive YouTube Challenge:** Print the full 32-bit hex code transmitted over Serial Monitor.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP33.

---

[⬅️ EP31](episode_31_notes.md) | [🏠 Home](../README.md) | [EP33 ➡️](episode_33_notes.md)
