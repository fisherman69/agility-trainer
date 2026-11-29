# Drills

**Status: Early stage, not yet functional.**

These are the drills the project intends to support. They are written so a coach can picture the session and a contributor can see what the firmware and the app have to record. Nobody has run them on this hardware, because the hardware does not exist yet.

Sport context: youth soccer is the first target. Distances below are examples a coach might choose, not a standard this project has validated. The app, when it exists, should let the coach set distance and reps. It should not invent a normative time for an age group.

Athletes in mind include children and teenagers. Session files should store times and pod ids. They should not require names, birth dates, or team rosters.

## Shared session shape

Planned, for every drill:

1. Coach places the pods and picks the drill on the phone.
2. The hub arms the pods. A short cue (one beep, one flash) means "ready", if the coach left cues on.
3. The drill runs.
4. The phone shows each result as it arrives and can append a CSV row.
5. The coach stops the drill. Pods return to idle and go dark.

## Draft CSV schema

CSV is a plan, not a format anyone has exported. Use one header followed by one row per result, in UTF-8. Quote fields containing commas, quotes or line breaks using ordinary CSV quoting.

| Column | Meaning |
| --- | --- |
| `session_id` | An opaque id the phone generates locally once per session; repeat it on every row. Not an account or athlete id |
| `session_started_at` | Session start, ISO 8601 date and time with a numeric UTC offset (or `Z` for UTC). Repeat it on every row |
| `drill` | `random_light`, `shuttle`, or `sprint` |
| `rep` | Repetition number inside the session, starting at 1 (one stimulus, shuttle set, or sprint run) |
| `segment` | Leg or split number within a repetition, starting at 1; empty for random-light |
| `pod_id` | Numeric id of the pod or gate that observed the result; not a hardware address |
| `event` | `hit`, `timeout`, `split`, or `leg` |
| `t_ms` | Non-negative integer milliseconds, using the time origin defined by each drill below |
| `note` | Optional coach text, empty by default. Do not include names or other identifying details |

The session start is wall-clock metadata for organizing exports, not a source of elapsed times. Record its offset at the start and keep it unchanged throughout the session. Times are integers because the design does not have a tested sub-millisecond source. Extra decimal places would be fake precision.

Illustrative CSV rows with made-up values, not hardware or athlete results:

```csv
session_id,session_started_at,drill,rep,segment,pod_id,event,t_ms,note
demo-reaction,2026-01-01T10:00:00+00:00,random_light,1,,2,hit,843,
demo-shuttle,2026-01-01T10:05:00+00:00,shuttle,1,1,2,leg,1750,
demo-sprint,2026-01-01T10:10:00+00:00,sprint,1,1,2,split,1180,
```

