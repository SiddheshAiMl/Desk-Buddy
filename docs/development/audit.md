# Audit of 0.7 (`b374c5e`)

A snapshot taken on 1 January 2027, before the modular hardware work. Line numbers refer to that commit. Open items continue in [technical debt](technical-debt.md), and progress in [current status](current-status.md).

Evidence labels:

- **Ran**: executed during this audit.
- **Read**: established from the source, not reproduced on a board.
- **Recorded**: claimed by the earlier [verification notes](../roadmap.md), not repeated.
- **Unverified**: nobody has confirmed it.

## Repository

Default branch `main`, no other branches, no open pull requests, issues or releases, no licence, no CI (ran). APKs 0.3 to 0.7 are committed under `downloads/`. Builds needed a signing key and `secrets.h` that exist only on the original PC.

## What works

| Area | Evidence |
|---|---|
| Five dashboard tests (`node --test tests/mirror.cjs`) | Ran, 5 passed |
| Personality transitions, checked by `static_assert` in `reaction_checks.h` | Read. They run on every firmware compile. |
| 24 faces, 12 reactions, touch picker, focus timer, reminders, clock | Recorded, with the physical gaps listed in the notes |
| Pairing, dashboard, signed OTA, Blynk, Windows media relay | Recorded |
| Android app and widgets | Recorded on an emulator |
| Blynk without a token: `cloud()` returns early when the token is empty (`buddy.h`) | Read |

## Partially implemented

- **Missing OLED.** Startup checks for an acknowledgement (`buddy.h:440`) and drawing is guarded (`display.h:131`). The panel is never looked for again, and the reaction name stops updating because it is computed after that guard.
- **Failed OLED transfers.** A failed refresh is retried on the next frame, about every 65 ms, with no back-off (`refresh.h`). The core's I²C timeout is 50 ms, so a stuck bus could take most of the loop. Read, not reproduced.
- **Battery gauge.** Optional and probed every 30 s. No gauge was ever attached. `/personality` carried the reading (`panel.h:90`), but the dashboard never showed it although `battery.md` said it did.
- **OTA rollback.** See [Security](#security).

## Missing

- Hardware profiles, pin validation and any way to leave out a part without editing code.
- A capability description for clients. The apps always show heart, colour and touch controls.
- Pairing without both a touch sensor and an OLED, apart from reading the USB recovery key.
- CI, contributor documentation, a licence and release assets.
- A versioned, named API. Clients exchange 40 numbered fields.

## Confirmed bugs

All were found by reading. None was reproduced on a board.

| # | Bug | Where |
|---|---|---|
| 1 | Without an OLED, connection banners never expire. They age only in `showingBanner()`, which `render()` calls after returning early. `updatePersonality()` stops while `bannerCount` is non-zero, so after the first connection the birthday and bedtime events never play. | `connections.h:31`, `display.h:131`, `buddy.h:110` |
| 2 | "Playing" never expires when the phone disappears. `phoneSeen` only arbitrates against Windows, so Buddy keeps dancing until another client changes the state. Windows sessions do expire after 15 s. | `panel.h:155`, `panel.h:185`, `buddy.h:462` |
| 3 | `/set` applies fields one at a time. A later invalid field returns 400 after earlier ones have taken effect. | `panel.h:175` onwards |
| 4 | Saved settings are ignored if the size of `v[]` changes, because there is no version or migration. | `buddy.h:428` |

## Technical debt

- Pins and the I²C address are literals: `buddy.h:379`, `406-410`, `439-442`, `display.h:125`, `129`, `refresh.h:15`, `20`.
- India time is fixed in the firmware (`buddy.h:452`) and in the page (`page.h:356`, `358`).
- Blocking calls share the loop with touch: `Blynk.connect(1500)` at most every 20 s while the cloud is unreachable (`buddy.h:282`), `Serial.readStringUntil` with Arduino's default one-second timeout (`buddy.h:535`), and a 24 ms media key press (`buddy.h:149`).
- The mDNS and Bluetooth names are fixed (`buddy.h:123`, `472`), so two Buddies on one network clash.
- The Android build expects Android Studio in one Windows path (`companion/build.ps1:2`).
- Android hides most failures behind empty `catch` blocks (`Bridge.java:90`, `136`, `Widgets.java:105`).

## Security

| Finding | Evidence |
|---|---|
| All traffic, including the device key, is plain HTTP. Anyone who can observe the Wi-Fi traffic can take the key. | Read, and already documented |
| There is one key for every client. The browser cookie contains that same key (`panel.h:11`, `54-56`). There is no per-client revocation, rotation or factory reset. | Read |
| Anyone on the LAN can end a pairing window by sending five wrong codes (`panel.h:46`). Guessing is otherwise limited to five tries in 60 s. | Read |
| Bluetooth bonding has no man-in-the-middle protection (`setSecurityAuth(true, false, true)`, `buddy.h:124`). The link only sends media keys. | Read |
| Android track title, artist, album and package are mirrored to Blynk when a token is set (`panel.h:283`, `buddy.h:268`). Windows metadata is not. | Read, and already documented |
| The USB port prints the device key on request (`buddy.h:537`). Physical access means full access. | Read, intended for recovery |
| OTA checks a P-256 signature before erasing the slot, then the SHA-256 of the image (`ota.h`). Any older signed image is accepted, so there is no downgrade protection. | Read. Acceptance of a signed image and rejection of an unsigned one are recorded. |
| The installed ESP32 core 3.3.12 enables bootloader rollback, but `initArduino()` marks a new image valid before `setup()` runs, unless the weak hooks `verifyOta()` or `verifyRollbackLater()` are overridden. Rollback therefore covers only very early crashes, not a bad `setup()` or lost Wi-Fi. | Read in the core, not tested |
| State-changing requests need an `X-Buddy` header and the cookie is `SameSite=Strict`, which blocks ordinary cross-site forms. | Read |

One suspicion was dismissed. The OTA parser needs 116 bytes in its first chunk. The core's web server buffers 1,436 bytes before each upload callback, so a real package always satisfies this.

## Hardware dependencies

ESP32-C3 SuperMini with 4 MB flash. SSD1306 on GPIO4 and 5, touch on GPIO7, heart on GPIO3, colour on GPIO6, and an optional MAX17048 on the shared bus. Nothing was connected during this audit.

## Resources

The 0.7 image was recorded as 1,560,013 bytes in a 1,966,080-byte slot, or 79%. Measured builds are in [current status](current-status.md#builds).

## Risks and order of work

| Risk | Mitigation |
|---|---|
| Refactoring breaks the only known working device | Keep `prototype` as the default with the same pins and saved fields, and test the pure logic on a PC |
| Installed apps stop working | Only add to the protocol ([ADR 0003](../adr/0003-capability-api-beside-legacy-protocol.md)) |
| Flash runs out | Measure every profile in CI |
| A signed update built for other wiring is installed | Record the profile in every build and see the warning in [profiles](../hardware/profiles.md#updates-over-wi-fi) |
| Untested wiring is mistaken for supported hardware | Label every profile with its level of evidence |

The order is set out in the [implementation plan](implementation-plan.md): modular hardware first, then the bugs and security findings above.
