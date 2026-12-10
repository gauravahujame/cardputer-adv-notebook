# Cardputer ADV Notebook

Project scaffolded from the Cardputer ADV boilerplate for the **M5Stack Cardputer ADV only**. It currently runs the template's hardware diagnostics application. Notebook features have not been implemented yet. The project includes pinned M5Stack libraries, release packaging, tests, and ADV-specific hardware documentation. It stores no credentials or persistent settings and does not format the SD card.

## Get started

```sh
./scripts/bootstrap.sh
./scripts/build.sh
./scripts/test.sh
./scripts/package.sh
./scripts/verify.sh
```

`bootstrap.sh` needs network access. The project targets the ESP32-S3FN8 with 8 MB flash and does not require PSRAM. The example application in [`src/main.cpp`](src/main.cpp) shows system, keyboard, power/storage, Wi-Fi scan, and IMU diagnostics. Enter or the arrow keys change pages; `A` plays a brief tone and `W` starts an asynchronous Wi-Fi scan. Wi-Fi scans do not connect or save passwords. Serial diagnostics use 115200 baud.

Replace the diagnostic pages with your application while retaining `M5Cardputer.begin()`, `M5Cardputer.update()` in the loop, bounded rendering, and the ADV-specific library pins. See [architecture](docs/architecture.md), [hardware](docs/hardware.md), and [source registry](docs/sources.md) before changing peripheral code. `scripts/sync-reference.sh` downloads official schematics and the pinned upstream sources for offline inspection.

## Documentation

- [Architecture and extension points](docs/architecture.md)
- [Hardware and pinout](docs/hardware.md), [pinout table](docs/pinout.md)
- [Display](docs/display.md), [keyboard](docs/keyboard.md), [audio](docs/audio.md), [power](docs/power.md), [storage](docs/storage.md), [networking](docs/networking.md)
- [Build workflow](docs/firmware-build.md), [partition layout](docs/partition-tables.md), [artifact compatibility](docs/firmware-compatibility.md), [validation status](docs/validation-status.md)

## Firmware artifacts

`scripts/package.sh` writes `dist/cardputer-adv-app.bin` for a compatible app partition and `dist/cardputer-adv-standalone.bin` for direct flash at address zero. It also writes `manifest.json`, `SHA256SUMS`, and `INSTALL.md`. The standalone image contains the bootloader, partition table, OTA metadata, and app; installing it can make existing flash data inaccessible. Back up device data before installing. The app-only image must never be flashed at address zero. Launcher behavior has not been validated; see [compatibility](docs/firmware-compatibility.md).

The [GitHub workflow](.github/workflows/release.yml) builds and checks these files on a manual run. Pushing a `v*` tag publishes the verified files as a GitHub Release. No workflow flashes hardware. To install locally, use `scripts/flash.sh PORT dist/cardputer-adv-standalone.bin --confirm-overwrite` after reviewing its impact and connecting an ADV by USB.

Physical ADV checks for display orientation, all keys, Wi-Fi scanning, SD, audio, battery, and IMU remain necessary. Compilation is not device validation.
