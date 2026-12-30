[⬅️ EP17](episode_17_notes.md) | [🏠 Home](../README.md) | [EP19 ➡️](episode_19_notes.md)

# EP18: On-Screen QR Code Generator (`M5.Display.qrcode`)

> Generate crisp, phone-scannable QR codes right on the 135×240 screen for GitHub links, YouTube channels, or Wi-Fi/contact info.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 1: Foundations & Controls |
| **Difficulty** | ⭐ Beginner |
| **Est. Video Length** | 8–10 min |
| **Project Folder** | `M5StickS3_EP18_QR_Code_Generator/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Render scannable QR codes natively with `M5.Display.qrcode()`.
- Maintain a white quiet-zone border so smartphone cameras scan instantaneously.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP18_QR_Code_Generator/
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

struct QRItem {
    const char* title;
    const char* url;
};

QRItem items[] = {
    {"GitHub Repo", "https://github.com/ismailsakdo/m5stack"},
    {"M5Stack Docs", "https://docs.m5stack.com"},
    {"PlatformIO", "https://platformio.org"}
};

int idx = 0;

void showQR() {
    M5.Display.fillScreen(TFT_BLACK);
    // White quiet zone for reliable camera scanning
    int qrSize = 112;
    int qrX = 10;
    int qrY = (M5.Display.height() - qrSize) / 2;
    M5.Display.fillRect(qrX - 4, qrY - 4, qrSize + 8, qrSize + 8, TFT_WHITE);
    M5.Display.qrcode(items[idx].url, qrX, qrY, qrSize);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(132, 24);
    M5.Display.println("SCAN ME");

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(132, 48);
    M5.Display.println(items[idx].title);

    M5.Display.setTextColor(TFT_DARKGREY, TFT_BLACK);
    M5.Display.setCursor(132, 98);
    M5.Display.println("BtnA: Next QR");
    M5.Display.setCursor(132, 114);
    M5.Display.printf("%d / %d", idx + 1, 3);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    showQR();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        idx = (idx + 1) % 3;
        showQR();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP18_QR_Code_Generator
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Cameras need high-contrast white margin ('quiet zone') around a QR matrix — without those 4 extra white pixels, dark backgrounds ruin scanning.
- `M5.Display.qrcode()` automatically selects an appropriate QR version if you omit the version parameter.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How can I encode a Wi-Fi guest network QR string (`WIFI:T:WPA;S:...;P:...;;`) safely? Remind me never to commit real passwords to public GitHub repos."
- **Verify Against Real Hardware:** Scan all 3 QR codes directly from the screen with your smartphone camera (lower display brightness if glare interferes).
- **Interactive YouTube Challenge:** Swap the first link to your own YouTube channel or portfolio URL.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP19.

---

[⬅️ EP17](episode_17_notes.md) | [🏠 Home](../README.md) | [EP19 ➡️](episode_19_notes.md)
