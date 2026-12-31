# Verification and remaining work

## Bench checks, 31 December 2026

- Recovered one earlier Arduino sketch and removed its credential definitions. The original remains outside the repository.
- Identified an ESP32-C3 revision 0.4 with 4 MB flash on COM10. Saved a full private flash backup before writing.
- Built and flashed the integrated version. The final image used 1,454,871 bytes of the 3,145,728-byte app partition. Flash verification passed.
- Confirmed OLED acknowledgement, network association, Blynk TLS connection and local API access over USB and LAN. The final build connected to Blynk after a retry at about 22 seconds.
- Applied V9 and V22 corrections and eight web widgets. Verified a Blynk page command through the local state API and restored the face. Rechecked timer start, pause and reset after the final upload.
- Built and verified a debug-signed companion APK. No Android device was attached.

## Still to validate

- Inspect physical OLED output in four orientations, touch timing, driver ratings and actual light output. No camera or physical touch feedback was available.
- Pair a phone and test BLE controls, notification access, media artwork, YouTube Music, weather, and reconnect behavior. Confirm foreground and background behavior on the intended phone.
- Set up the separate Blynk mobile layout if desired. The phone browser can use the local dashboard directly.
- Hardware battery telemetry needs a confirmed sensing circuit. Leave the battery fields unused.
- Choose a license before distribution. Historical sketches other than the recovered version were not verified.
