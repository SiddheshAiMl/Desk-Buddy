# Security

## Report a problem

Do not put keys, tokens, network details or exploit steps in a public issue. Use **Security → Report a vulnerability** on GitHub if it is available. The repository owner has to enable private vulnerability reporting first. If the button is missing, open an issue that only asks for a private contact.

Fixes go into the latest version only.

## What to expect

- Local traffic is unencrypted HTTP. Use a private, trusted network and never expose the device to the internet.
- All paired clients share one key. A client cannot be removed on its own.
- Anyone with USB access can read the key.
- Updates must be signed with the owner's key, but older signed versions are accepted.
- Notification titles are not sent unless you select an app. With Blynk configured, Android track details go to your Blynk account.

The [audit](docs/development/audit.md#security) has the details, and the [plan](docs/development/implementation-plan.md) lists the intended fixes.
