# Architecture

**Status: Early stage, not yet functional.**

This page describes the system Agility Trainer is aiming at. No pod, hub, or app has been built. Radio traffic below is a draft. Timing numbers do not exist.

The audience is a contributor who wants to know how the pieces are supposed to fit before writing firmware or buying a board.

## Pieces

| Piece | What it is | Talks to |
| --- | --- | --- |
| Reaction pod | ESP32, RGB LEDs, buzzer, touch or proximity sensor | Hub, over ESP-NOW |
| Timing gate | The same board and firmware, role set to gate, with a break-beam or time-of-flight across a lane | Hub, over ESP-NOW |
| Hub | One ESP32. May be one of the pods, wearing an extra role | Pods over ESP-NOW, phone over BLE |
| Phone or web app | Starts drills, shows times, writes CSV | Hub, over BLE |

Phones do not implement ESP-NOW. That is why a hub exists. ESP-NOW is the plan between pods because it is built into the ESP32 and does not need a router on a field. BLE is the plan for the phone because browsers and phone operating systems already speak it.

Running BLE and ESP-NOW on the same ESP32 at the same time is a known coexistence problem. It has not been tried in this project. Phase 2 of the [roadmap](ROADMAP.md) is ESP-NOW only, on purpose.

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

Inside one pod, as planned:

```mermaid
flowchart TB
  mcu[ESP32]
  led[RGB LEDs]
  buzz[Buzzer]
  sense[Touch or proximity]
  gateSense[Optional gate sensor]
  power[USB now, battery later]

  mcu --> led
  mcu --> buzz
  sense --> mcu
  gateSense --> mcu
  power --> mcu
```

## Planned message flow

Random-light reaction, the way the first drill is supposed to work once Phase 3 and Phase 4 exist:

```mermaid
sequenceDiagram
  participant App
  participant Hub
  participant Pod
  Note over App,Pod: Planned flow. Not implemented.
  App->>Hub: start random-light drill
  Hub->>Pod: ARM
  Hub->>Pod: STIMULUS color and deadline
  Pod-->>Hub: HIT with local delta_ms
  Hub-->>App: one result
  App->>App: append a CSV row
```

The hit time for this drill should be measured on the pod that turned the light on: local `millis()` at the stimulus, local `millis()` at the sensor, subtract. That delta does not need the hub's clock. Sprint splits are a different problem; see [Clocks](#clocks).

## Pod firmware states

The table lists the eight states in `DrillState` in
[firmware/src/main.cpp](../firmware/src/main.cpp). The diagram below shows the
planned drill flow, not the complete set of desk-check transitions.

| State | Planned meaning |
| --- | --- |
| `Boot` | Pins off, then go to `Idle`. |
| `Idle` | Waiting for `ARM`. LEDs off. |
| `Armed` | In a drill, waiting for a stimulus or for gate mode. |
| `Stimulus` | Show the color and start the local timer. |
| `AwaitHit` | Wait for the sensor or for the timeout. |
| `GateTiming` | Wait for a beam break. Used by sprint mode. |
| `Complete` | Report the event, then return to `Idle`. |
| `Fault` | Something failed. The skeleton only enters this if a desk-check asks it to. There is no real fault policy. |

```mermaid
stateDiagram-v2
  [*] --> Boot
  Boot --> Idle
  Idle --> Armed: ARM
  Armed --> Stimulus: STIMULUS
  Armed --> GateTiming: gate role
  Stimulus --> AwaitHit
  AwaitHit --> Complete: hit or timeout
  GateTiming --> Complete: beam break
  Complete --> Idle
  Idle --> Fault: unplanned
  Armed --> Fault: unplanned
  Fault --> Idle: cleared later
```

**What the serial desk-check can do today:**

- From `Idle`, `a` enters `Armed`. From `Armed`, `s` enters `Stimulus`
  and the next step moves to `AwaitHit`. A simulated hit (`h`) or a timeout
  advances to `Complete`.
- From `Armed`, `t` enters `GateTiming`; a simulated beam break (`g`)
  advances to `Complete`. The next step after `Complete` returns to `Idle`
  for either route.
- The `x` and `i` commands are manual overrides with no source-state check:
  `x` enters `Fault`; `i` clears timing, turns off the cues, and enters
  `Idle`. These keys do not implement the planned fault policy or use radio
  packets.

## Draft protocol, version 0

Not on the air. Not agreed beyond this page. Little-endian. Packed layout the firmware `static_assert`s against, so the comment and the struct can be checked in review.

