# Ethical AI Coding Guide for M5Stack StickS3

This guide accompanies the 100-episode series and gives learners, teachers, and workshop facilitators a repeatable verification workflow.

## The 4 Golden Rules
1. **Never paste secrets:** Always scrub Wi-Fi passwords, bearer tokens, and Google Apps Script deploy IDs before asking an AI tool for help. Use `include/secrets.h` + `.gitignore`.
2. **Verify pins & API versions on hardware:** Always cross-check raw GPIO pins (IR TX/RX, Grove Port A SDA/SCL, ADC1) against `docs.m5stack.com` and verify whether code targets **Arduino-ESP32 v2.x (`espressif32@6.12.0`)** or v3.x.
3. **Question calibrated claims:** Raw microphone `dBFS` ≠ certified `dBA SPL`; raw MOX gas resistance ≠ certified `ppm`. Always disclose calibration status transparently.
4. **Test incrementally:** Never flash a 300-line AI rewrite at once. Build → verify on screen/serial → commit working state → add one feature.

## Copy-Paste AI Code Review Prompt
> "Act as a strict embedded C++ reviewer for **M5Stack StickS3 (ESP32-S3, `M5Unified`, `espressif32@6.12.0` / Arduino-ESP32 v2.x, `ArduinoJson` v7, `NimBLE-Arduino` v1.4)**. Flag: (1) legacy `M5StickC` headers, (2) unverified hardcoded GPIO numbers, (3) blocking `delay()` inside `loop()`, (4) v3.x API mismatches (`ledcAttach`, `esp_now_recv_info`, `timerBegin(freq)`), (5) heap/String churn or missing mutexes, and (6) hardcoded secrets. Give a numbered checklist only."

## Pre-Release Verification Rubric
- [ ] Clean build (`pio run`) with zero errors.
- [ ] Hardware test confirms buttons, display, sensors, and power behave as documented.
- [ ] `git status` confirms no `include/secrets.h`, `.pio/`, or `.DS_Store`.
- [ ] `README.md` and episode notes match the actual code shipped.
