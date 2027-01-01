# Optional and missing parts

To remove a part, choose or write a [profile](profiles.md) without it. Do this even if the firmware seems to cope: an unconnected touch input can float and report false taps.

## What the firmware can detect

| Part | Detection |
|---|---|
| OLED | Yes, it acknowledges its I²C address |
| MAX17048 battery gauge | Yes, by address, version and plausible readings |
| Touch sensor | No |
| Lights | No. `configured` means the pin is set up, not that a light is connected. |

## States

| State | Meaning |
|---|---|
| `disabled` | Not in this profile. Its pins are left alone. |
| `configured` | In the profile, but cannot be detected |
| `detected` | Answered, but has not given a usable reading |
| `available` | Working |
| `unavailable` | In the profile, but did not answer |
| `faulted` | Worked, then failed repeatedly |
| `unsupported` | Something answered, but it is not a supported part |

Clients read these from the [capability API](../api/capabilities.md).

## What happens without each part

| Part | Effect |
|---|---|
| OLED | Personality, timer, lights, touch and network continue. The dashboard shows the current mood without a picture. |
| Touch | Use the dashboard, app or Blynk. Pair over USB. |
| Lights | Light controls disappear |
| Battery gauge | Battery level is unknown. It is never estimated. |
| Wi-Fi | Faces, timer, touch and reminders continue. The clock needs one time sync after each start. |
| Blynk | Local features continue |

If the OLED does not answer, or three transfers in a row fail, the firmware looks for it again after 5 seconds, then at doubling intervals up to 60 seconds. This protects against loose connections. It is not hot-plug support, and it has not been tested on a board. Turn the power off before reconnecting anything.

## Pair without touch or an OLED

Connect USB, open a serial monitor at 115200 baud with newline endings, and send `pair`. The six-digit code is valid for 60 seconds. Enter it in the app or browser on the same Wi-Fi.
