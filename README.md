# Desk Buddy · 0.8

> 0.8 is in development and has not run on a board yet. The published APK is 0.7. See [current status](docs/development/current-status.md).

A touch-controlled ESP32-C3 companion with 24 automatic expressions, a monochrome OLED, focus sessions, music gestures and a shared Android and browser dashboard.

[Android APK](downloads/DeskBuddy-0.7.apk) · [Blynk pins](docs/blynk.md) · [Battery runtime](docs/power.md) · [Battery monitor](docs/battery.md) · [Test notes](docs/roadmap.md) · [Contributing](CONTRIBUTING.md)

<img src="docs/afternoon.png" width="265" alt="Desk Buddy home with the live OLED robot, weather and focus timer"> <img src="docs/widgets.png" width="265" alt="Android home screen with the focus timer and shortcuts widgets">

Dashboard previews use a real OLED face with sample readings. Widget preview from the Android emulator. The [0.7 APK](downloads/DeskBuddy-0.7.apk) is a debug-signed test build.

[12 automatic reactions](docs/reactions.md) · [Touch controls](docs/touch.md) · [Signed Wi-Fi updates](docs/ota.md)

## Build what you have

Only an ESP32-C3 is required. Choose a [hardware profile](docs/hardware/profiles.md) for a build with or without an OLED, a touch sensor and up to eight lights.

- [Wiring and usable pins](docs/hardware/wiring.md)
- [Lights](docs/hardware/lighting.md)
- [Optional and missing parts](docs/hardware/optional-components.md)

Apps read what is fitted from the [capability API](docs/api/capabilities.md).

## Live dashboard

Tap the robot to enlarge the OLED feed. The visor shows the actual board pixels, including expressions, notes, alerts and the Music page. Pairing digits stay on the device. Home checks for changes every 220 ms while the live controls are visible. Unchanged pixels stay cached and overlapping requests are skipped. Wi-Fi delays can hide short blinks. The scene uses India time, with morning from 05:00, afternoon from 12:00, evening from 17:00 and night from 20:00.

<img src="docs/morning.png" width="195" alt="Sunrise"> <img src="docs/afternoon.png" width="195" alt="Afternoon"> <img src="docs/evening.png" width="195" alt="Sunset"> <img src="docs/night.png" width="195" alt="Crescent moon">

Home has a switch for each fitted light, and a combined button when there are several. The robot's chest and antenna show the actual light output commands. A two-wire colour LED controls its own colours.

## Connect

1. Install the matching firmware and the Android app, or open [deskbuddy.local](http://deskbuddy.local/) on the same trusted Wi-Fi. If the address doesn't resolve, triple tap to cycle to Status and use the IP shown there. An existing app installation retains the saved key.
2. Tap the touch sensor **five times quickly**. Enter the six digits from the OLED within 60 seconds. A code expires after five failed guesses or one successful pairing. Without touch or an OLED, [pair over USB](docs/hardware/optional-components.md#pair-without-touch-or-an-oled). The phone remembers the device key. The browser uses a cookie for 30 days.
3. On Android, open **More → Phone & pairing settings** to pin **Buddy focus** and **Buddy shortcuts**. If your launcher doesn't support pinning, long press the home screen, select Widgets and find Desk Buddy. The refresh arrow reads current state. Android may delay background updates.
4. Open **More → Weather**, find a city and select a result. Android requests a refresh on launch and schedules a network job every 30 minutes. The browser refreshes older readings when opened. Use Refresh now for an immediate check. The OLED marks cached readings older than 90 minutes. The ESP needs the app or browser to fetch new conditions.

The local protocol uses unencrypted HTTP. Pair on a private network and keep the device off the public internet. A recovery key remains available over USB at 115200 baud by sending `key` followed by a newline, or using `./DeskBuddy.ps1 -ShowKey`. Treat that value as a password. Use `wifi network name|password` with a newline over USB to change Wi-Fi.

## Everyday use

**Home** shows the current mood, weather and timer. Pick a screen, send a note, or put the OLED to sleep. **Style** controls the lights, themes, motion, brightness, contrast inversion, rotation and custom eyes. Select one to eight images or import a .hex pack. The uploader turns each image into 32×32 white-on-black pixels. Export the new pack before replacing your saved one.

**Focus** starts a 5–120 minute work session and opens the timer screen automatically. The next phase is a five-minute break. On the timer screen, tap once to start, pause or resume and twice to reset. Timer sessions run on the board and stop on reboot. Change duration before a session. Set a reminder message and interval here as well. Clear the message to disable reminders.

**Music** is third in the picker and Home grid. Opening it enables gestures automatically, including from the Music tab. Leaving the OLED Music page disables them. Media keys control the connected Bluetooth host. See [Windows media relay](docs/windows.md) for laptop track details. Pair with Desk Buddy for media keys. For track and artwork display, grant notification access only if you trust the companion with notification and active session data. The app can send a reaction category for incoming notifications. Optional alerts forward titles for one specified package. Leaving the field empty disables title forwarding. Android track metadata and weather are sent to the linked Blynk account, artwork stays on the LAN. Notification access is independent of weather.

**Touch picker** · Hold for three seconds and release. Tap once for next, twice to open, three times for previous. Hold for one second to cancel. All eight pages, Sleep and OLED off work from the sensor. [Complete touch guide](docs/touch.md)

**Clock** · Open Style → Display → Clock format. The board remembers your choice of 12-hour with AM/PM or 24-hour time. Home and the OLED clock use India time.

**Emoji** · Home → OLED notes includes 12 pixel icons. Send one by itself for a large icon or combine with a note.

The idle sequence starts curious, tired, then sleepy. The delay defaults to one minute and adjusts from 15 to 900 seconds. All 24 faces rotate automatically. Sleep and power off override the normal display until the device wakes. The connection banners use a Bluetooth device name, saved alias or short identifier. A browser can customize its label under More.

## Android build

Use PowerShell 7 on Windows with Android platform 35, Build Tools 35.0.0 and Android Studio's JDK or your own through `JAVA_HOME`. Run `./companion/build.ps1`. It extracts the exact HTML from firmware/DeskBuddy/page.h and packages it with the Android controls and widgets. The debug APK is in companion/build. Preserve build/debug.jks privately to sign updates. The published APK is a personal test build. A different signing certificate requires uninstalling and pairing again.

## Firmware

Use [DeskBuddy.ino](firmware/DeskBuddy/DeskBuddy.ino). The [archived sketch](archive/robu/robu.ino) is the earlier recovered version with credentials removed. Give each sketch its own ignored secrets.h if building both. Copy example.h to secrets.h only when no local configuration exists. Set your Wi-Fi details. Blynk is optional, so its token can stay empty. Never share compiled firmware, backups, credentials or signing keys.

The default profile matches the [prototype wiring](docs/hardware/wiring.md#prototype). See [optional battery monitor](docs/battery.md). The firmware does not manage charging. Clock uses India time (UTC+05:30).

Library versions are pinned in [install-deps.sh](scripts/install-deps.sh). See [building and testing](docs/development/building-and-testing.md). Use ESP32C3 Dev Module with USB CDC On Boot enabled and Minimal SPIFFS (1.9 MB APP with OTA). Follow [first installation and subsequent updates](docs/ota.md). The old Huge APP partition cannot receive updates.

Run `./DeskBuddy.ps1 -TestDashboard -TestTimer` over USB on an idle device. See [dashboard mapping](docs/blynk.md) and [verification notes](docs/roadmap.md).
