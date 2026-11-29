# App

**Status: Early stage, not yet functional.**

There is no phone app and no web app in this folder. No framework has been chosen. No screen has been designed beyond the list below.

The planned job is small. A coach starts a drill, watches times arrive, and saves a CSV on the phone. The drills are specified as drafts in [docs/DRILLS.md](../docs/DRILLS.md). The radio path that would feed the app is a draft in [docs/ARCHITECTURE.md](../docs/ARCHITECTURE.md).

## Planned screens

1. **Session.** Pick `random_light`, `shuttle`, or `sprint`. Set rep count and a timeout. No athlete profile.
2. **Live.** Show the current rep and the last result in milliseconds. Provide a stop control.
3. **Export.** Write the CSV locally and hand it to the phone's share sheet or a file download. Use the shared [draft CSV schema](../docs/DRILLS.md#draft-csv-schema) for columns, units, session ids, timezone offsets, and example rows. The schema is not frozen or implemented.

## Data plan

- Times and pod ids stay on the device.
- No account, no server, no analytics in the first version.
- Do not add fields for a child's name, photo, or birth date. The project is aimed at youth sports, and a roster is out of scope.

## Approach, not chosen

The phone has to speak to the hub over BLE. Two ways to try:

| Approach | Why it might fit | Why it might not |
| --- | --- | --- |
| Web page with Web Bluetooth | Nothing to install, easy to share with coaches | Browser support is uneven, and background behavior on phones is awkward |
| Small native app | BLE libraries are more predictable | More to build, and stores are irrelevant for a project at this stage |

The [roadmap](../docs/ROADMAP.md) asks for a short memo before any code. Until that memo lands, please do not scaffold a framework here "just to get started." An empty app tree would look like progress this project has not made.

## What the first experiment needs from firmware

A hub that can forward one 16-byte result (the draft packet) over BLE after a bench hit. The app can be a script that prints that packet before it is a user interface. That experiment is Phase 4. It has not been started.
