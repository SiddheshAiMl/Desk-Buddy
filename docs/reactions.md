# How Desk Buddy reacts · 0.7

Leave Buddy on **Face** for daily use. Open the dashboard's Home tab to see the OLED mirrored in the visor. Temporary animations leave the selected screen and timer intact. Sleep and OLED off stay under your control. Tap to wake them first.

## Try it now

On Face, tap once per second three times. Buddy gets grumpy. Next, tap six times quickly for spiral eyes. Start a song on a connected player and watch Buddy dance. Open Music for track details and controls.

| When | What happens | How Buddy knows |
|---|---|---|
| You come back | Eyes wake up, glance around and sparkle for three seconds | The Windows helper reports activity again after a nap, or you touch Buddy. |
| You step away | Eyes look both ways for four seconds and close | Five minutes without Windows input or five minutes without reports after seeing the laptop. Requires Face, no music or timer, and five minutes without touch. |
| You keep poking | An irritated face says “Hey!” | Three separate single taps within six seconds. Leave more than 330 ms between taps so they stay separate. |
| You return after a long break | Buddy bounces with heart eyes and says “Missed you” | Two hours since the start of the automatic nap sequence. |
| You finish a Pomodoro | A trophy and confetti pop up for five seconds | Completing the work interval starts the usual five-minute break. |
| Laptop battery runs low | Worried eyes and “Laptop low” | Windows reports 20% or less while unplugged. Plugging in or charging above the threshold resets the warning. |
| It's late | Sleepy eyes suggest bed | Once between midnight and 04:00 India time when awake and available. |
| Music plays | Bobbing face and floating notes | Android or Windows reports playback. Motion follows play and pause, with no microphone or beat analysis. The Music screen keeps the controls and moving bars. |
| You leave Buddy untouched | A solo paddle game lasts about eight seconds | After one hour without interaction, then at most once every ten minutes on Face, including automatic naps. Music and focus take priority. |
| A notification arrives | Messages get curious eyes, email gets glasses, social gets hearts, calendar gets a serious look, games get robot eyes and other alerts get a surprised face | Android classifies the app and notification locally. |
| It's your birthday | A smiling cake with flickering candles and confetti appears for twelve seconds | Set the month and day in **Style → Daily rituals**. Pick **Disabled** and save to clear it. |
| You shake your phone | Dizzy spiral eyes | Shake a phone with an accelerometer while the Android dashboard is on screen, or tap the awake Buddy six times rapidly. |

## What works with the existing hardware

The touch pad senses contact. It cannot tell which way you're approaching or whether the case moved. The welcome is an animated glance. Reading quietly without using the laptop can trigger a nap. A Wi-Fi interruption can do the same. The phone's motion sensor works only with the dashboard open. Keep both devices on the same trusted Wi-Fi.

The [Windows helper](windows.md) supplies laptop activity and battery signals even between tracks. The [touch gestures](touch.md), timer and solo game run on Buddy. The clock needs a time sync for daily events. A birthday takes priority over the bedtime prompt. Each daily event can play once per date per boot, so a restart can repeat it. Buddy stores the birthday locally and shows the month and day to paired dashboards.

## Android notifications

Install the [0.7 APK](../downloads/DeskBuddy-0.7.apk) over the previous build. In **More → Phone & pairing settings**, allow notification access and leave **Send reaction categories to Buddy** enabled. This permission gives the app access to notification contents and media sessions. Disable the category switch to keep media access without the reactions.

For reactions the app sends just a category over the local network. Leave **Optional notification titles** blank to keep titles on the phone. Selecting one package also forwards that app's titles. Reactions have an eight-second cooldown and skip ongoing alerts, group summaries, transport, progress and service notifications.
