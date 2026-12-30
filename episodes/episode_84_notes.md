[⬅️ EP83](episode_83_notes.md) | [🏠 Home](../README.md) | [EP85 ➡️](episode_85_notes.md)

# EP84: Ring Buffers & Fixed-Size Queues (Zero Heap Fragmentation)

> Buffer sensor packets safely during Wi-Fi dropouts using a fixed-capacity static Ring Buffer (`push` / `pop`) with zero `malloc` or `String` churn.

| Field | Details |
| :--- | :--- |
| **Phase** | Phase 5: Multi-Tasking & Edge AI |
| **Difficulty** | ⭐⭐⭐ Intermediate |
| **Est. Video Length** | 11 min |
| **Project Folder** | `M5StickS3_EP84_Ring_Buffer/` |
| **Partition Table** | `default_8MB.csv (Lean)` |
| **Core Library** | `m5stack/M5Unified` (`espressif32@6.12.0`) |

---

## 1. Learning Objectives
- Build a template `RingBuffer<T, CAP>` class with overwrite-oldest option.
- Demonstrate safe FIFO push/pop live via `BtnA` / `BtnB`.

## 2. Manual Folder Structure
Create this folder manually in Finder (macOS) or VS Code Terminal — no heavy boilerplate generator needed:

```text
M5StickS3_EP84_Ring_Buffer/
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

template <typename T, size_t CAP>
class RingBuffer {
    T data[CAP];
    size_t head = 0, tail = 0, count = 0;
public:
    bool push(const T& item) {
        data[head] = item;
        head = (head + 1) % CAP;
        if (count == CAP) { tail = (tail + 1) % CAP; return false; } // overwrote oldest
        count++;
        return true;
    }
    bool pop(T& out) {
        if (count == 0) return false;
        out = data[tail];
        tail = (tail + 1) % CAP;
        count--;
        return true;
    }
    size_t size() const { return count; }
};

RingBuffer<int, 8> rb;
int nextVal = 1;
String lastAction = "Ready";

void render() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
    M5.Display.setCursor(10, 12);
    M5.Display.printf("RING BUFFER (cap=8) | Size: %u/8", (unsigned)rb.size());

    for (size_t i = 0; i < 8; i++) {
        uint16_t col = (i < rb.size()) ? TFT_GREEN : TFT_DARKGREY;
        M5.Display.fillRect(14 + i * 26, 40, 20, 24, col);
    }
    M5.Display.setTextSize(1);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.setCursor(10, 82);
    M5.Display.println(lastAction);
    M5.Display.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
    M5.Display.setCursor(10, 112);
    M5.Display.println("BtnA: Push item | BtnB: Pop oldest");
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
        bool clean = rb.push(nextVal);
        lastAction = clean ? ("Pushed #" + String(nextVal)) : ("FULL! Overwrote oldest w/ #" + String(nextVal));
        nextVal++;
        render();
    }
    if (M5.BtnB.wasPressed()) {
        int val = 0;
        lastAction = rb.pop(val) ? ("Popped oldest: #" + String(val)) : "Buffer EMPTY!";
        render();
    }
    delay(20);
}
```

### Build & Upload (Mac / PlatformIO)
```bash
cd M5StickS3_EP84_Ring_Buffer
pio run -t upload
pio device monitor -b 115200
```

## 5. How It Works (Beginner Breakdown)
- Using fixed static arrays (`T data[CAP]`) eliminates heap fragmentation — critical for devices running uninterrupted for months!
- Overwriting the oldest sample when full keeps the **freshest** data available when Wi-Fi finally recovers.

## 6. Ethical AI-Assisted Lab

- **Prompt to Try:**
  > "How many bytes does `RingBuffer<TelemetryStruct, 120>` (16 bytes per struct) use, and would you place it in SRAM or PSRAM?"
- **Verify Against Real Hardware:** Push 10 items, verify overwrite message on item #9, then pop all 8 confirming FIFO order (`#3` comes out first!).
- **Interactive YouTube Challenge:** Wrap `rb.push` to store timestamped IMU shock spikes.

## 7. Quick Recording Beat Sheet (YouTube)
- [ ] **Hook (0:00–0:45):** Show the working StickS3 demo on camera first.
- [ ] **Manual Setup (0:45–2:30):** Walk through folder structure & `platformio.ini`.
- [ ] **Code Walkthrough (2:30–7:00):** Explain the 2–3 key lines in `src/main.cpp`.
- [ ] **Flash & Verify (7:00–9:00):** Upload via USB-C and test on real hardware.
- [ ] **Ethical AI Check + Challenge (9:00–End):** Run the prompt check and tease EP85.

---

[⬅️ EP83](episode_83_notes.md) | [🏠 Home](../README.md) | [EP85 ➡️](episode_85_notes.md)
