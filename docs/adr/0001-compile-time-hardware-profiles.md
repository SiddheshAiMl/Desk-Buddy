# 1. Choose hardware profiles at compile time

Accepted, January 2027.

**Context.** Builds differ in lights, touch and display. The ESP32-C3 remains the target because the existing device uses it and no new hardware is planned. Touch sensors and LEDs cannot be detected, and driving unknown pins to find them is unsafe.

**Decision.** Describe the parts in a `constexpr` profile. Select it with `BUDDY_PROFILE` in an ignored local header. Check pins with `static_assert`.

**Consequences.** A bad pin stops the build instead of reaching a board, and the default needs no configuration. Changing parts means recompiling, and each variant is a separate image. Updates are not yet checked against the profile on the device.

**Rejected.** Settings saved on the device: a wrong value could make the board unreachable and would need a recovery path first. Automatic GPIO discovery: unsafe and unreliable.
