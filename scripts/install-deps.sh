#!/usr/bin/env bash
# Install the pinned firmware toolchain. CI and contributors share these versions.
# Set ARDUINO_DIRECTORIES_USER to keep the libraries apart from your own.
set -euo pipefail
index=https://espressif.github.io/arduino-esp32/package_esp32_index.json
core=esp32:esp32@3.3.12
libraries=(
  "Adafruit SSD1306@2.5.18"
  "Adafruit GFX Library@2.0.1"
  "Adafruit BusIO@1.17.4"
  "Blynk@1.4.0"
  "NimBLE-Arduino@2.6.1"
)
cli=${ARDUINO_CLI:-arduino-cli}
"$cli" core update-index --additional-urls "$index"
"$cli" core install "$core" --additional-urls "$index"
"$cli" lib update-index
"$cli" lib install --no-deps "${libraries[@]}"
