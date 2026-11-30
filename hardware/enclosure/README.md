# Enclosure

**Status: Early stage, not yet functional.**

There is no enclosure. This folder has no STL, STEP, FreeCAD, or drawing files. Nothing has been printed for this project.

When design files are added, the plan is to license them under CERN-OHL-P-2.0 (CERN Open Hardware Licence Version 2 - Permissive), not the MIT License used for software and documentation. Each file should carry its own notice. The repository [LICENSE](../../LICENSE) stays MIT.

## What the shell is supposed to become

A small cone or a thick puck a coach can set on grass:

- A window or a translucent top for the RGB LEDs, with a steady light as the normal cue.
- A defined place for the touch or proximity sensor, so "hit" means the athlete reached the pod and not a nearby blade of grass.
- Room for an ESP32 dev board in the first printed version, even if a later version uses a bare module.
- A stable base for short grass. Final weight and footprint are undecided.
- No sharp edges, because the target setting is youth sports.
- A way to open it for USB during early firmware work.
- An optional slit or pair of holes if the same shell is used as a timing gate. That may be a second model. Undecided.

Soccer context: cones get kicked and rained on. Impact strength, waterproofing, and a safe battery compartment are future requirements, not features of a file we have. Do not put a lithium cell in a printed cone from this README.

## Before anyone models it

These are starting dimensions for an empty puck mock-up, not validated
dimensions for a pod used by athletes. Use millimeters throughout and
confirm the actual board and sensor sizes before making mounting features.

| Feature | Starting target | Why |
| --- | --- | --- |
| Outer envelope | Ø120 base, Ø90 top, 45 high | A low, broad puck gives a starting shape for checking tip and snag behavior. Start with a 5 mm radius on exposed outer edges. |
| Ground contact | Flat Ø100 contact area; no stakes or projecting feet | Keep contact broad on short grass. Try the empty mock-up on uneven turf and check for rocking or tipping from a light nudge. |
| LED window | Ø25 centered on the top | Start with a flush translucent patch for the steady cue. Check visibility from the side before choosing the final shape. |
| Sensor area | Reserve 30 × 25 on the top, with room for a removable insert and a trial Ø12 aperture | Keep the first insert blank until a sensor is chosen. Do not commit to a touch or optical opening based on this drawing alone. |
| Board space | Reserve 65 × 35 × 20 inside, with one side left clear for USB access | This is a fit envelope, not a verified mounting pattern. Check the actual dev board and plug before putting holes in the model. |

Keep the sensor area separate from the LED window. On the 90 mm top,
place the center of the 30 × 25 area 27 mm from the center of the top,
with its long side tangential to the window.
Leave at least 2 mm of surface between the two regions in the first sketch.
A timing-gate opening is a separate decision; do not cut it into this mock-up.

**Later impact check.** Do not ask an athlete to kick the prototype. For a
future controlled test on an empty shell, check that a side strike does not
split the case, expose sharp edges, or eject the window or sensor insert.
If a part comes loose, revise the retention before considering field use.
This is a failure checklist, not an impact rating. Water ingress, electronics
retention, and battery protection still need separate design and validation;
do not put a cell in the mock-up.

Suggested later filenames, once they exist:

- `pod-source/` for the editable CAD.
- `pod-v0.stl` for a specific exported print, named with the version, not `final.stl`.
- A short print note: material, layer height tried, and whether supports were needed.

## Print settings

None. There is no geometry to slice.
