# Draft bill of materials

**Status: Early stage, not yet functional.**

This is a shopping sketch for one reaction pod, so a contributor can see the kind of parts the design is aiming at. It is not a kit list, not an order form, and not evidence that a pod has been built.

**All prices are rough 2026 hobby-retail estimates in US dollars, before tax and shipping.** They are not quotes. They will be wrong. Nothing in this table was priced from a cart for this project, and no vendor is endorsed.

The first build on the [roadmap](../docs/ROADMAP.md) should be a development board on USB plus whatever single sensor a short memo recommends. Do not buy a battery, a charge board, or enclosure filament in order to "complete the pod." Those rows are here so the cost goal is visible.

## One pod, early guess

| Qty | Item | Example class of part, not a final choice | Role | Est. unit price (USD) |
| --- | --- | --- | --- | --- |
| 1 | ESP32 module or dev board | ESP32-WROOM-32 module, or a common dev board for Phase 1. ESP32-C3 and S3 are still open | MCU and radio | Module 3–7. Dev board 8–15 |
| 1 | RGB light | 8-pixel WS2812B-style stick, or three discrete LEDs plus resistors | Stimulus | 1–4 |
| 1 | Buzzer | 3.3 V active or passive module | Cue | 0.30–1.50 |
| 1 | Touch or proximity | PCB pad, TTP223-class touch module, VL53L0X-class time-of-flight, or a reflective IR module | Hit detection. See the [Phase 1 sensor memo](../docs/SENSORS.md) | 0–8 |
| 1 | Gate sensor, optional | 940 nm emitter and detector pair, or the same time-of-flight part aimed across the lane | Sprint mode only | 1–4 if bought as a pair |
| 1 | Battery, later | Single-cell LiPo around 1000 mAh, or one 18650 in a holder | Portable power. Not for Phase 1 | 3–8 |
| 1 | Charge and protection, later | A module that actually includes protection, not a bare charge IC alone | Recharge. Not specified yet | 0.50–3 |
| 1 | Switch and wiring | Slide switch, header wire, fasteners | Assembly | 1–3 |
| 1 | Enclosure material | PLA or PETG for a first print | Housing. No model yet | 1–4 of filament |

**Rough stack-up, if every row were bought for one pod: on the order of 15–40 USD.** That sentence is an estimate of estimates. It leaves out tools, a phone the coach already has, failed prints, tax, and shipping. A USB dev-board experiment is the small end of the range and is the one this project actually wants someone to do first.

A set of four reaction pods would multiply the pod rows. The hub can be one of the four in the current plan, so it is not an extra line yet. A spare dev board for the bench is worth more than a fourth enclosure.

## Power, stated again

Do not build a lithium pack from this page. There is no schematic, no protection requirement that has been reviewed, and no enclosure to contain a damaged cell. Youth sessions and soccer kicks make that worse, not better. Phase 1 is the USB port on a dev board.

When a battery note exists, this table should link to it and drop the vague "TP4056-class" shorthand unless the note names a protected solution on purpose. Many cheap charge modules omit protection. That is a reason to wait, not a recipe to copy.

## Enclosure

Print goals and the license plan are in [enclosure/README.md](enclosure/README.md). Filament mass is unknown because there is no model, so the filament price is only an order-of-magnitude guess.

## What this list is waiting on

- A bench check of the first sensor candidate before buying more than one.
- A packet and a successful two-board hello before buying four of anything.
- A battery requirements note (roadmap task 6) before buying cells.
- CAD under CERN-OHL-P before treating the enclosure row as a part.
