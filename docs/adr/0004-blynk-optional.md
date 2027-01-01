# 4. Keep Blynk optional

Accepted, January 2027.

**Context.** Faces, focus, pairing and the dashboard already work without Blynk when the token is empty. The library was still part of every build.

**Decision.** Keep Blynk compiled by default so existing devices do not change. `#define BUDDY_BLYNK 0` in `hardware_local.h` removes it. No core feature may depend on it.

**Consequences.** Nobody needs an account or paid service. Builds without it are smaller. CI has to compile both variants. With Blynk and a token, Android track details are still sent to the linked account.

**Rejected.** Removing it: that would break the owner's working setup. Turning it off by default: an update would silently disconnect existing devices.
