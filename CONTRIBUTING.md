# Contributing

1. Read the [architecture](docs/architecture/overview.md) and the [current status](docs/development/current-status.md).
2. Set up the [build and tests](docs/development/building-and-testing.md). You do not need a board.
3. Work on a short-lived branch and keep each pull request to one topic.

Before opening a pull request:

- Run `scripts/test.sh` and `scripts/check-docs.mjs`. For firmware changes, also run `scripts/build-profiles.sh`.
- Add a test for each bug fix or behaviour change.
- Update the documentation and the [changelog](CHANGELOG.md).
- State what was tested on a PC, what was tested on a board, and what was not tested.

Design rules:

- Every optional part may be absent. Ask the profile; do not add pin numbers to application code.
- Do not change the meaning of numbered fields or saved settings without a migration.
- Do not add required hardware, accounts or paid services.
- Use your own artwork or work with a compatible licence. Do not copy characters or animations from commercial robots.
- Record lasting design choices in `docs/adr/`.

Never commit `secrets.h`, `ota_key.h`, `hardware_local.h`, keys, pairing records or compiled private builds.

The project has [no licence yet](docs/development/technical-debt.md#licence). Until the owner chooses one, ask about terms before making a large contribution.
