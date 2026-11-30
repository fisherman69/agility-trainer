# Requirements for a future rechargeable supply

**Status: Requirements only. No pack, charger, or battery enclosure has
been designed or approved.**

## Phase 1 stays USB-only

Use the dev board's USB connection on a dry bench. Do not add a lithium
cell, holder, charging circuit, or improvised power pack. Do not take a
battery prototype onto the field or put a cell in the enclosure mock-up.
See the [BOM](../hardware/BOM.md) and [roadmap](ROADMAP.md).

## Before a later 1S supply is considered

- **Protection.** Require a protected supply with independent protection
  against overcharge, over-discharge, overcurrent, short circuits, and
  unsafe temperature. The safety case must not depend on the firmware
  running. Do not use loose or salvaged cells.
- **Charging.** Use charging equipment approved for the chosen supply
  and follow its manufacturer's limits. The design must prevent charging
  after a fault or while the unit is wet, damaged, or outside approved
  conditions. Keep any later charging in a dry, supervised place, away
  from the field.
- **Crush or impact.** The enclosure must keep the supply retained,
  shield contacts from shorting, and protect it from compression or
  puncture. If the case is crushed, cracked, or opens on impact, take
  the unit out of service. Do not try to charge or reuse it after damage.
- **Rain or water ingress.** Keep moisture away from the supply and
  charging contacts. If water gets inside or damage is suspected, keep
  the unit out of service. Do not rely on drying it out as proof that it
  is safe to charge.

Before choosing parts, have a qualified reviewer check the supply, charger
and enclosure together, including the response to faults, impact and water
ingress. Use an empty mock-up for early fit checks. Leave destructive or
energized validation to qualified personnel with appropriate facilities.
No impact resistance, ingress rating or field readiness is claimed here.

Background: [CPSC warning on loose lithium-ion cells](https://www.cpsc.gov/Newsroom/News-Releases/2021/CPSC-Issues-Consumer-Safety-Warning-Serious-Injury-or-Death-Can-Occur-if-Lithium-Ion-Battery-Cells-Are-Separated-from-Battery-Packs-and-Used-to-Power-Devices)
and [Health Canada lithium-ion battery safety guidance](https://www.canada.ca/en/health-canada/services/household-products/battery-safety/lithium-ion.html).
