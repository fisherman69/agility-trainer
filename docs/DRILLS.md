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

CSV is a plan. A single draft to argue about, not a format anyone has exported:

| Column | Meaning |
| --- | --- |
| `session_id` | An id the phone generates locally. Not an account |
| `drill` | `random_light`, `shuttle`, or `sprint` |
| `rep` | Rep number inside the session, starting at 1 |
| `pod_id` | Pod that observed the event |
| `event` | `hit`, `timeout`, `split`, or `leg` |
| `t_ms` | Integer milliseconds. See the drill for what zero means |
| `note` | Optional coach text. Empty by default |

Times are integers because the design does not have a tested sub-millisecond source. Extra decimal places would be fake precision.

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
4. Count the first new sensor trigger on the lit pod at or after light-on,
   but strictly before the timeout. Ignore triggers before light-on, on
   other pods, or after the rep ends. A second tap never adds a result.
5. On a hit, the pod goes dark and records `hit` with `t_ms` equal to the
   elapsed time on that pod. If no eligible trigger arrives before the
   deadline, the pod goes dark and records `timeout` with `t_ms` equal to
   the configured timeout. The draft default is 3,000 ms, independent of
   spacing. A trigger exactly at the deadline is a timeout.
6. Each stimulus produces one completed result. Repeat until the planned rep
   count is reached. If the coach stops mid-rep, discard the incomplete rep.

**Coach view.** Show the current rep number and the last completed result.
A hit shows the responding pod and elapsed milliseconds. A timeout shows
the selected pod and a separate “Timed out” label, not a reaction time.
Any ready cues follow the [cue settings](#cues-flashes-and-sound).

**Sensor choice stays open.** A trigger here is a sensor event on paper, not a
rule about which body part must touch a pod. The sensor memo will settle what
makes a physical trigger.

**Paper check.** If pod 2 lights at 0 ms and gets taps at 900 and 950 ms,
record one hit at 900 ms. If only another pod is tapped, or pod 2 first
registers a tap at 3,000 ms, record a timeout at 3,000 ms. These are made-up
examples, not athlete or hardware results.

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
