# Contributing

**Status: Early stage, not yet functional.**

Thanks for looking. Agility Trainer is an early design for open-source reaction pods, started by Paul Thompson. There is no prototype. Contributions should move the plan forward or correct it, and should stay honest about what has not been built.

By participating you agree to the [Code of Conduct](CODE_OF_CONDUCT.md).

## Good work right now

- Tighten a drill rule in [docs/DRILLS.md](docs/DRILLS.md): timeouts, what counts as a hit, what the coach records.
- Turn the draft packet in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) into a versioned spec, still marked as untested.
- Write a short comparison of capacitive touch, time-of-flight, and IR for a hand or a foot. Recommend one part to try first, and say what would falsify the recommendation.
- Draft the CSV columns and units.
- List enclosure constraints (openings, stability, printability) before any CAD.
- Improve the firmware skeleton's comments or state machine where the code and the docs disagree.
- Fix broken links, unclear sentences, and license mistakes.

## Too early

- Treating the sketch as shippable firmware, or advertising flash instructions as a finished bring-up guide.
- Ordering a custom PCB, a battery pack, or a production enclosure from these notes. The bill of materials is a guess, and there is no reviewed power design.
- Claiming reaction-time accuracy, training results, or "tested with athletes."
- Adding accounts, cloud storage, or analytics. The plan is a local CSV on the coach's phone.
- Collecting names or other personal data about youth athletes.

## How to propose a change

1. Open an issue for anything that changes the protocol, the drill rules, or the hardware direction. Small doc fixes can go straight to a pull request.
2. Keep the pull request focused. A doc change and a firmware experiment can be two pull requests.
3. Match the tone of the docs: goals and plans, with a status line when a page could be quoted out of context.
4. If you tried something on real hardware, say exactly what you flashed, what you saw, and what you did not measure. A serial log from one dev board is welcome. Please label it as your bench note, not as a project result.

Suggested starter tasks are listed in [docs/ROADMAP.md](docs/ROADMAP.md). Issue forms live in `.github/ISSUE_TEMPLATE/`.

## Firmware

The pod sketch is [firmware/](firmware/). It is a stub. PlatformIO is the intended tool when someone builds it. This repository's initial publish did not compile or flash it.

Style for new C++ in that sketch:

- C++17, Arduino-ESP32, one pod image.
- Keep hardware calls behind the existing stubs until a board is on the bench.
- Prefer `millis()` intervals over blocking delays when you replace the desk-check loop.
- Do not hard-code a fleet of MAC addresses. Peers should be configured later.
- Leave a `TODO` that points at the doc section the code is waiting on.

## Hardware license

Contributions to code and documentation in this repository are licensed under the MIT License.

Schematics, PCB files, and enclosure source should be under CERN-OHL-P-2.0, with a notice in the file. Ask in an issue before adding binary CAD if the editable source is missing. Do not add a lithium-battery design without a written safety note.

## Conduct and youth sports

Be kind in reviews. Many useful contributors will be coaches and students, not firmware engineers.

Do not request or post private information about minors. Session files in the app plan should be times and pod ids, not a roster of children.
