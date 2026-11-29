# Roadmap

**Status: Early stage, not yet functional.**

This is the planned order of work for Agility Trainer. It is a design sequence, not a schedule. Nothing past the documents in this repository has been started. There is no prototype, no user, and no result to report.

The person who started the project is Paul Thompson. The aim is a low-cost, buildable training aid for youth sports, soccer especially: wireless reaction pods, an optional sprint-gate mode, and a phone or web app that saves CSV times.

## How to read the phases

A phase is done only when the check is true in the world, not when a document hopes it is. Checking a box in a pull request means the author did that thing and wrote down the evidence (a log, a photo, a file). Until then the box stays empty.

The first hardware, when it happens, should be a stock ESP32 dev board on USB. No battery, no custom PCB, no athlete.

## Phase 0. Say what the project is

In progress. This repository is the start.

- [x] Publish a README that says the project is early stage and not yet functional.
- [x] Write the architecture, drill, and roadmap notes, clearly marked as plans.
- [x] Add a draft bill of materials with prices marked as estimates.
- [x] Add a PlatformIO pod skeleton with LED, sensor, and ESP-NOW stubs.
- [ ] File the starter issues listed at the bottom of this page, if they are not already open.
- [ ] Agree the open questions in [ARCHITECTURE.md](ARCHITECTURE.md) and [DRILLS.md](DRILLS.md) far enough that someone could buy one dev board and one sensor without guessing the whole product.

## Phase 1. One board on the bench

Not started. One person, one USB dev board, serial monitor.

- [ ] Flash the sketch, or a smaller blink first, and record the board and the toolchain version.
- [ ] Light an LED from the state machine.
- [ ] Sound the buzzer with a known module (active or passive, stated).
- [ ] Read one sensor (the chosen candidate) and print a hit or a clear.
- [ ] Leave radios off. Leave batteries off.

## Phase 2. Two boards, one message

Not started.

- [ ] Send a hello over ESP-NOW from one ESP32 to another.
- [ ] Send a hit message that matches the written packet spec.
- [ ] Write down range only if it was actually tried, and under what conditions.

## Phase 3. Random-light, still on serial

Not started. This is the first drill that could time something, and only on the bench.

- [ ] Pod A lights, a person triggers the sensor, the same pod computes the delta.
- [ ] Log that delta on serial, labeled as a bench check.
- [ ] Define timeout behavior and try it.
- [ ] Do not quote the number as an athlete result or as accuracy.

## Phase 4. Phone bridge and CSV

Not started.

- [ ] Choose BLE-to-browser or BLE-to-native, and write why.
- [ ] Hub forwards one bench hit to the phone.
- [ ] Export one CSV whose columns match the spec.
- [ ] Keep data on the phone. No account and no server in this phase.

## Phase 5. A shell, still careful about power

Not started.

- [ ] Print a first enclosure from files that are in the repo and licensed CERN-OHL-P.
- [ ] It holds a dev board or a later module, shows the LED, and leaves an opening for the sensor.
- [ ] Power remains USB unless a separate, reviewed battery note exists. Kicking a cell around a soccer field is out of scope until that note exists.

## Phase 6. Gates and the shuttle

Not started. Depends on a real story for timestamps, because two places on the field do not share a clock today.

- [ ] One break-beam or time-of-flight gate reports a crossing.
- [ ] Two gates produce a split, with the error sources written down.
- [ ] Shuttle rules from [DRILLS.md](DRILLS.md) run on two pods.

## Explicitly out of scope until the phases above exist

- A product, a kit for sale, or a guarantee of cost.
- Medical or injury claims. This is not a medical device.
- Certified timing, or a claim that times match a photocell system.
- Anti-cheat, leaderboards, or accounts for minors.
- Waterproofing, impact ratings, or "safe to kick" as a slogan. Those need tests this project has not defined yet.

## Suggested starter issues

These are good tasks to open on GitHub. They were written with the repo. Labels below match the ones this repository already has (`good first issue`, `help wanted`). Bodies are ready to paste. If an issue is already open with the same title, do not open a second one.

### 1. Write the v0 packet as a C header

**Labels:** `good first issue`, `documentation`

Turn the draft packet in [ARCHITECTURE.md](ARCHITECTURE.md) into `firmware` comments or a header that a later sender and receiver can share. Keep version 0. List fields, sizes, and endianness. Do not turn the radio on. Done when the header and the doc describe the same bytes, and both say the format is untested.

### 2. Freeze random-light rules

**Labels:** `good first issue`, `documentation`

Fill the open questions under Random light reaction in [DRILLS.md](DRILLS.md): what a hit is, the timeout, whether a double tap counts, and what the coach sees. Done when another person could run the drill on paper without asking new questions.

### 3. Draft the CSV schema

**Labels:** `good first issue`, `documentation`

Propose columns, units, and a one-line example for a reaction, a shuttle leg, and a sprint split. Note timezone and session id. Done when [DRILLS.md](DRILLS.md) and [app/README.md](../app/README.md) point at the same table.

### 4. Desk-check the state machine against the docs

**Labels:** `good first issue`

Read `firmware/src/main.cpp` and the state list in [ARCHITECTURE.md](ARCHITECTURE.md). File or fix any state the code can reach that the doc omits, and the reverse. Done when the two lists match. Flashing hardware is optional and not required.

### 5. Sensor choice memo

**Labels:** `help wanted`

Compare a capacitive pad, a low-cost time-of-flight module, and a simple IR sensor for detecting a hand or foot on a pod that may sit on grass. Recommend one to buy for Phase 1, with a budget guess marked as an estimate, and say how you would reject it after a bench test. Done when the memo is in `docs/` or an issue and the bill of materials links to it. No purchase is required to write the memo.

### 6. Battery safety requirements, not a pack design

**Labels:** `help wanted`

List requirements for a later 1S rechargeable supply: protection, charging, what must stay true if the enclosure is crushed or rained on, and what Phase 1 must not do. Do not publish a cell-and-wire recipe. Done when [hardware/BOM.md](../hardware/BOM.md) links to the note and still tells people to use USB for now.

### 7. App approach memo

**Labels:** `help wanted`

Compare a phone web page (Web Bluetooth) with a small native app for "start drill, show one time, save CSV." Note what the hub must expose over BLE. Recommend a first experiment. Done when [app/README.md](../app/README.md) records the choice as a plan, still unimplemented.

### 8. Enclosure constraints before CAD

**Labels:** `good first issue`

Extend [hardware/enclosure/README.md](../hardware/enclosure/README.md) with numbers a designer can use: target footprint, LED window, sensor opening, how it sits on grass, and what "a player might kick it" implies for a later version. No STL required. Done when a CAD contributor could start without inventing the requirements.