The reaction row is a local stimulus-to-hit delta; a timeout row would store the configured timeout, not a hit. The shuttle row is a single destination-pod leg delta, not a whole-set total. The sprint row shows only the intended layout for a future gate-to-gate split. Do not export a measured sprint split until the clock method and bench check described in [ARCHITECTURE.md](ARCHITECTURE.md#clocks) exist. Likewise, do not export a shuttle total until the handoff gap has been defined.

## Random light reaction

**Goal.** Practice seeing a signal and getting to that cone. The recorded number is the interval from "this pod turned on" to "this pod's sensor tripped", measured on that pod.

**Setup plan.**

- Two or more reaction pods, far enough apart that the athlete has to move. A coach might start around 5 m apart for a first youth grid. That distance is an example, not a tested protocol.
- Pods idle, dark, quiet.
- The hub picks the next pod with a random choice among the armed pods. How random, and whether the same pod can light twice in a row, is an open question (default in this draft: yes, it can repeat).

**Planned sequence.**

1. Hub sends `ARM`.
2. After a delay the coach configured (draft default: a random wait from 1 s to 4 s, so the athlete cannot count a fixed rhythm), the hub sends `STIMULUS` to one pod.
3. That pod lights a single color (draft: green means go) and starts a local timer.
4. The athlete moves and triggers the sensor.
5. The pod sends `HIT` with `t_ms` equal to the local delta, then goes dark.
6. If no hit arrives before the timeout (draft default: 3 s), the pod sends `TIMEOUT`, records `t_ms` as the timeout value, and goes dark.
7. Repeat for the planned number of reps.

**What a hit is.** Not decided at the sensor level. The rule this drill wants is "the athlete clearly arrived", with one event per stimulus. A second trigger before the next stimulus should be ignored. Whether a foot, a hand, or a stick is the intended target depends on the sensor memo. Until a sensor works on the bench, the rule stays "one accepted trigger after the light".

**False starts.** If a pod sees a trigger while it is armed but not the stimulus pod, the draft plan is to ignore it. A later drill could call that a false start. Not in the first version.

**Open questions.**

- Should the ready cue be optional for athletes who are sensitive to beeps or flashes?
- Is 3 s the right timeout for a 5 m run in a youth session, or should timeout scale with spacing?
- Does the coach's screen show a running rep, or only completed times?

## Shuttle

**Goal.** Repeated turns between two points, with a split per leg.

**Setup plan.**

- Two reaction pods. Example spacing: 10 m, a common youth shuttle distance. Example only.
- The athlete starts at pod A.

**Planned sequence.**

1. Pod A lights. The athlete triggers A. That trigger is the start, `t_ms = 0` for the set. It is not a reaction time.
2. Pod A goes dark. Pod B lights.
3. The athlete runs to B and triggers it. The leg time is B's local measurement if B was the pod that lit, using the same local-delta rule as random-light. Adding legs into a total also needs a defined handoff at the hub, because the two pods do not share a clock. See [ARCHITECTURE.md](ARCHITECTURE.md#clocks).
4. Pods alternate until the planned number of legs (draft default: 4, a down-and-back twice) or the coach stops.
5. Each leg is a CSV row with `event = leg`. A final row can store the sum once the sum is well defined.

**Open questions.**

- Is the start a light, a beep, or the first trigger?
- What happens if the athlete hits the wrong pod?
- The total time is not honest until the handoff gap is specified. Do not display a total in the app until that sentence exists.

## Sprint timing

**Goal.** Splits through gates, without requiring a touch. Useful for a short sprint or a deceleration zone. Soccer is the example: a 10 m or 20 m run. Distances are coach-chosen.

**Setup plan.**

- Two or more pods in gate role, spaced along a lane.
- Each gate has an IR break-beam or a time-of-flight path across the lane. The part is not chosen.
- LEDs can mark the lane. They are not the stimulus for this drill.

**Planned sequence.**

1. Hub arms the gates.
2. The athlete starts behind the first gate. How the start is given (self-start through gate 1, or a beep) is open. Draft: the first beam break is the start, `t_ms = 0`.
3. Each later gate sends a `GATE` event.
4. The split is the difference between two crossings.

**Clock limit.** Two gates do not share `millis()`. A split computed by subtracting those counters is wrong. A split computed from when the hub heard each packet includes radio delay. Neither method has been built or measured. The drill is in the plan because it is a goal. The firmware should not show a sprint time until [the clock section](ARCHITECTURE.md#clocks) has a chosen method and a bench note.

**Open questions.**

- Beam height for youth athletes of different ages.
- What counts as a break versus a swinging arm.
- One direction only, or a reliable way to ignore people walking back through the lane.

## Cues, flashes, and sound

Planned defaults, not implemented:

- One color means go. Avoid patterns that flash in the 5–30 Hz range, which is the range associated with photosensitive seizures. A steady light plus a single beep is the intended cue.
- A setting to disable sound.
- A setting to disable flashing entirely, leaving a steady light.

These are safety goals for a youth project. They are not a medical review, and they are not code yet.

## Not in the first design

Ideas that should wait until the three drills above exist on a bench:

- Go / no-go colors (run only on green).
- A sequence the athlete has to remember.
- More than one athlete at once, or pod ownership per person.
- Comparing an athlete to a database of other athletes.

## What this page will not claim

Running these drills on real pods, once that is possible, still would not by itself show that the training improves speed, agility, or soccer performance. That would take a study this project has not designed. The app should describe itself as a timer for the session the coach chose.
