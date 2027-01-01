# Technical debt

Open items only. Remove an entry when its fix is merged and add it to the [changelog](../../CHANGELOG.md). Evidence is in the [audit](audit.md).

| Priority | Item | Effect |
|---|---|---|
| High | One shared key over plain HTTP, no revocation | A captured key gives full control until the flash is erased |
| High | New firmware is confirmed before `setup()` runs | A bad update can need USB recovery |
| High | Phone playback never expires | Buddy dances after the phone has left |
| Medium | Saved settings have no version | Changing `v[]` resets every setting |
| Medium | No OTA downgrade protection | An old signed image can be reinstalled |
| Medium | `/set` can partly apply a rejected request | Client and device can disagree |
| Medium | `Blynk.connect`, USB line reading and media keys block the loop | Touch can be missed for up to about a second or more |
| Medium | India time is fixed in firmware and page | Wrong clock and daily events elsewhere |
| Medium | No check that an update matches the board's profile | Wrong wiring after an update |
| Low | Fixed mDNS and Bluetooth names | Two devices clash |
| Low | Android media errors are discarded | Failures are hard to diagnose |
| Low | APKs are stored in Git | The repository grows with each release. Use release assets for new versions and keep the old files. |

## Licence

The repository has no licence, so others have no clear permission to reuse or redistribute it. Only the owner can choose one. Licences found in the pinned dependencies:

| Dependency | Licence file or metadata |
|---|---|
| ESP32 Arduino core 3.3.12 | LGPL 2.1 (`package.json` says "or later") |
| NimBLE-Arduino 2.6.1 | Apache 2.0 |
| Blynk 1.4.0 | MIT |
| Adafruit BusIO 1.17.4 | MIT |
| Adafruit GFX 2.0.1, SSD1306 2.5.18 | BSD |

Firmware binaries combine all of these. Check the notice and relinking obligations before distributing them. This is a list of what the packages declare, not legal advice.
