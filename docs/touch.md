# Desk Buddy touch guide · 0.8

Use the single touch pad. Leave less than 330 ms between taps. Release after a hold to perform the action. If the display is asleep or off, tap once to wake it first.

## Choose a screen without your phone

1. **Hold for 3 seconds and release.** The picker opens at the current screen, including when music gestures are active.
2. **Tap once** to move forward. **Triple-tap** to move backward. Both directions wrap around.
3. **Double-tap** to select. To cancel, hold for at least one second and release, or leave the picker alone for 15 seconds. Four taps in the picker have no action.

| # | Option | What opens |
|---|---|---|
| 1 | Face | Animated expressions with automatic idle changes |
| 2 | Clock | Local time and date |
| 3 | Music | Track screen with music gestures enabled |
| 4 | Note | Last saved note or pixel emoji |
| 5 | Status | IP, Blynk and battery or phone status |
| 6 | Weather | Most recent conditions sent by the phone or browser |
| 7 | Focus | Focus or break countdown |
| 8 | Alerts | Most recent reminder or forwarded alert |
| 9 | Sleep | Sleepy face with lights off |
| 10 | OLED off | Display powered down |
| 11 | Lights on | Both lights on |
| 12 | Lights off | Both lights off |
| 13 | Heart LED | Toggle just the heart |
| 14 | Colour LED | Toggle just the colour light |

Rows 11 to 14 are for the prototype. The picker lists the lights in your [profile](hardware/profiles.md) by name, and shows Lights on and Lights off only when there are two or more.

Opening a different page through the picker exits music gestures. Sleep and OLED off preserve the page. Leaving Focus keeps the timer running.

## Regular controls

| Gesture | Normal | Music gestures enabled |
|---|---|---|
| Tap | Face and smile | Play or pause |
| Double tap | Face and heart eyes | Next track |
| Triple tap | Cycle through the eight screens in the order above | Previous track |
| Four taps | Enable music gestures and open Music | Exit music gestures and show Face |
| Five taps | Show pairing code | Show pairing code |
| Six rapid taps | Dizzy eyes | Dizzy eyes |
| Hold 1 to under 2 seconds | Sleep | Volume up one step |
| Hold 2 to under 3 seconds | Return to Face | Volume down one step |
| Hold 3 seconds or more | Open picker | Open picker |

**Try three separate single taps** on Face within six seconds, about one second apart, for an irritated reaction. A rapid triple tap still changes screens. A single tap during an automatic nap welcomes you back. See [all 12 reactions](reactions.md).

**Focus and break override the first two rows.** On that screen, a single tap starts an idle session, pauses a running session or resumes a paused one. A double tap resets the session and returns to the prior screen if a session was active. The five-minute break starts automatically when work ends. A reboot clears the timer.

**Pairing** works with five rapid taps, even from sleep or the picker. Enter the six digits in the app or browser within 60 seconds. A tap dismisses the code. Five more taps replace it. Six rapid taps trigger dizzy eyes while awake outside the picker and pairing screen. Seven or more taps in one burst have no assigned action.

**Music** · All routes to the Music page enable gestures, including the app's Music tab. Use four taps to return to Face or hold for three seconds to select another page. Triple tap on Music sends Previous instead of cycling pages. Connect the phone or laptop over Bluetooth for media keys. See [Windows track display](windows.md) for laptop metadata.

**Emoji** · In Home → OLED notes, clear the text, choose an icon and press Show on OLED. One emoji fills the note area. Mix them with ASCII text for smaller inline icons. The same glyphs work in reminders and alerts. Supported icons are 😎 😄 🤖 🔥 ⚡ 🎯 ❤️ ⭐ 🎵 ☕ 🌙 🚀. Other non-ASCII characters show as a question mark. Notes and reminders have a 96-byte limit.

The picker also works without Wi-Fi. Weather, alerts and song details use the last information received from the companion. Pairing the dashboard and fetching new data require a network.
