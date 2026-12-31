# Desk Buddy

An ESP32-C3 desk companion with a 128×64 OLED, touch gestures, two independent lights, Blynk controls and a local web panel. The device can animate faces and run timers offline. Network time, Blynk and phone features depend on connectivity.

## Start here

1. Connect the board by USB. Close Arduino Serial Monitor and run `./DeskBuddy.ps1 -ShowKey` in PowerShell 7 from this folder. Change the port with `-Port COM10` if needed. Alternatively, send `key` with a newline at 115200 baud. Status lines include the current IP every ten seconds.
2. On the same trusted Wi-Fi network, open the printed HTTP address. Sign in as **buddy** with the 24-character USB key. This interface uses HTTP Basic authentication. The key and contents travel unencrypted on the LAN. Keep the port private. Never post a screenshot of the key or a serial transcript containing it.
3. Choose the Face page for expressions, Timer for focus sessions or Music for track information. Settings save about two seconds after a change. The device publishes saved controls on Blynk reconnect. Commands issued while disconnected may be overwritten.
4. To change networks, send `wifi network name|password` over USB with a newline. This stores a local override and restarts the board. Keep serial logs private.

### Automatic faces

On page 0 enable Automatic and Idle faces. The idle delay defaults to 60 seconds and can be set to 15–900 seconds. The first idle expressions are curious, tired and sleepy. All 24 expressions participate. Picking a face resets the delay and keeps automatic mode enabled. Disable Automatic to lock a face. Animation speed only changes motion within a face.

### Touch

| Gesture | Normal | Music |
|---|---|---|
| Tap | Happy in automatic mode | Play or pause |
| Double | Love in automatic mode, next face in manual mode | Next track |
| Triple | Next page | Previous track |
| Four taps | Enter music mode | Return to face |
| Hold 1–2 seconds | Sleep | Volume up |
| Hold 2 seconds or longer | Return to face | Volume down |

Any gesture wakes a sleeping device. Release after each hold. For custom eyes, select one to eight images in the local panel, or load a previously exported .hex pack. Each frame is a 32×32 monochrome bitmap. White pixels light up. Uploading replaces the single saved pack. Choose a neutral face to preview it.

## Android

Version 0.2 adds a dashboard that uses the saved LAN address and USB key. Tap **Open dashboard** after setup. Subsequent launches go directly to controls. The dashboard works without notification access. Use **Connection settings** to change the phone name. When the correct Bluetooth device is connected, you can assign that name to it from the dashboard.

The OLED briefly identifies BLE, dashboard and Blynk cloud connections. The BLE name comes from the peer's Device Name characteristic, or a saved alias, or a short device identifier. Browsers report a platform label unless you save a custom name in the local panel. Cloud reconnection only identifies Blynk. The native Blynk app does not report individual viewers to the firmware.

Pair **Desk Buddy** in Bluetooth settings for media keys. To add metadata, install the locally built debug APK at `companion/build/DeskBuddy.apk` on Android 8 or later. Enter the device IP and USB key and tap **Save and test**. Enable notification access only if you trust the app with access to your notifications and active media sessions. Revoke access to stop the service.

- The service polls Android media sessions every five seconds. Title, artist, album, playback state, app package and duration are forwarded to the linked Blynk account when online. Position and available monochrome cover art stay on the LAN. Media applications may omit these fields.
- Optional alerts send titles from one specified package to the device. Leave the field blank to disable. The last alert stays visible on page 7 until replaced or rebooted.
- For optional weather, enter city coordinates as latitude,longitude without spaces. The phone requests current conditions from [Open-Meteo](https://open-meteo.com/) every 30 minutes. The board forwards temperature and conditions to Blynk. A connected companion with notification access is needed for updates.
- Build with `./companion/build.ps1` on Windows with Android Studio's bundled JDK, Android SDK platform 35 and Build Tools 35.0.0. The local debug signing key is under the ignored build folder. Keep it to install updates.

## Firmware

Use [DeskBuddy.ino](firmware/DeskBuddy/DeskBuddy.ino). The [archived sketch](archive/robu/robu.ino) is the earlier recovered version with credentials removed. Give each sketch its own ignored secrets.h if building both. Copy example.h to secrets.h only when no local configuration exists. Set your Blynk template, token and Wi-Fi details. Never share compiled firmware, backups, credentials or signing keys.

| Module | Connection |
|---|---|
| ESP32-C3 SuperMini | 4 MB flash, native USB CDC |
| SSD1306 | SDA GPIO4, SCL GPIO5, 0x3C, default 180° |
| TTP223 | GPIO7 active high |
| Two-pin multicolour LED | GPIO6 on/off only |
| Heart driver | GPIO3 active high MOSFET |

The existing build uses 3.3 V logic. See [optional battery monitor](docs/battery.md). The firmware does not manage charging. Clock uses India time (UTC+05:30).

Tested toolchain: ESP32 Arduino 3.3.12, Adafruit SSD1306 2.5.18, GFX 2.0.1, BusIO 1.17.4, Blynk 1.4.0, NimBLE-Arduino 2.6.1. Select ESP32C3 Dev Module, USB CDC On Boot enabled and Huge APP partition. From the project root with arduino-cli on PATH:

```powershell
$board = 'esp32:esp32:esp32c3:CDCOnBoot=cdc,PartitionScheme=huge_app'
arduino-cli compile -b $board --build-path build firmware/DeskBuddy
arduino-cli upload -b $board -p COM10 --input-dir build firmware/DeskBuddy
./DeskBuddy.ps1 -TestTimer
```

Check the port and board before uploading. The timer test starts, pauses and clears a short test session only if idle. See [dashboard mapping](docs/blynk.md) and [verification notes](docs/roadmap.md).
