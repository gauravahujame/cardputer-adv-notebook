# Starter architecture

`src/main.cpp` is a small diagnostics application rather than a reusable UI framework. `setup()` initializes M5Cardputer, display rotation, and the SD bus. `loop()` polls the Cardputer keyboard, completes an asynchronous Wi-Fi scan, and redraws when state changes or a live diagnostic page needs refreshing. `src/keyboard_navigation.h` normalizes ADV arrow keys and their bare punctuation equivalents for page navigation.

The application uses M5Cardputer, M5Unified, and M5GFX for peripherals. It reads battery voltage, SD capacity, and IMU data without treating a missing peripheral as fatal. Wi-Fi scanning never joins a network. Audio uses a short tone only on an explicit key event. No credentials, issue data, or device settings are written.

When replacing the diagnostics with an application, keep keyboard polling in `loop()` and move slow work to asynchronous or bounded operations. Draw only when data changes or on a bounded refresh interval. Read the relevant subsystem note and pinned library source before using a new peripheral. Keep secrets out of source and logs.

`platformio.ini` pins the toolchain and libraries. `partitions.csv` and `flash-layout.json` define and verify the standalone flash layout. `scripts/capture-layout.py` records PlatformIO's resolved offsets; `scripts/release.py` packages images only after checking those offsets and the built partition table. `scripts/flash.sh` is opt-in and requires an explicit confirmation argument.
