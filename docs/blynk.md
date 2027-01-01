# Blynk controls

Blynk is optional. Leave the token empty, or [compile it out](adr/0004-blynk-optional.md).

The web dashboard has two rows. On a phone use the responsive local panel, or recreate these rows in Blynk mobile developer mode using the same virtual pins. Mobile layout has not been applied.

| Row | Switch | Switch | Slider | Slider |
|---|---|---|---|---|
| Lighting and display | Heart V2 | Multicolour V1 | Page V9 | Brightness V4 |
| Personality | Animations V5 | Music V16 | Focus minutes V19 | Speed V13 |

Use steps of one and send sliders on release. Switches use 0 and 1. The board selects faces automatically. Music mode switches to page 6. Turning it off selects page 0.

For the [native mobile editor](https://docs.blynk.io/en/blynk.apps/constructor), open Blynk IoT with the same account, tap the wrench, choose Desk Buddy and use + to add the controls above. Add V27 as a percentage gauge only if a MAX17048 is installed. Return to the device view to operate the widgets. The companion APK provides these controls over the LAN independently of Blynk mobile layout.

| Pin | Type and use |
|---|---|
| V0–2 | V0 retired, V1 multicolour, V2 heart |
| V3 | Retired manual control. Expressions always run automatically. |
| V4 | Integer 1–255 contrast |
| V5 | Animation switch |
| V6 | Integer 0–3 for 0°, 90°, 180°, 270° |
| V7 | Inversion switch |
| V8 | Message string |
| V9 | Integer 0–7 for face, clock, message, status, weather, timer, music, alert. Music is third in the picker and Home grid. Its existing wire value stays 6. |
| V10 | Sleep switch |
| V11 | Integer 0–4 for rounded, circle, square, narrow, uploaded |
| V12 | Integer 0–9 for face decoration |
| V13 | Integer 1–10 animation speed |
| V14 | Integer 0–20 motion variations |
| V15–16 | V15 reserved for compatibility, V16 music mode |
| V17 | Command 0 idle, 1 play/pause, 2 next, 3 previous, 4 volume up. Hold touch for volume down. |
| V18 | Bluetooth connection indicator |
| V19 | Focus minutes 5–120, firmware default 25 |
| V20 | Command 0 idle, 1 start/resume, 2 pause, 3 reset. A completed session starts a five-minute break. |
| V21 | Reminder string, empty disables |
| V22 | Reminder interval 1–1440 minutes, default 60 |
| V23–24 | Temperature in °C (double) and conditions (string) |
| V25 | Wi-Fi connected indicator. Use Blynk online status for disconnects. |
| V26–27 | V26 reserved for voltage, V27 percentage only with a working MAX17048 |
| V28–29 | Local seconds remaining and state (0 idle, 1 running, 2 paused, 3 break) |
| V30–32 | Track, artist, album strings |
| V33 | 0 stopped, 1 playing, 2 paused |
| V34 | App package string |
| V35–36 | Track position and duration in seconds. Position updates stay local to limit cloud traffic. Cloud range currently ends at 3600. |
| V37 | Local alert string |
| V38 | Local preset 0 individual, 1 heart, 2 multicolour, 3 both, 4 off |
| V39 | Local OLED power |

The template has 35 existing streams. V28, V29 and V37–39 are local fields. No battery readings are synthesized. Use the local panel for reminders, the timer, custom artwork and lighting presets. Longer text scrolls when animation is enabled. The stock OLED font is best suited to ASCII.
