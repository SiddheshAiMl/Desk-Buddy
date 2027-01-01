# Hardware profiles

A profile tells the firmware which parts are fitted and where. It is chosen when you compile. The firmware never probes GPIO pins to guess.

The minimum is an ESP32-C3 board with 4 MB flash and USB. Everything else is optional. An OLED and a touch sensor give the full standalone experience.

| Profile | Display | Touch | Lights | Tested |
|---|---|---|---|---|
| `prototype` (default) | Yes | GPIO7 | Heart GPIO3, colour GPIO6 | 0.7 on a board, 0.8 by compiling only |
| `minimal` | Yes | GPIO7 | None | Compiling only |
| `oled_only` | Yes | No | None | Compiling only |
| `one_light` | Yes | GPIO7 | Heart GPIO3 | Compiling only |
| `multi_light` | Yes | GPIO7 | Heart GPIO3, colour GPIO6, focus GPIO10, alert GPIO1 | Compiling only |
| `headless` | No | No | None | Compiling only |

The shared logic is also tested on a PC with simulated pins. Only `prototype` looks for the optional [battery gauge](../battery.md). `headless` is meant for development.

## Choose a profile

Create `firmware/DeskBuddy/hardware_local.h`. Git ignores it.

```cpp
#define BUDDY_PROFILE minimal
```

Compile as usual. Without this file you get `prototype`. To leave Blynk out, add `#define BUDDY_BLYNK 0`.

## Make your own

1. Copy `firmware/DeskBuddy/hardware_example.h` to `hardware_local.h`. Keep only its second option, a commented custom profile.
2. Edit the pins using the [wiring table](wiring.md#which-gpio-can-i-use) and the [light options](lighting.md).
3. Compile. A reserved, duplicate or unusable pin stops the build with a message naming the rule.
4. Before connecting parts, check their voltage and current against the [limits](wiring.md#current-limits).

Parts you leave out are disabled. Touch can also be active low and use the internal pull-up or pull-down.

The display driver is SSD1306 at 128×64, address `0x3C` or `0x3D`. Rotation in the profile is only the starting value. A rotation already saved on the device wins. Other displays, PWM dimming and addressable LEDs are not supported.

## Updates over Wi-Fi

`Build-Firmware.ps1` uses your `hardware_local.h` for signed updates too. The board **does not check** that an update matches its wiring. Before installing, make sure the package was built with the right profile. Afterwards, check `hardware_profile` in the [capabilities](../api/capabilities.md).
