# Architecture

```mermaid
flowchart LR
  subgraph Clients
    A[Android app]
    B[Browser dashboard]
    W[Windows media helper]
    K[Blynk, optional]
  end
  subgraph Board
    API[HTTP API]
    S[State and timer]
    P[Personality]
    T[Touch gestures]
    PR[Hardware profile]
    D[OLED]
    L[Lights]
    G[Battery gauge]
  end
  A & B & W -->|paired LAN| API
  K <--> S
  API <--> S
  T --> S
  S --> P
  P --> D & L
  PR -.->|what is fitted| T & D & L & G
  G --> API
  S -->|Bluetooth media keys| H[Phone or PC]
```

Everything runs in one Arduino loop. Each pass reads touch, updates timers and personality, draws at most every 65 ms, and serves the network.

| Part | Files in `firmware/DeskBuddy` |
|---|---|
| Startup, state, timer, gestures, cloud | `buddy.h` |
| Profiles and your overrides | `profiles.h`, `hardware_example.h`, `hardware_local.h` (ignored) |
| Reactions and their compile-time checks | `personality.h`, `reaction_checks.h` |
| Drawing and changed-pixel transfers | `display.h`, `scenes.h`, `emoji.h`, `refresh.h` |
| HTTP API and pairing | `panel.h` |
| Dashboard, shared with Android | `page.h` |
| Connection notices | `connections.h` |
| Signed updates | `ota.h` |

`companion/` is the Android app. Its build copies the dashboard out of `page.h`, so both clients share one page.

## Rules

- Application code asks the profile what exists. It does not name pins.
- A missing part fails on its own and never stops the loop.
- Logic that can run without a board lives in headers with no Arduino dependency and is tested on a PC.
- State set by a person takes priority over reactions. Reactions are not saved.

Reasons are recorded as decisions: [profiles](../adr/0001-compile-time-hardware-profiles.md), [modules](../adr/0002-header-only-modules.md), [protocol](../adr/0003-capability-api-beside-legacy-protocol.md), [Blynk](../adr/0004-blynk-optional.md).
