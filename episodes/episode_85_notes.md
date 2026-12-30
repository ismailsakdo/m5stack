[⬅️ EP84](episode_84_notes.md) | [🏠 Home](../README.md) | [EP86 ➡️](episode_86_notes.md)

# EP85: Diagnosing Stack Usage, Free Heap & PSRAM on ESP32-S3

> Measure exact internal SRAM, largest contiguous free block, and PSRAM — and prove why `ps_malloc()` saves internal heap for Wi-Fi/BLE!

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 10 min |
| **Project Folder** | `M5StickS3_EP85_Heap_PSRAM_Diagnostics/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Inspect `ESP.getFreeHeap()`, `ESP.getMinFreeHeap()`, `ESP.getMaxAllocHeap()`, and `ESP.getFreePsram()`.
- Allocate large buffers safely in PSRAM with `ps_malloc()` and check for `nullptr`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP85_Heap_PSRAM_Diagnostics/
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

void* psBuf = nullptr;

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.fillRect(0, 0, 240, 22, TFT_NAVY);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_NAVY);
    M5.Display.setCursor(8, 7);
    M5.Display.println("ESP32-S3 MEMORY PROFILER");

    M5.Display.setTextColor(TFT_GREEN, TFT_BLACK);
    M5.Display.setCursor(10, 34);
    M5.Display.printf("Free Heap    : %u KB", ESP.getFreeHeap() / 1024U);
    M5.Display.setCursor(10, 52);
    M5.Display.printf("Min Free Heap: %u KB", ESP.getMinFreeHeap() / 1024U);
    M5.Display.setCursor(10, 70);
    M5.Display.printf("Max Alloc Blk: %u KB", ESP.getMaxAllocHeap() / 1024U);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 88);
    M5.Display.printf("Free PSRAM   : %u KB", ESP.getFreePsram() / 1024U);

    M5.Display.setTextColor(TFT_YELLOW, TFT_BLACK);
    M5.Display.setCursor(10, 114);
    M5.Display.println(psBuf ? "BtnA: Free 256KB PSRAM" : "BtnA: Alloc 256KB PSRAM");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    M5.Display.setRotation(1);
    render();
}

void loop() {
    M5.update();
    if (M5.BtnA.wasPressed()) {
        if (!psBuf) psBuf = ps_malloc(256 * 1024);
        else { free(psBuf); psBuf = nullptr; }
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP85_Heap_PSRAM_Diagnostics
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- `Min Free Heap` tracks the lowest watermark since boot — if it ever drops below ~30 KB with Wi-Fi active, crashes are imminent!
- Notice `-DBOARD_HAS_PSRAM` + `qio_opi` in our `platformio.ini` unlocks full external PSRAM on ESP32-S3.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "Why does `String +=` inside a long-running loop cause `Max Alloc Blk` to shrink slowly even when `Free Heap` looks acceptable? Explain fragmentation."
- **Verify Against Real Hardware:** Press `BtnA` and confirm `Free PSRAM` drops by `256 KB` while internal `Free Heap` stays untouched!
- **Interactive YouTube Challenge:** Log `Min Free Heap` periodically in all future IoT builds.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP86.

---

[⬅️ EP84](episode_84_notes.md) | [🏠 Home](../README.md) | [EP86 ➡️](episode_86_notes.md)
