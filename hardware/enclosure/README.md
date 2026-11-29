# Enclosure

**Status: Early stage, not yet functional.**

There is no enclosure. This folder has no STL, STEP, FreeCAD, or drawing files. Nothing has been printed for this project.

When design files are added, the plan is to license them under CERN-OHL-P-2.0 (CERN Open Hardware Licence Version 2 - Permissive), not the MIT License used for software and documentation. Each file should carry its own notice. The repository [LICENSE](../../LICENSE) stays MIT.

## What the shell is supposed to become

A small cone or a thick puck a coach can set on grass:

- A window or a translucent top for the RGB LEDs, with a steady light as the normal cue.
- A defined place for the touch or proximity sensor, so "hit" means the athlete reached the pod and not a nearby blade of grass.
- Room for an ESP32 dev board in the first printed version, even if a later version uses a bare module.
- A stable base that does not fall over in a breeze. Weight and footprint are undecided.
- No sharp edges, because the target setting is youth sports.
- A way to open it for USB during early firmware work.
- An optional slit or pair of holes if the same shell is used as a timing gate. That may be a second model. Undecided.

Soccer context: cones get kicked and rained on. Impact strength, waterproofing, and a safe battery compartment are future requirements, not features of a file we have. Do not put a lithium cell in a printed cone from this README.

## Before anyone models it

The roadmap asks for a constraint list with numbers: target footprint, height, LED window, sensor opening, and how a player interacting with it should be treated. Please add those numbers here, with the reasons, before committing CAD.

Suggested later filenames, once they exist:

- `pod-source/` for the editable CAD.
- `pod-v0.stl` for a specific exported print, named with the version, not `final.stl`.
- A short print note: material, layer height tried, and whether supports were needed.

## Print settings

None. There is no geometry to slice.
