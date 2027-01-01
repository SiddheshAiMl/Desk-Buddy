# Implementation plan

Each stage ships as small pull requests that work on their own. Progress is in [current status](current-status.md).

## Stage 0: baseline

[Audit](audit.md) of 0.7, baseline build and tests.

## Stage 1: modular hardware

Profiles, pin validation, optional parts, light channels, capability API, adaptive apps, profile matrix, CI and documentation.

Done when:

- `prototype` keeps the 0.7 pins, saved settings and client protocol
- every shipped profile compiles in CI
- a build without lights, touch or a display keeps its other features
- the prototype checks in [current status](current-status.md#physical-verification) have passed

## Stage 2: stability and security

1. Expire phone playback when its updates stop.
2. Version and migrate saved settings.
3. Validate a whole `/set` request before applying any of it.
4. Confirm a new image only after `setup()`, the display check and Wi-Fi have had a chance to run, and roll back otherwise. This needs a board and a tested USB recovery.
5. A separate key per client, with revocation and a factory reset.
6. Write a threat model, then choose a transport protection that browsers and the ESP32-C3 can support.
7. A configurable time zone.
8. Keep slow cloud and USB calls away from touch handling.

## Stage 3: personality and productivity

Selectable personalities, quiet and reduced-motion modes, configurable breaks, long breaks, and a PC preview that uses the real drawing code.

## Stage 4: applications and integrations

Named event and control endpoints with an OpenAPI description, a Windows tray app to replace the script, and a local gateway for build and coding-agent events. Credentials stay on the PC.

## Stage 5: community

Small client libraries, a documented expression pack format, and an editor built on the preview.

Nothing in stages 2 to 5 is implemented.
