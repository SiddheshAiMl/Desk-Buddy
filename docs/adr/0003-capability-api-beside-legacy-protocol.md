# 3. Add a capability API beside the numbered protocol

Accepted, January 2027.

**Context.** Android, Blynk, the dashboard and saved settings all use 40 numbered fields. They have no way to describe a varying number of lights. Installed apps cannot all be updated together.

**Decision.** Keep the numbers and their meaning. Describe hardware at `/api/v1/capabilities`. Give extra lights named fields in `/set`. Extend existing replies only by adding fields at the end.

**Consequences.** Older apps keep working with the heart and colour lights. Two ways to switch those lights exist for now, and the named one translates to the old fields so that saved settings and Blynk stay in step. Named state and events are left for a later stage.

**Rejected.** Replacing the protocol in one step: it would break installed apps and Blynk templates. More numbered fields: the meaning would depend on the build.
