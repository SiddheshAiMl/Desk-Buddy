# 2. Small header-only modules without virtual dispatch

Accepted, January 2027.

**Context.** The firmware uses most of its update slot. `personality.h` already showed that plain `constexpr` state machines can be tested by the compiler.

**Decision.** Put new hardware logic in headers that do not include Arduino. Pass time in as an argument. Where code touches pins, take the pin writer as a template parameter so tests can record the writes. Do not add interfaces with virtual functions or allocate memory for them.

**Consequences.** The same code runs in the firmware, in `static_assert` and in host tests. Adding a second display driver will need a real display boundary, because drawing still uses the Adafruit object directly.

**Rejected.** Abstract classes for every part: only one implementation of each exists. A full rewrite: it would put the working device at risk.
