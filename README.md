# 🚀 M5Stack StickS3 Zero-to-Hero: 100-Episode Ethical AI Series

![Hardware](https://img.shields.io/badge/Hardware-M5Stack_StickS3_(ESP32--S3)-orange)
![Toolchain](https://img.shields.io/badge/Toolchain-VS_Code_%2B_PlatformIO_(macOS)-blue)
![Framework](https://img.shields.io/badge/Framework-M5Unified_%2B_Arduino-teal)
![Episodes](https://img.shields.io/badge/Episodes-100_%2F_100_Complete-brightgreen)
![License](https://img.shields.io/badge/License-MIT-lightgrey)

Welcome to the complete companion repository for the **M5Stack StickS3** video tutorial series (**EP01 through EP100**).  
Every single episode is designed to take complete beginners from installing **VS Code + PlatformIO on macOS** all the way to **dual-core FreeRTOS, BLE/Wi-Fi IoT telemetry, and transparent bare-metal Edge AI** — using **ethical, hardware-verified AI-assisted coding**.

> **Start right here:** [EP01: Zero to First Boot (VS Code + PlatformIO on Mac)](episodes/episode_1_notes.md) • [Mac Quickstart Guide](QUICKSTART_MAC_PIO.md) • [Ethical AI Guide](ETHICAL_AI_GUIDE.md)

---

## 🎯 Series Philosophy & Ethical AI Workflow

AI coding tools are fantastic tutors — **if you stay in the driver's seat**:

1. **Understand the Foundation First:** Learn to create the lean project folder (`platformio.ini` + `src/main.cpp`) manually before leaning on generators.
2. **Verify Against Real Hardware:** LLMs routinely confuse legacy `M5StickC` / `M5StickC Plus2` pins with the **M5Stack StickS3** or mix up Arduino-ESP32 v2.x vs v3.x APIs. Always check `docs.m5stack.com` and the label printed on your StickS3 before assigning raw GPIOs.
3. **Never Trust Blind Copy-Paste:** Every episode includes an **Ethical AI-Assisted Lab** with a real prompt, a concrete hardware verification step, and a YouTube viewer challenge.
4. **Protect Secrets & Safety:** Keep Wi-Fi passwords and webhook URLs inside `include/secrets.h` (gitignored), cap speaker/NeoPixel power, and test relays strictly on low-voltage DC loads.
5. **Pin Your Library Versions:** All 100 episodes pin `espressif32@6.12.0` (Arduino-ESP32 v2.x), `ArduinoJson@^7.2.0`, `NimBLE-Arduino@^1.4.2`, `PubSubClient@^2.8`, and `WiFiManager@^2.0.17` so code never silently rots.

---

## 🛠️ Target Hardware & Prerequisites

| Component | Details |
| :--- | :--- |
| **Board** | M5Stack StickS3 (ESP32-S3, native USB-C, 8MB Flash, PSRAM, 135×240 TFT, IMU, PDM Mic, Speaker, IR, Grove Port A) |
| **Computer** | macOS (Intel or Apple Silicon) — works identically on Windows/Linux with `COM*` / `/dev/ttyACM*` |
| **Editor** | Visual Studio Code + **PlatformIO IDE** extension |
| **Cable** | USB-C **data** cable (charge-only cables will not appear in `/dev/cu.usbmodem*`) |
| **Phone App (Phase 4)** | **nRF Connect** (iOS/Android) for testing BLE beacons, notifications, and writes |
| **Desktop Tool (Phase 4)** | **MQTT Explorer** (macOS) for inspecting live JSON telemetry |

### Default `platformio.ini` Partition Progression
- **Phases 1–3 & 5 Lean (`default_8MB.csv`):** Starter template in [`template/platformio.ini`](template/platformio.ini).
- **Phase 4 IoT & BLE (`huge_app.csv`):** Ready-to-copy template in [`template/platformio_iot.ini`](template/platformio_iot.ini).
- **EP79 Wireless OTA (`min_spiffs.csv`):** Dual OTA app slots (`app0` + `app1`) so failed flashes never brick your StickS3.

> **Stuck uploading on Mac?** Hold the side/power button until the green LED blinks (**Download Mode**), release, then click Upload (`->`) in PlatformIO.

---

## 📁 Repository Structure

```text
m5stack/
├── README.md                  # Master syllabus & index for all 100 episodes (this file)
├── QUICKSTART_MAC_PIO.md      # Standalone macOS VS Code + PlatformIO cheat sheet
├── ETHICAL_AI_GUIDE.md        # Prompt templates, pin-verification & classroom rubric
├── LICENSE                    # MIT License
├── template/                  # Copy-paste starter project files
│   ├── platformio.ini         # Lean config (Phases 1–3, 5)
│   ├── platformio_iot.ini     # IoT/BLE config (Phase 4+, huge_app.csv)
│   ├── .gitignore             # Blocks .pio/, secrets.h, .DS_Store
│   ├── include/
│   │   └── secrets.example.h  # Placeholder Wi-Fi template
│   └── src/
│       └── main.cpp           # Minimal verified StickS3 boot check
└── episodes/
    ├── episode_1_notes.md     # EP01 complete notes + firmware
    ├── episode_2_notes.md     # EP02 complete notes + firmware
    ├── ...
    └── episode_100_notes.md   # EP100 final capstone + firmware
```

---

## 📚 Complete 100-Episode Curriculum Index

Every link below maps directly to its complete standalone Markdown guide inside `episodes/` (matching the `episode_1_notes.md` … `episode_100_notes.md` convention so GitHub links stay 100% consistent).

### Phase 1: Foundations & Controls (EP01–EP20)
*Own the toolchain, understand manual project structure, and master display, sprites, buttons, battery, sleep, NVS, and debugging.*

| # | Episode & Lesson Notes | Level | Time | What You Build |
| :---: | :--- | :--- | :---: | :--- |
| `01` | [EP01: Zero to First Boot (VS Code + PlatformIO on Mac)](episodes/episode_1_notes.md) | ⭐ Beginner | 10–12 min | Install PlatformIO on macOS VS Code, build the manual folder structure, configure ESP32-S3 flags, and flash your first screen output. |
| `02` | [EP02: `M5.Display` Basics – Text, Colors, and Screen Rotation](episodes/episode_2_notes.md) | ⭐ Beginner | 9–11 min | Explore all four screen rotations, RGB565 colors, text scaling, alignment, and clean screen clearing on the 135×240 TFT. |
| `03` | [EP03: Drawing Shapes, Sprites (`M5Canvas`), and Flicker-Free UI](episodes/episode_3_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Build smooth animations without flashing by drawing shapes into an off-screen `M5Canvas` buffer and pushing it in one frame. |
| `04` | [EP04: Reading Buttons (`BtnA`, `BtnB`) & Debouncing Logic](episodes/episode_4_notes.md) | ⭐ Beginner | 9–11 min | Handle short clicks, double clicks, long holds, and software debouncing cleanly using `M5Unified` button events. |
| `05` | [EP05: Power Management, Battery Level & Charging Status](episodes/episode_5_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Build a live battery telemetry widget showing percentage, voltage (mV), charging state, and a color-coded bar. |
| `06` | [EP06: Mini-Project – Smart Digital Name Badge](episodes/episode_6_notes.md) | ⭐ Beginner | 10 min | Combine display layout, shapes, colors, and button cycling to build a conference/classroom pocket name badge with switchable roles. |
| `07` | [EP07: Mini-Project – Multi-Mode Click Counter](episodes/episode_7_notes.md) | ⭐ Beginner | 9 min | Turn your StickS3 into a tally counter supporting step sizes (+1, +5, +10), undo, and hold-to-reset. |
| `08` | [EP08: Mini-Project – Non-Blocking Pomodoro Focus Timer](episodes/episode_8_notes.md) | ⭐⭐ Beginner+ | 12 min | Build a real study/coding timer (25 min Focus / 5 min Break) using `millis()` instead of blocking `delay()` calls. |
| `09` | [EP09: Mini-Project – Interactive Dice Roller](episodes/episode_9_notes.md) | ⭐ Beginner | 9 min | Generate fair random numbers using the ESP32-S3 hardware RNG (`esp_random()`), animate the roll, and render crisp die pips. |
| `10` | [EP10: Phase 1 Mid-Point Menu Launcher (UI Navigation)](episodes/episode_10_notes.md) | ⭐⭐ Beginner+ | 12 min | Combine a clean vertical list menu with highlight cursor, button navigation, and lightweight mini-app dispatch. |
| `11` | [EP11: Deep Sleep Basics & Power Budget Awareness](episodes/episode_11_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Save battery life dramatically by shutting down the display and entering timed ESP32-S3 deep sleep. |
| `12` | [EP12: Wake-on-Timer, RTC Check & Persistent Boot Counter (`RTC_DATA_ATTR`)](episodes/episode_12_notes.md) | ⭐⭐ Beginner+ | 10 min | Keep lightweight counters alive across deep sleep using RTC slow memory, and verify safely whether external RTC hardware is enabled. |
| `13` | [EP13: Screen Brightness Dimmer & Auto-Fade Backlight](episodes/episode_13_notes.md) | ⭐ Beginner | 8–10 min | Build a smooth step dimmer with idle auto-dimming to save power and reduce eye strain during night testing. |
| `14` | [EP14: Saving User Settings Permanently with NVS `Preferences`](episodes/episode_14_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Persist theme color, brightness, and boot count in flash memory so settings survive full power-off and unplugging. |
| `15` | [EP15: Interactive Reaction Time Game](episodes/episode_15_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Build an addictive reflex tester with anti-cheat early-press detection, best-score tracking, and NVS persistence. |
| `16` | [EP16: Serial Monitor Debugging & Structured Logging](episodes/episode_16_notes.md) | ⭐ Beginner | 10 min | Stop guessing why firmware misbehaves — set up clean timestamped Serial logs and simple verbosity macros on Mac. |
| `17` | [EP17: Refactoring into Modular Headers (`.h` / `.cpp` Architecture)](episodes/episode_17_notes.md) | ⭐⭐ Intermediate | 12–14 min | Break a growing `main.cpp` into clean, reusable files inside `include/` and `src/` — the foundation for all Phase 4 & 5 projects. |
| `18` | [EP18: On-Screen QR Code Generator (`M5.Display.qrcode`)](episodes/episode_18_notes.md) | ⭐ Beginner | 8–10 min | Generate crisp, phone-scannable QR codes right on the 135×240 screen for GitHub links, YouTube channels, or Wi-Fi/contact info. |
| `19` | [EP19: Ethical AI Code Review – Catching Hallucinated Pins & Bugs](episodes/episode_19_notes.md) | ⭐⭐ Intermediate | 12–14 min | A dedicated interactive workshop comparing typical 'AI-slop' firmware mistakes against verified, clean `M5Unified` production code. |
| `20` | [EP20: Phase 1 Capstone – Pocket Companion Dashboard](episodes/episode_20_notes.md) | ⭐⭐ Intermediate | 15 min | Celebrate Phase 1 by combining Sprites, buttons, battery telemetry, brightness presets, NVS save, QR badge, and Pomodoro into one clean Pocket Companion. |

### Phase 2: Built-in Sensors & Media (EP21–EP40)
*Read physical inputs safely from the StickS3 PDM microphone, speaker, IR TX/RX (with verified pinout rules), and 6-axis IMU.*

| # | Episode & Lesson Notes | Level | Time | What You Build |
| :---: | :--- | :--- | :---: | :--- |
| `21` | [EP21: PDM Microphone Basics – Reading Raw Audio Samples](episodes/episode_21_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Initialize the built-in PDM microphone via `M5.Mic` (after disabling `M5.Speaker`), capture a 16kHz PCM buffer, and print min/max raw amplitude. |
| `22` | [EP22: Real-Time Sound Level Meter (RMS & Relative dBFS Bar)](episodes/episode_22_notes.md) | ⭐⭐ Beginner+ | 12 min | Calculate true RMS amplitude (DC-removed) and display a smooth relative dBFS bar meter — while understanding why uncalibrated dBFS ≠ legal dBA! |
| `23` | [EP23: Peak Hold, Clipping Alerts & Noise Threshold Trigger](episodes/episode_23_notes.md) | ⭐⭐ Beginner+ | 10 min | Add a decaying peak-hold marker, digital clipping alert (`/sample/ >= 32000`), and adjustable noise threshold line. |
| `24` | [EP24: Sound-Activated Clap Switch with Cooldown Timer](episodes/episode_24_notes.md) | ⭐⭐ Beginner+ | 10 min | Detect sharp acoustic spikes (claps) while rejecting steady room chatter using spike-vs-ambient delta and a cooldown debounce. |
| `25` | [EP25: Live Audio Waveform Visualizer (Sprite Oscilloscope)](episodes/episode_25_notes.md) | ⭐⭐ Intermediate | 12 min | Build a real-time miniature oscilloscope rendering live microphone sound waves across the 240×135 TFT at high frame rate. |
| `26` | [EP26: Built-in Speaker Basics – Safe Tones & Volume Limits](episodes/episode_26_notes.md) | ⭐ Beginner | 9 min | Generate clean audio beeps and frequency sweeps safely using `M5.Speaker` while protecting the tiny speaker coil with sensible volume caps. |
| `27` | [EP27: Playing Simple Melodies & UI Sound Effects (Non-Blocking Notes)](episodes/episode_27_notes.md) | ⭐⭐ Beginner+ | 10–12 min | Build a non-blocking melody sequencer so your StickS3 plays startup chimes and victory jingles while buttons and screen stay responsive. |
| `28` | [EP28: Switching Safely Between Speaker & Microphone (Resource Arbitration)](episodes/episode_28_notes.md) | ⭐⭐ Intermediate | 11 min | Build a clean mini voice-trigger responder that listens on the mic, cleanly hands off hardware to the speaker, plays a reply tone, and switches back. |
| `29` | [EP29: Precision Metronome & Visual Beat Beacon](episodes/episode_29_notes.md) | ⭐ Beginner | 9 min | Build a musician's pocket metronome (40–200 BPM) pairing accented 4/4 clicks with a flashing visual beat bar. |
| `30` | [EP30: Audio + Visual Alarm Mini-Project (Timer with Chimes)](episodes/episode_30_notes.md) | ⭐⭐ Beginner+ | 10 min | Upgrade the EP08 timer with selectable quick presets (30s, 1m, 5m) and a pulsing red/white alert + chime alarm. |
| `31` | [EP31: Infrared (IR) Basics – Checking Pinout & 38kHz Carrier Theory](episodes/episode_31_notes.md) | ⭐⭐ Intermediate | 10 min | Learn how IR remotes modulate 38kHz infrared light safely — and practice Ethical AI Rule #2 by verifying the StickS3 IR TX/RX pins before driving hardware. |
| `32` | [EP32: Sending Simple NEC IR Commands (Safe Hardware Verification)](episodes/episode_32_notes.md) | ⭐⭐ Intermediate | 12 min | Generate a standards-compliant 38kHz NEC infrared frame using ESP32-S3 hardware PWM (`ledc`) or ESP-IDF RMT once you insert your verified `IR_TX_PIN`. |
| `33` | [EP33: Capturing & Decoding IR Remote Pulse Trains](episodes/episode_33_notes.md) | ⭐⭐⭐ Intermediate | 12–14 min | Read incoming mark/space durations from an IR receiver pin and display decoded raw pulse lengths so you can clone real remote buttons. |
| `34` | [EP34: Building a Single-Button TV / AC Toggle Remote](episodes/episode_34_notes.md) | ⭐⭐ Intermediate | 10 min | Package a clean single-button NEC toggle sender with `BtnA` trigger, visual TX confirmation LED icon, and cooldown lock. |
| `35` | [EP35: Multi-Device IR Menu Prototype (Verify Before Deploying)](episodes/episode_35_notes.md) | ⭐⭐ Intermediate | 11 min | Build a clean 4-button IR command deck using a `struct` table (Power, Vol+, Vol-, Mute) — ready for verified pins and captured codes. |
| `36` | [EP36: Built-in IMU Basics – Accelerometer & Gyroscope Readings](episodes/episode_36_notes.md) | ⭐ Beginner | 10 min | Read 3-axis acceleration (g) and angular velocity (°/s) from the built-in IMU using `M5.Imu` — no manual I2C register math required! |
| `37` | [EP37: Computing Tilt Angle (Pitch & Roll) with Complementary Filtering](episodes/episode_37_notes.md) | ⭐⭐ Intermediate | 12 min | Convert raw X/Y/Z acceleration into real tilt angles (degrees) and smooth out hand jitter using an exponential low-pass filter. |
| `38` | [EP38: Digital Spirit Level with Live Bubble Sprite](episodes/episode_38_notes.md) | ⭐⭐ Beginner+ | 10 min | Build a super-visual carpenter's bubble level on the StickS3 screen that turns bright green when dead flat within ±1.5°. |
| `39` | [EP39: Shake Gesture Detection & Step Counter Baseline](episodes/episode_39_notes.md) | ⭐⭐ Intermediate | 12 min | Build a wearable pocket pedometer and shake detector using dynamic acceleration magnitude `/a/ - 1.0g` and peak cooldown. |
| `40` | [EP40: Phase 2 Capstone – Pocket Sensor & Media Multi-Tool](episodes/episode_40_notes.md) | ⭐⭐⭐ Intermediate | 15 min | Unite all built-in StickS3 sensors into one switchable multi-tool: Sound Meter (dBFS), Spirit Level, Step Counter, and Tone Test. |

### Phase 3: External Modules & Grove (EP41–EP60)
*Expand cleanly through Grove Port A using 3.3V logic rules, `setExtOutput`, PWM, ADC1, I2C scanning, environmental sensors, relays, servos, NeoPixels, and ToF.*

| # | Episode & Lesson Notes | Level | Time | What You Build |
| :---: | :--- | :--- | :---: | :--- |
| `41` | [EP41: Grove Port Anatomy, Voltage Rules & Pinout Verification](episodes/episode_41_notes.md) | ⭐ Beginner | 9 min | Decode the 4 Grove wires (GND, 5V, Yellow, White), learn the 3.3V logic rule for ESP32-S3, and build a hardware pre-flight checklist screen. |
| `42` | [EP42: Controlling External 5V Power (`M5.Power.setExtOutput`) Safely](episodes/episode_42_notes.md) | ⭐⭐ Beginner+ | 10 min | Toggle the Grove Port A 5V power rail in software so sensors stay unpowered during sleep or fault recovery. |
| `43` | [EP43: External Digital Inputs (Pull-Up Buttons & PIR Motion Sensors)](episodes/episode_43_notes.md) | ⭐ Beginner | 10 min | Read an external Grove button, magnetic reed switch, or PIR motion sensor safely using `INPUT_PULLUP` and edge detection. |
| `44` | [EP44: External Digital Outputs (LEDs, Buzzers & PWM Dimming via LEDC)](episodes/episode_44_notes.md) | ⭐⭐ Beginner+ | 10 min | Drive an external Grove LED unit smoothly with hardware PWM breathing (`ledc`) — no flickering software loops. |
| `45` | [EP45: Reading External Analog Sensors (ADC1 Safety & Voltage Dividers)](episodes/episode_45_notes.md) | ⭐⭐ Intermediate | 11 min | Read calibrated millivolts (`analogReadMilliVolts`) from potentiometers or analog gas/soil sensors while avoiding Wi-Fi ADC2 conflicts. |
| `46` | [EP46: I2C Bus Fundamentals (SDA, SCL, Pull-Ups & Addressing)](episodes/episode_46_notes.md) | ⭐⭐ Beginner+ | 10 min | Understand how 2 wires (`SDA` + `SCL`) talk to dozens of smart sensors simultaneously using 7-bit hex addresses. |
| `47` | [EP47: Building a Live On-Screen I2C Scanner Tool](episodes/episode_47_notes.md) | ⭐⭐ Beginner+ | 10 min | Turn your StickS3 into a pocket diagnostic probe that sweeps addresses `0x01–0x7E` on Grove Port A and prints found hex IDs live. |
| `48` | [EP48: Handling I2C Timeouts, Missing Devices & Bus Recovery](episodes/episode_48_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Build resilient field firmware that detects unplugged Grove sensors, sets `Wire.setTimeOut()`, and power-cycles `setExtOutput` automatically. |
| `49` | [EP49: Combining Multiple I2C Devices Without Address Conflicts](episodes/episode_49_notes.md) | ⭐⭐ Intermediate | 10 min | Manage a list of expected Grove devices on a shared I2C splitter hub and report ONLINE/OFFLINE health per device. |
| `50` | [EP50: Smoothing External Sensor Readings with Moving Average Filter](episodes/episode_50_notes.md) | ⭐⭐ Beginner+ | 10 min | Build a reusable circular-buffer Moving Average class to reject jittery spikes before displaying or logging data. |
| `51` | [EP51: Temperature & Humidity Sensing (SHT3x Raw I2C Pattern)](episodes/episode_51_notes.md) | ⭐⭐ Intermediate | 12 min | Read real temperature (°C) and relative humidity (%RH) from an SHT30/SHT31/SHT35 (`0x44`) directly over `Wire` — zero black-box library needed! |
| `52` | [EP52: Barometric Pressure & Altitude Probe (BMP280 / BME280 Chip ID)](episodes/episode_52_notes.md) | ⭐⭐ Intermediate | 10 min | Detect whether your `0x76`/`0x77` breakout is truly a BMP280 (`0x58`), BME280 (`0x60`), or BME680 (`0x61`), and learn the hypsometric altitude formula. |
| `53` | [EP53: Indoor Air Quality & Gas Index Safety Basics (BME680 / Raw VOC)](episodes/episode_53_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Understand MOX gas sensor warm-up, baseline drift, humidity interference, and why raw ohms ≠ certified ppm/ppb without calibration. |
| `54` | [EP54: Ambient Light Sensing & Adaptive Brightness (BH1750 Pattern)](episodes/episode_54_notes.md) | ⭐⭐ Beginner+ | 10 min | Read real Lux values from a BH1750 (`0x23`) over raw `Wire` and automatically dim/brighten the StickS3 TFT display to match room light. |
| `55` | [EP55: Multi-Sensor Environmental Station UI (Indoor Comfort Dashboard)](episodes/episode_55_notes.md) | ⭐⭐ Intermediate | 12 min | Build a clean 4-tile environmental dashboard displaying Temperature, Humidity, Light, and Battery with comfort color coding. |
| `56` | [EP56: Driving an External Relay Safely (Isolation & Fail-Safe Defaults)](episodes/episode_56_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Control low-voltage DC loads safely via an isolated relay module with active-low awareness, boot fail-safe default OFF, and lockout timer. |
| `57` | [EP57: Controlling a Servo Motor with External Power & Angle Limits](episodes/episode_57_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Sweep a micro servo cleanly (10°–170° mechanical safe bounds) using `ESP32Servo` — while respecting external 5V current budget rules. |
| `58` | [EP58: NeoPixel / WS2812 RGB LED Strip Status Indicator (Current Limits)](episodes/episode_58_notes.md) | ⭐⭐ Beginner+ | 10 min | Drive addressable WS2812B LEDs using `Adafruit_NeoPixel` while enforcing a safe brightness cap (`<= 50/255`) to keep current modest. |
| `59` | [EP59: External Time-of-Flight Distance / Presence Detection Pattern](episodes/episode_59_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Build a clean proximity-zone UI (`FAR`, `NEAR`, `ALERT`) and learn how VL53L0X (`0x29`) laser ToF sensors handle out-of-range timeouts. |
| `60` | [EP60: Phase 3 Capstone – Modular Field Sensor Hub with Auto-Detect](episodes/episode_60_notes.md) | ⭐⭐⭐ Intermediate | 15 min | Unify Grove 5V control, auto-scanning I2C discovery, moving-average smoothing, and fault recovery into one rugged field sensor hub ready for Phase 4 IoT! |

### Phase 4: Connectivity – IoT & BLE (EP61–EP80)
*Switch to `huge_app.csv` (and `min_spiffs.csv` for OTA) to connect via Wi-Fi, WiFiManager, NTP, NimBLE, ESP-NOW, MQTT, webhooks, local web APIs, and ArduinoOTA.*

| # | Episode & Lesson Notes | Level | Time | What You Build |
| :---: | :--- | :--- | :---: | :--- |
| `61` | [EP61: Switching to `huge_app.csv` & Wi-Fi Fundamentals on ESP32-S3](episodes/episode_61_notes.md) | ⭐⭐ Beginner+ | 10 min | Upgrade `platformio.ini` to `huge_app.csv` for large Wi-Fi/BLE stacks, scan nearby 2.4GHz networks, and display signal strength (RSSI). |
| `62` | [EP62: Safe Wi-Fi Credentials Management (`secrets.h` & `.gitignore`)](episodes/episode_62_notes.md) | ⭐⭐ Beginner+ | 10 min | Never leak home Wi-Fi passwords or API keys onto YouTube or GitHub! Separate credentials cleanly into `include/secrets.h` ignored by Git. |
| `63` | [EP63: Wi-Fi Auto-Reconnect & Exponential Backoff Logic](episodes/episode_63_notes.md) | ⭐⭐ Intermediate | 10 min | Keep your IoT node alive across router reboots without hammering Wi-Fi or draining the battery with non-blocking exponential backoff. |
| `64` | [EP64: Captive Portal Setup with `WiFiManager` (`StickS3-Setup`)](episodes/episode_64_notes.md) | ⭐⭐ Intermediate | 12 min | Eliminate hard-coded Wi-Fi credentials forever by broadcasting a `StickS3-Setup` hotspot portal so any phone can configure Wi-Fi in seconds. |
| `65` | [EP65: NTP Network Time Sync & Live Local Clock (Timezone Setup)](episodes/episode_65_notes.md) | ⭐⭐ Beginner+ | 10 min | Sync exact atomic time over Wi-Fi using `configTime()` and build a crisp desktop clock with timezone offset (`UTC+8` Malaysia/MYT example). |
| `66` | [EP66: BLE Fundamentals & Switching to `NimBLE-Arduino`](episodes/episode_66_notes.md) | ⭐⭐ Intermediate | 10 min | Understand BLE roles (Server/Peripheral vs Client/Central), why `NimBLE` saves huge RAM/Flash over classic `BLEDevice`, and inspect your radio address. |
| `67` | [EP67: Building a Discoverable BLE Beacon (Device Advertising)](episodes/episode_67_notes.md) | ⭐⭐ Beginner+ | 10 min | Broadcast your StickS3 name and TX power over BLE so apps like **nRF Connect** detect it immediately across the room. |
| `68` | [EP68: Creating a Custom BLE GATT Service & Notify Characteristic](episodes/episode_68_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Stream live battery + IMU readings straight to your smartphone using a custom BLE GATT Service with `READ` and `NOTIFY` properties. |
| `69` | [EP69: Two-Way BLE Control – Writing Commands from a Smartphone App](episodes/episode_69_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Receive text commands (`ON`, `OFF`, `BEEP`, custom message) written from your smartphone to control the StickS3 screen and speaker wirelessly. |
| `70` | [EP70: ESP-NOW Basics – Ultra-Fast Peer-to-Peer Without a Router](episodes/episode_70_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Send tiny telemetry structs instantaneously (< 5ms latency) directly between two ESP32/StickS3 boards with **zero Wi-Fi router needed**! |
| `71` | [EP71: MQTT Fundamentals – Topics, Brokers & First Connection](episodes/episode_71_notes.md) | ⭐⭐ Intermediate | 10 min | Understand Publish/Subscribe architecture, design a clean topic tree (`sticks3/<id>/telemetry`), and connect safely to an MQTT broker. |
| `72` | [EP72: Publishing Structured JSON Telemetry (`ArduinoJson` v7 + `PubSubClient`)](episodes/episode_72_notes.md) | ⭐⭐ Intermediate | 11 min | Bundle battery, heap, IMU magnitude, and uptime into one crisp JSON payload using `ArduinoJson` v7 and publish cleanly over MQTT. |
| `73` | [EP73: Subscribing to MQTT Command Topics (Remote Alerts & Controls)](episodes/episode_73_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Turn your StickS3 into a remote desktop notifier by subscribing to an MQTT command topic (`alert`, `clear`, custom text). |
| `74` | [EP74: MQTT Last Will & Testament (LWT) & Offline Status](episodes/episode_74_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Let the MQTT broker automatically notify dashboards the instant your StickS3 loses power or drops off Wi-Fi using LWT retained messages. |
| `75` | [EP75: Sending Telemetry to a Cloud Webhook / Google Apps Script](episodes/episode_75_notes.md) | ⭐⭐⭐ Intermediate | 12 min | POST JSON sensor telemetry securely over HTTPS (`WiFiClientSecure` + `HTTPClient`) straight into a free Google Sheet via Apps Script! |
| `76` | [EP76: Hosting a Lean Local Web Server (`/telemetry` JSON API)](episodes/episode_76_notes.md) | ⭐⭐ Intermediate | 11 min | Expose a crisp local HTTP JSON endpoint (`http://<ip>/telemetry`) directly from your StickS3 with zero cloud dependencies. |
| `77` | [EP77: Building a Mobile-Friendly HTML Control Dashboard (`PROGMEM`)](episodes/episode_77_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Serve a dark-mode responsive HTML+JavaScript dashboard straight out of StickS3 Flash (`PROGMEM`) with live polling and remote control button. |
| `78` | [EP78: Consuming an External REST API (Live Weather / Status Fetch)](episodes/episode_78_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Fetch live local weather from the free, no-key **Open-Meteo** API over HTTPS and display temperature + wind speed right on your desk StickS3! |
| `79` | [EP79: Over-The-Air (OTA) Firmware Updates on macOS (`ArduinoOTA`)](episodes/episode_79_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Update your mounted wall StickS3 wirelessly over Wi-Fi from VS Code on Mac — using `min_spiffs.csv` dual-OTA partitions! |
| `80` | [EP80: Phase 4 Capstone – Connected Environmental & Control Node](episodes/episode_80_notes.md) | ⭐⭐⭐⭐ Advanced | 15 min | Combine Wi-Fi reconnect, local `/telemetry` JSON API, BLE Beacon advertising, live battery + IMU status, and clean sprite UI in one unified IoT node! |

### Phase 5: Multi-Tasking & Edge AI (EP81–EP100)
*Build reliable dual-core FreeRTOS firmware with queues, mutexes, watchdogs, feature extraction, bare-metal TinyML header arrays, fusion, POST diagnostics, and the EP100 capstone.*

| # | Episode & Lesson Notes | Level | Time | What You Build |
| :---: | :--- | :--- | :---: | :--- |
| `81` | [EP81: Why `delay()` Breaks Real Products – Mastering `millis()` Schedulers](episodes/episode_81_notes.md) | ⭐⭐ Intermediate | 10 min | Run 3 independent periodic tasks (10Hz sensor, 2Hz UI, 0.2Hz logger) seamlessly inside one clean cooperative `loop()`. |
| `82` | [EP82: Designing Clean Finite State Machines (`enum class` + Switch)](episodes/episode_82_notes.md) | ⭐⭐ Intermediate | 11 min | Replace tangled nested `if/else` spaghetti flags with a textbook `enum class` Finite State Machine (FSM) for reliable device workflows. |
| `83` | [EP83: Hardware Timers & Safe Interrupt Service Routines (`IRAM_ATTR`)](episodes/episode_83_notes.md) | ⭐⭐⭐ Advanced | 12 min | Generate ultra-steady microsecond/millisecond ticks using an ESP32-S3 hardware timer (`hw_timer_t`) while obeying strict ISR safety rules. |
| `84` | [EP84: Ring Buffers & Fixed-Size Queues (Zero Heap Fragmentation)](episodes/episode_84_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Buffer sensor packets safely during Wi-Fi dropouts using a fixed-capacity static Ring Buffer (`push` / `pop`) with zero `malloc` or `String` churn. |
| `85` | [EP85: Diagnosing Stack Usage, Free Heap & PSRAM on ESP32-S3](episodes/episode_85_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Measure exact internal SRAM, largest contiguous free block, and PSRAM — and prove why `ps_malloc()` saves internal heap for Wi-Fi/BLE! |
| `86` | [EP86: FreeRTOS Basics – Dual-Core Architecture (`Core 0` vs `Core 1`)](episodes/episode_86_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Discover which CPU core Arduino's `loop()` runs on (`Core 1`), what runs on `Core 0` (Wi-Fi/BLE), and inspect FreeRTOS tick rate. |
| `87` | [EP87: Pinning UI & Sensor Tasks with `xTaskCreatePinnedToCore`](episodes/episode_87_notes.md) | ⭐⭐⭐ Advanced | 12 min | Spawn a dedicated high-frequency IMU sampling task pinned to Core 0 while keeping TFT rendering smooth on Core 1! |
| `88` | [EP88: Thread-Safe Data Passing with FreeRTOS Queues (`xQueueSend`)](episodes/episode_88_notes.md) | ⭐⭐⭐⭐ Advanced | 12 min | Replace fragile shared globals with a real thread-safe FreeRTOS Queue passing structured `SensorSample` frames from Producer to Consumer. |
| `89` | [EP89: Protecting Shared I2C & Display Resources with Mutexes](episodes/episode_89_notes.md) | ⭐⭐⭐⭐ Advanced | 12 min | Prevent garbled screens and corrupted I2C transactions when two tasks compete for the exact same peripheral using `xSemaphoreCreateMutex()`. |
| `90` | [EP90: Watchdog Timers (TWDT) & Automatic Fault Recovery](episodes/episode_90_notes.md) | ⭐⭐⭐⭐ Advanced | 11 min | Arm the ESP32-S3 Task Watchdog Timer (`esp_task_wdt`) so a frozen sensor or infinite loop triggers a clean self-reboot within 5 seconds! |
| `91` | [EP91: Feature Engineering on the Edge (Mean, Std Dev, RMS, ZCR)](episodes/episode_91_notes.md) | ⭐⭐⭐ Intermediate | 12 min | Summarize 256 raw audio samples into just 4 compact numerical features (`mean`, `std`, `rms`, `zcr`) — the gateway to lightweight TinyML! |
| `92` | [EP92: Rule-Based vs Z-Score Anomaly Detection (On-Device Alerts)](episodes/episode_92_notes.md) | ⭐⭐⭐ Intermediate | 11 min | Flag abnormal vibration or shock spikes automatically using an online statistical **Z-Score** ($z = /x - \mu/ / \sigma$) calibrated right on the StickS3! |
| `93` | [EP93: Bare-Metal TinyML Architecture – Why C++ Header Arrays Beat Bloat](episodes/episode_93_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Understand how to deploy trained Python/scikit-learn models on ESP32-S3 with **zero TensorFlow Lite bloat** using clean `weights.h` + `engine.h` C++ headers! |
| `94` | [EP94: Building a Bare-Metal Multi-Class Softmax Classifier (`weights.h`)](episodes/episode_94_notes.md) | ⭐⭐⭐⭐ Advanced | 12 min | Classify StickS3 posture cleanly into 3 states (`FLAT`, `UPRIGHT`, `TILTED`) using matrix-vector multiplication + numerically stable Softmax! |
| `95` | [EP95: Running a Tiny Dense Neural Network (MLP Forward Pass & Timing)](episodes/episode_95_notes.md) | ⭐⭐⭐⭐ Advanced | 12 min | Execute a genuine 2-layer Dense Neural Network (`4 -> 6 ReLU -> 2 Sigmoid`) from scratch in pure C++ and benchmark exact microsecond latency! |
| `96` | [EP96: Sensor Fusion Basics – Combining IMU + Audio Signals](episodes/episode_96_notes.md) | ⭐⭐⭐⭐ Advanced | 12 min | Reduce false alarms dramatically by fusing two independent senses — requiring elevated **both** sound energy AND vibration before flagging an event! |
| `97` | [EP97: Power Profiling & Battery-Aware Duty Cycling](episodes/episode_97_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Build smart battery-aware firmware that dims the screen and slows sampling when Li-Po drops below 40% and 20%! |
| `98` | [EP98: Fail-Safe Firmware Hardening, Boot Self-Test (POST) & Error Codes](episodes/episode_98_notes.md) | ⭐⭐⭐⭐ Advanced | 11 min | Run a structured Power-On Self-Test (POST) checking IMU, Battery, PSRAM, Heap, and Reset Cause — displaying crisp error codes on boot! |
| `99` | [EP99: AI-Assisted Documentation, Unit Checks & Release Tagging](episodes/episode_99_notes.md) | ⭐⭐⭐ Intermediate | 10 min | Build a clean firmware version banner (`SEMVER v1.0.0`), document build metadata (`__DATE__`), and ship reproducible GitHub releases ethically! |
| `100` | [EP100: Final Capstone – Autonomous Edge-AI Multi-Sensor Companion](episodes/episode_100_notes.md) | ⭐⭐⭐⭐⭐ Capstone | 15–20 min | The grand finale of our 100-episode journey! Combine POST self-test, FreeRTOS queue, Mutex-protected UI, IMU + Audio fusion, bare-metal anomaly score, Watchdog, NimBLE Beacon, and QR code docs into one cohesive flagship firmware! |

---

## 🚀 Quick GitHub Deployment (How to Push This Pack)

If you unzipped this package directly into your cloned `ismailsakdo/m5stack` repository root:

```bash
git status
git add README.md QUICKSTART_MAC_PIO.md ETHICAL_AI_GUIDE.md LICENSE template/ episodes/
git commit -m "Complete 100-episode M5Stack StickS3 README and lesson guides"
git push origin main
```

---

## 🤝 Contributing & License

Open for educational use, workshops, classrooms, and remixing! Feel free to **fork, star, and adapt** this curriculum for your own hardware classes or YouTube series.  
Released under the [MIT License](LICENSE).

---

*Built with care for makers learning embedded systems the right way: verify first, automate second.*
