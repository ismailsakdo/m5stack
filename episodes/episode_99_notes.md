[⬅️ EP98](episode_98_notes.md) | [🏠 Home](../README.md) | [EP100 ➡️](episode_100_notes.md)

# EP99: AI-Assisted Documentation, Unit Checks & Release Tagging

> Build a clean firmware version banner (`SEMVER v1.0.0`), document build metadata (`__DATE__`), and ship reproducible GitHub releases ethically!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP99_AI_Docs_Release/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Embed semantic version strings and compile timestamp directly into firmware.
- Run a quick pre-release checklist (secrets check, pin audit, fresh build, README update).

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP99_AI_Docs_Release/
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

#define FW_NAME    "StickS3-Series"
#define FW_VERSION "v1.0.0"

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);
    M5.Display.setRotation(1);
    M5.Display.fillScreen(TFT_BLACK);

    M5.Display.fillRect(0, 0, 240, 24, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 8);
    M5.Display.printf("%s %s", FW_NAME, FW_VERSION);

    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 38);
    M5.Display.printf("Built: %s %s", __DATE__, __TIME__);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 60);
    M5.Display.println("Pre-Release Checklist:");
    M5.Display.setCursor(10, 78);  M5.Display.println("[x] No secrets.h committed");
    M5.Display.setCursor(10, 94);  M5.Display.println("[x] Pins verified on hardware");
    M5.Display.setCursor(10, 110); M5.Display.println("[x] AI prompts documented");

    Serial.printf("%s %s | Built %s %s\n", FW_NAME, FW_VERSION, __DATE__, __TIME__);
}

void loop() {
    M5.update();
    delay(50);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP99_AI_Docs_Release
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using `__DATE__` and `__TIME__` prints exact build timestamps over Serial — eliminating 'Wait, did the new upload actually flash?' confusion!
- Tagging releases on GitHub (`git tag v1.0.0 && git push --tags`) makes student forks reproducible forever.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Generate a concise `CHANGELOG.md` entry in Keep-a-Changelog format summarizing EP01–EP100 milestones without inventing unbuilt features."
- **Verify Against Real Hardware:** Run `pio run` cleanly and inspect your Serial boot banner displaying `v1.0.0` + today's exact date.
- **Interactive YouTube Challenge:** Export this checklist into your repo's GitHub Pull Request template!

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP100.

---

[⬅️ EP98](episode_98_notes.md) | [🏠 Home](../README.md) | [EP100 ➡️](episode_100_notes.md)
