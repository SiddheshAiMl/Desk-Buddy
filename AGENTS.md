# Instructions for coding agents

Start with [current status](docs/development/current-status.md), then [CONTRIBUTING.md](CONTRIBUTING.md). Both apply to you.

- Firmware is one Arduino sketch in `firmware/DeskBuddy`. `page.h` is also the Android dashboard.
- Run `bash scripts/test.sh` after each change, and `bash scripts/build-profiles.sh` after firmware changes.
- The `prototype` profile must keep its pins, saved settings and client protocol.
- Report compiled, simulated and physically tested results separately.
- Ask the owner before flashing a board, erasing flash, writing eFuses, touching signing keys, choosing a licence or publishing a release.
- Never print or commit keys, tokens, `secrets.h` or pairing records.
- Update current status and technical debt before you stop.
