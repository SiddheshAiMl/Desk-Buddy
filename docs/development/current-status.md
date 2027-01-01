# Current status

Update this file with every merged change. A new contributor or agent should be able to resume from here.

- **Milestone:** Stage 1, modular hardware (version 0.8)
- **Branch:** `feat/modular-hardware`, based on `b374c5e`
- **Verified commit:** `97795ad` (code, built and tested)
- **Open pull requests:** none. The account used for this work has read access only, so the owner has to grant access or accept a pull request from a fork.

## Done in this milestone

- Compile-time [hardware profiles](../hardware/profiles.md) with pin validation
- Optional display, touch, lights and battery gauge, with zero to eight light channels
- [Capability API](../api/capabilities.md) and a dashboard that follows it
- USB pairing for builds without touch or an OLED
- Blynk can be [compiled out](../adr/0004-blynk-optional.md)
- Host tests, a profile build matrix and CI
- This documentation

## Builds

ESP32 core 3.3.12, `min_spiffs`, 1,966,080-byte application slot.

| Build | App bytes | Slot | Static RAM |
|---|---:|---:|---:|
| 0.7 baseline (`b374c5e`) | 1,560,432 | 79.3% | 52,632 |
| `prototype` | 1,569,792 | 79.8% | 52,664 |
| `minimal` | 1,569,200 | 79.8% | 52,648 |
| `oled_only` | 1,567,840 | 79.7% | 52,632 |
| `one_light` | 1,569,248 | 79.8% | 52,648 |
| `multi_light` | 1,569,296 | 79.8% | 52,648 |
| `headless` | 1,567,824 | 79.7% | 52,632 |
| `hardware_example.h` | 1,569,200 | 79.8% | 52,648 |
| `prototype` without Blynk | 1,446,672 | 73.5% | 51,744 |
| `headless` without Blynk | 1,444,736 | 73.4% | 51,704 |

All built locally on 2 January 2027. `scripts/build-profiles.sh` fails above 1,671,168 app bytes or 57,344 bytes of static RAM.

## Tests

| Check | Result on 2 January 2027 |
|---|---|
| Host C++ (zig 0.17.1) | 6 of 6 files pass |
| Invalid configurations | 6 of 6 rejected for the expected reason |
| Dashboard (`node --test`) | 20 of 20 pass |
| Documentation links | 0 broken |
| Android | APK builds and its signature verifies. Not run on a phone or emulator. |
| GitHub workflow | Never run. It needs a push. |

Host tests cover the hardware modules. The code that joins them to the display, web server and loop (`buddy.h`, `display.h`, `panel.h`) is compiled and reviewed but has no automated behaviour tests.

## Physical verification

**None for 0.8.** No board, signing key or `secrets.h` was available on the PC used. Results in the [verification notes](../roadmap.md) belong to 0.7 and earlier.

Still to check on the prototype:

1. Saved page, lights, rotation, pairing and Wi-Fi survive the update from 0.7.
2. Heart and colour lights behave as before from touch, app and Blynk.
3. Every gesture, including the 3-second picker and five-tap pairing.
4. Unplugging and reconnecting the OLED **with power off**, then starting without it.
5. A complete focus and break cycle.
6. Signed OTA from 0.7 to 0.8.

Every profile other than `prototype` needs its own hardware.

## Blockers

- Write access to the repository, or approval to use a fork
- The original PC for a signed update, since it holds the signing key
- A [licence decision](technical-debt.md#licence) by the owner

## Next

Stage 2 in the [implementation plan](implementation-plan.md), starting with the stuck playback state and settings migration.