| Offset | Field | Size | Meaning |
| --- | --- | --- | --- |
| 0 | `version` | 1 | `0` |
| 1 | `type` | 1 | Message type below |
| 2 | `pod_id` | 1 | Sender. `0` is reserved for the hub |
| 3 | `seq` | 1 | Increments per send, wraps at 255 |
| 4 | `time_ms` | 4 | Sender's local `millis()`, or a delta when the type says so |
| 8 | `payload` | 8 | Type-specific, zero-filled if unused |

Total 16 bytes.

| Type value | Name | Payload plan |
| --- | --- | --- |
| 1 | `HELLO` | Firmware version in byte 0 |
| 2 | `ARM` | Drill id in byte 0 |
| 3 | `DISARM` | Empty |
| 4 | `STIMULUS` | R, G, B, and a timeout in milliseconds as a uint16 |
| 5 | `HIT` | `time_ms` holds the local delta, not a clock reading |
| 6 | `GATE` | Crossing event. Timestamp meaning is unsolved |
| 7 | `TIMEOUT` | Athlete did not hit before the deadline |
| 8 | `DRILL_DONE` | Hub to pods, or hub to app later over BLE |

No encryption, no pairing story, and no replay protection in version 0. That is acceptable only for a bench test of lights and times. It is not acceptable for a device that should ignore strangers on a shared field. Call that out again before any field use.

MAC addresses are not in the packet. A future config step should add peers. The skeleton does not hard-code any.

BLE from the hub to the phone is not specified yet. The app memo on the roadmap is where that should land. A reasonable first experiment is one GATT characteristic that carries the same 16-byte struct, so there are not two dialects on day one. That is a suggestion, not a decision.

## Clocks

Pods do not share a clock. ESP-NOW delivery time is not a constant, and it has not been measured here.

Consequences for the plan:

- Random-light reaction can be timed locally on the stimulus pod and sent as a delta. Prefer this for the first real measurement.
- A shuttle needs a series of those deltas, one per leg, each from the pod that lit. The total is a sum of pod-local deltas plus whatever gap the hub inserted between legs. The gap has to be defined in the drill rules or the total is meaningless.
- A sprint split across two gates cannot be two raw `millis()` values subtracted. Options, none tried: sync clocks and estimate the error, or timestamp arrivals at the hub and publish the jitter. The project must not print a split with a false precision (no "millisecond accurate" claim).

Until one of those options is implemented and written up with a method, sprint numbers are not a goal the firmware should pretend to produce.

## Sensors

Three candidates, none selected. The bill of materials lists price guesses. The roadmap asks for a short memo before buying.

| Candidate | Idea | Open risk |
| --- | --- | --- |
| Capacitive pad | A copper pad, or a small touch IC, on the top of the pod | Gloves, wet grass, and a foot instead of a finger may never register |
| Time-of-flight | A VL53L0X-class module looks upward or across a lane | Sunlight, cost, and range on grass are unknown here |
| IR | Reflective sensor for a "touch", or an emitter and detector pair for a gate | Alignment and daylight |

The firmware stub reads neither. `readSensors()` returns "no touch" and "beam intact".

## Power

Phase 1 is USB from the dev board's connector.

A later pod is planned to use a single-cell lithium battery and a charge IC, because coaches will not want a cable per cone. This repository does not specify cells, protection boards, wire gauges, or charge settings. A crushed or wet pack in a youth session is a hazard the design has not addressed. Do not build a battery into an enclosure from these pages.

## What the skeleton actually does

[firmware/src/main.cpp](../firmware/src/main.cpp) boots, turns outputs off, and sits in `Idle`. Typed letters on the serial port can walk the state machine so a reviewer can see the transitions. `espNowStart()` does not call `esp_now_init`. `setColor()` writes the LED pins as on or off only. Nothing is calibrated.

The sketch was compiled once as a build check (PlatformIO, `espressif32` 8.0.0, board `esp32dev`). It has not been flashed.

## Open decisions

1. Classic ESP32 versus a C3 or S3 module. The PlatformIO env is `esp32dev` as a common first board, not a final part choice.
2. Discrete RGB LED versus a WS2812-style LED. The stub uses three GPIO pins.
3. Which sensor, from the table above.
4. Whether the hub is a dedicated board or pod 1 in hub mode.
5. Web Bluetooth versus a native app.
6. How sprint clocks will work.
7. Enclosure size. See [hardware/enclosure/README.md](../hardware/enclosure/README.md).
