# Verification and remaining work

Dated bench results. Plans are in the [implementation plan](development/implementation-plan.md) and the present state in [current status](development/current-status.md).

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

## Version 0.4

- Saved a separate copy of current settings and partition records. The new full-flash read stopped before completion. The earlier full backup and 0.3 build remain private.
- Verified the dual-slot USB flash, rejection of an unsigned package and a successful signed update sent directly to the board over Wi-Fi. After restart, the authenticated dashboard and Blynk reconnected. Both clock settings worked and 12-hour mode persisted.
- Verified round-trip storage of all 12 emoji through the board API and restored the prior note and page. The actual glyphs and touch picker still need a visual and hands-on check.
- Upgraded the test emulator, matched the installed APK checksum and checked the robot dashboard, 12-hour clock and both widgets with simulated readings. The Android and browser file pickers have not been tested end to end with a real update.

## Firmware 0.5.1 and Android 0.5

- Installed both 0.5 and its Wi-Fi metadata fallback update over the signed LAN endpoint. Confirmed Blynk, BLE, the saved session and firmware version after reboot.
- Checked 12 consecutive 1,024-byte screen frames, Music mode on entry and exit, and all four lighting presets. Restored the prior page and light settings. The LED checks read firmware output commands.
- Verified a paused Windows session with a title, artist and duration on the board. Confirmed the Music screen reported media gestures enabled and displayed nonempty track rows while the Windows helper ran.
- Checked the four time-of-day layouts in headless Chrome using a captured OLED face and simulated clock and weather. The signed APK contains the same dashboard HTML. Test live Android performance, physical touch gestures, light output and actual playback on the target devices.

## Version 0.6

- Installed the signed update over Wi-Fi. The upload connection reset during the reboot. Verified the running version, clock, Wi-Fi power setting, Bluetooth, Blynk, Windows track presence and matching dashboard HTML on the live board.
- Checked OLED traffic and repeated-frame reuse against 0.5.1. [Power notes](power.md) give the measured workload and example battery calculations.
- Verified Android signatures against the previous APK and tested the dashboard cache in Node. The physical phone and actual battery runtime still need a direct test.

## Version 0.7

- Installed the signed 1,560,013-byte image over Wi-Fi. Read back the firmware version and the saved birthday on the board. The date is private. After the tests, the board reported 80 MHz, Wi-Fi sleep enabled and zero OLED transfer errors.
- Sent six notification categories, a shake event, a low laptop battery flag and a short playback signal to the board. Verified reaction names in the live OLED feed and the return to the actual paused Windows session. No music playback or battery discharge was required.
- Checked the installed Windows sign-in shortcut launches one updated helper. Track data was available over Wi-Fi during a Bluetooth disconnect. Windows confirmed the BLE link again on the final check.
- After the touch timeout, verified “Looking around” and “Napping” on the board with an idle signal and “Welcome back” with an active signal. Restored the actual Windows status.
- Built the Android APK and checked that its signing certificate matches 0.6. Ran the category and shake logic with simulated Java inputs. Ran five dashboard tests with `node --test tests/mirror.cjs`. Firmware compile-time checks in `reaction_checks.h` simulate the idle, return, calendar, tap, battery and rollover cases.
- Still to try in person on 0.7 are the complete focus celebration, long idle intervals, actual taps and phone motion, Android permissions and incoming notifications. See [how to trigger each reaction](reactions.md).

## Still to validate

- Inspect physical OLED output in four orientations, touch timing, driver ratings and actual light output. No camera or physical touch feedback was available.
- Test five-tap pairing, notification access, media artwork, background weather refresh and reconnect behavior on the intended phone.
- Set up the separate Blynk mobile layout if desired. The phone browser can use the local dashboard directly.
- Validate battery telemetry after installing a compatible gauge.
- Choose a license before distribution. Historical sketches other than the recovered version were not verified.
