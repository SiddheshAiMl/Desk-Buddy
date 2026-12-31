# Verification and remaining work

## Bench checks, 31 December 2026

- Recovered one earlier Arduino sketch and removed its credential definitions. The original remains outside the repository.
- Identified an ESP32-C3 revision 0.4 with 4 MB flash on COM10. Saved a full private flash backup before writing.
- Built and flashed the integrated version. The final image used 1,454,871 bytes of the 3,145,728-byte app partition. Flash verification passed.
- Confirmed OLED acknowledgement, network association, Blynk TLS connection and local API access over USB and LAN. The final build connected to Blynk after a retry at about 22 seconds.
- Applied V9 and V22 corrections and eight web widgets. Verified a Blynk page command through the local state API and restored the face. Rechecked timer start, pause and reset after the final upload.
- Built and verified a debug-signed companion APK. No Android device was attached.

## Version 0.2

- The owner confirmed Android Bluetooth pairing and media controls. The updated companion adds a LAN dashboard and optional naming of the paired device.
- Verified all 24 expression IDs occur exactly once in the idle sequence. On hardware, the face was calm at 55 seconds and curious after the first minute.
- The firmware checks for an optional MAX17048. With no sensor attached, it reports unavailable and skips battery publishing.

## Version 0.3

- Flashed and verified the ESP32-C3. Checked that a fresh browser gets the pairing page, private state rejects an unauthenticated request and the paired dashboard loads. The board reconnected to Blynk after an initial timeout.
- On hardware, started a focus session, checked that the timer screen opened and counted down, then paused, resumed and reset it. Verified that the original screen returned. A full focus and break cycle still needs a timed test.
- Sent a live Open-Meteo reading to the board and verified the saved conditions. City selection stays out of the source and packaged app.
- Reassigned two web controls to animation and focus duration in Blynk. See [the mobile layout and pin list](blynk.md).
- Built and verified the debug-signed APK. Tested the dashboard and pinned both widgets in an Android emulator with a simulated device. Started a countdown with the Focus widget. Checked both widget layouts after the final update and matched the installed APK checksum to the download.

## Still to validate

- Inspect physical OLED output in four orientations, touch timing, driver ratings and actual light output. No camera or physical touch feedback was available.
- Test five-tap pairing, notification access, media artwork, background weather refresh and reconnect behavior on the intended phone.
- Set up the separate Blynk mobile layout if desired. The phone browser can use the local dashboard directly.
- Validate battery telemetry after installing a compatible gauge.
- Choose a license before distribution. Historical sketches other than the recovered version were not verified.
