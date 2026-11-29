# Agility Trainer

Open-source speed and agility training pods for youth sports, soccer in particular. A coach would place a few wireless cones, start a drill from a phone, and keep the reaction times and sprint splits.

**Status: Early stage, not yet functional.**

This repository is an idea and an early design, started by Paul Thompson. There is no working prototype, no field trial, no users, and no measured results. No pod has been assembled, flashed, or timed. The firmware sketch does compile. The pages below are goals and plans.

## Vision

Club coaches often train reaction and first-step quickness with cones, a whistle, and a stopwatch. The goal of this project is a small set of pods a team could build for low cost:

- Each pod is a wireless cone with a light, a sound, and a way to notice a nearby hand or foot.
- The same hardware can act as a timing gate for sprint splits.
- A phone or web app starts the drill and saves the times as a CSV file.
- Enclosures are meant to be 3D-printed. Power is meant to be a rechargeable battery.
- Designs stay open so a coach, athlete, or club volunteer can change them.

The first sport in mind is youth soccer. The same patterns (a light that says "go there", a shuttle between two points, a timed sprint) fit other field and court sports. Accuracy, durability, and whether any of this helps training are all untested.

## How it works

The planned session looks like this. None of the objects exist yet.

1. The coach sets out several pods, or two gates on a sprint lane.
2. One ESP32 acts as the hub. The other pods talk to it with [ESP-NOW](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/network/esp_now.html) (Espressif's peer-to-peer radio). A phone does not speak ESP-NOW, so the hub is the bridge.
3. The phone talks to the hub over BLE. A plain web page is one option; a native app is another. That choice is open.
4. The app starts a drill. The hub tells a pod to light up, or arms a gate.
5. The pod reports a touch, a timeout, or a beam break. The app lists the times and can export CSV.

Each pod, as planned:

| Part | Role |
| --- | --- |
| ESP32 | MCU, ESP-NOW between pods, BLE on the hub |
| RGB LEDs | The "go" signal |
| Buzzer | A start or success cue |
| Touch or proximity sensor | Capacitive pad, time-of-flight, or IR. Not chosen |
| Optional gate sensor | IR break-beam or time-of-flight across a lane |
| Rechargeable battery | Later. First bench work should be a USB dev board |
| Printed enclosure | Later. No model yet |

A fuller picture, including the draft radio packet and the clock problem, is in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

```mermaid
flowchart LR
  app[Phone or web app]
  hub[Hub role on one ESP32]
  podA[Reaction pod]
  podB[Reaction pod]
  gate[Timing gate]
  csv[CSV on the phone]

  app -->|BLE plan| hub
  hub -->|ESP-NOW plan| podA
  hub -->|ESP-NOW plan| podB
  hub -->|ESP-NOW plan| gate
  app -->|export plan| csv
```

## Drill modes

Three drills are in scope for the first design. Rules are drafts in [docs/DRILLS.md](docs/DRILLS.md). No drill has been run.

| Drill | Plan |
| --- | --- |
| [Random light reaction](docs/DRILLS.md#random-light-reaction) | One pod lights at random. The athlete reaches it and triggers the sensor. The pod records the interval from light-on to hit. |
| [Shuttle](docs/DRILLS.md#shuttle) | Two pods take turns. Each leg gets a split, and the set gets a total. |
| [Sprint timing](docs/DRILLS.md#sprint-timing) | Two or more gates. A beam break records a split. The athlete does not have to touch the pod. |

## Where the project actually is

- Early stage, not yet functional.
- [firmware/](firmware/) is a PlatformIO sketch with a drill state machine, serial desk-check letters, and stubs for the LED, sensor, and ESP-NOW path. It has not been flashed or wired.
- [app/](app/) is a placeholder. There is no phone or web app.
- [hardware/BOM.md](hardware/BOM.md) is a draft parts list. Prices are estimates. No kit has been bought from this list.
- [hardware/enclosure/](hardware/enclosure/) has design goals and no CAD.
- There is no claim of training effect, timing accuracy, battery life, or safety on a field.

The ordered plan is in [docs/ROADMAP.md](docs/ROADMAP.md). First bench work, when someone does it, is one USB-powered dev board. A lithium cell in a cone that athletes might kick is a later problem, and this repo does not yet describe a safe pack.

## Repository layout

```text
.
├── app/                         Placeholder for the phone or web app
├── docs/
│   ├── ARCHITECTURE.md          Pods, hub, phone, and the draft protocol
│   ├── DRILLS.md                Planned drill rules
│   └── ROADMAP.md               What to do, in order
├── firmware/
│   ├── platformio.ini           PlatformIO env for a classic ESP32 dev board
│   ├── src/main.cpp             Pod sketch: state machine and stubs
│   └── README.md                What the sketch does and does not do
├── hardware/
│   ├── BOM.md                   Draft parts and estimate ranges
│   └── enclosure/README.md      Enclosure goals, no model yet
├── .github/ISSUE_TEMPLATE/      Bug, idea, and roadmap-task forms
├── CODE_OF_CONDUCT.md           Contributor Covenant 2.1
├── CONTRIBUTING.md
├── LICENSE                      MIT for software and docs
└── README.md
```

## Contributing

The useful work right now is writing things down: drill rules, a packet spec, a sensor comparison, a CSV schema, enclosure constraints. Read [CONTRIBUTING.md](CONTRIBUTING.md) and the [roadmap](docs/ROADMAP.md) before opening a pull request.

Please follow the [Code of Conduct](CODE_OF_CONDUCT.md). This project is aimed at youth sports. Do not add collection of athletes' names or other personal data, and do not publish anyone else's private information.

## License

Software and documentation are under the [MIT License](LICENSE), copyright 2026 Paul Thompson.

Hardware design files, when they exist, are planned to use the CERN Open Hardware Licence Version 2 - Permissive (CERN-OHL-P-2.0), not MIT. They are not in the repository yet. The plan is recorded in [hardware/enclosure/README.md](hardware/enclosure/README.md) and [CONTRIBUTING.md](CONTRIBUTING.md).
