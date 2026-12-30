# Quick Start: macOS + VS Code + PlatformIO (M5Stack StickS3)

## 1. Install Tools
1. Install **Visual Studio Code** for macOS (Intel or Apple Silicon).
2. Open **Extensions** (`Cmd+Shift+X`) → search **PlatformIO IDE** → click **Install**.
3. Wait for PlatformIO Core to finish installing, then reload VS Code.

## 2. Create Your First Project Manually (No Bloat)
```bash
mkdir -p M5StickS3_EP01/src
cd M5StickS3_EP01
```
Copy `template/platformio.ini` and `template/src/main.cpp` into this folder, then open `M5StickS3_EP01` via **File → Open Folder...** in VS Code.

## 3. Build, Upload & Monitor
```bash
pio run                 # Compile only
pio run -t upload       # Compile + flash over USB-C
pio device monitor -b 115200
```

## 4. Common macOS Fixes
| Symptom | Fix |
| :--- | :--- |
| No `/dev/cu.usbmodem*` port found | Swap to a true **data** USB-C cable (many power-bank cables lack data lines). |
| Upload hangs at `Connecting...` | Hold side/power button until green LED blinks (**Download Mode**), release, retry Upload. |
| Serial Monitor prints nothing | Confirm `-DARDUINO_USB_CDC_ON_BOOT=1` is present in `platformio.ini` and add `delay(600);` after `Serial.begin(115200);`. |
| `Sketch too big` error | Switch `board_build.arduino.partitions` from `default_8MB.csv` to `huge_app.csv`. |
| OTA upload unavailable | Use `min_spiffs.csv` (see [EP79](episodes/episode_79_notes.md)). |
| Wi-Fi never connects | ESP32-S3 is **2.4 GHz only** — switch off 5 GHz-only SSIDs. |
