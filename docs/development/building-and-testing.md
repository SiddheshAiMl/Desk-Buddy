# Building and testing

None of this needs a board, a Blynk account, `secrets.h` or a signing key.

## Tools

| For | Install |
|---|---|
| Firmware | `arduino-cli`, then the script below |
| Host tests | Node.js and a C++20 compiler |
| Android | PowerShell 7, a JDK, Android platform 35 and Build Tools 35.0.0 |

Run `bash scripts/install-deps.sh` to install the pinned core and libraries. It is the one place where versions are set. Set `ARDUINO_DIRECTORIES_USER` to an empty folder first to keep them apart from your other sketches.

## Run

Use Bash from the repository root. Git Bash works on Windows.

```bash
bash scripts/test.sh             # dashboard and host C++ tests
bash scripts/build-profiles.sh   # compile every hardware profile
node scripts/check-docs.mjs      # check links in the documentation
```

The comments at the top of each script list its options. Set `CXX` to choose a compiler, for example `CXX="zig c++"`. The Android app is built with `companion/build.ps1`, as described in the [README](../../README.md#android-build).

## What each check proves

| Check | Proves | Does not prove |
|---|---|---|
| `static_assert` in the firmware | Pin rules and state machines hold | Timing on a board |
| Host tests | Logic behaves with simulated pins and clocks | Electrical behaviour |
| Dashboard tests | The page handles given responses | Rendering on a real phone |
| Profile matrix | Each profile compiles and fits | That it runs |
| Bench checks | What was observed on that board | Other boards |

Never describe one level as another. Record bench results with the date, board and firmware version in the [verification notes](../roadmap.md).

## Bench tests

With the prototype on USB and idle, run `./DeskBuddy.ps1 -TestDashboard -TestTimer` in PowerShell 7. `tests/Test-Power.ps1` reads display counters over Wi-Fi. Installing firmware and OTA signing are covered in [signed updates](../ota.md).
