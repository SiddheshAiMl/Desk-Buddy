# Changelog

## 0.8 (unreleased)

Not yet tested on a board.

### Added

- Hardware profiles for builds with or without an OLED, touch sensor, lights and battery gauge
- Zero to eight on/off lights with roles
- Compile-time checks for unusable and duplicate pins
- `GET /api/v1/capabilities`, and named light controls in `/set`
- Dashboard controls that follow the fitted hardware
- `pair` command over USB
- Option to build without Blynk
- Host tests, profile build matrix, CI and contributor documentation

### Changed

- A missing or failed OLED is looked for again with increasing delays instead of being retried every frame

### Fixed

- Connection notices expire without an OLED, so birthday and bedtime events are no longer blocked

## 0.7 and earlier

See the [verification notes](docs/roadmap.md).
