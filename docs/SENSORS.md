# Phase 1 sensor choice

**Status: Bench proposal only. Nothing has been measured on a pod.**

The first question is whether one sensor can distinguish a deliberate hand
tap or shoe contact from nearby grass. This memo is for a reaction pod, not
a sprint timing gate. Keep Phase 1 to one USB-powered development board
and one candidate sensor.

| Candidate | Why try it | What could rule it out |
| --- | --- | --- |
| Capacitive pad ([Microchip design guide](https://www.microchip.com/en-us/application-notes/an2934)) | A covered pad can give a simple contact signal without a line of sight. A momentary breakout is a quick way to test deliberate taps. | A glove, shoe sole, or thick cover may reduce the signal. Moisture can shift the baseline or register as contact. |
| VL53L0X time-of-flight breakout ([ST datasheet](https://www.st.com/resource/en/datasheet/vl53l0x.pdf)) | A distance reading can detect an approaching hand or shoe without contact. | A leaf accepted as a target, an invalid reading in bright light, or a cover changing the reported distance could make a simple threshold unreliable. ST's range figures depend on ambient light and the target. |
| TCRT5000 reflective IR ([Vishay datasheet](https://www.vishay.com/docs/83760/tcrt5000.pdf)) | A simple short-range check could detect a hand or shoe very close to an opening. | The datasheet's peak response is at 2.5 mm. A recessed opening, dark shoe, sunlight, or grass at the opening could make it miss a target or trigger early. |

## Try one contact sensor first

Use one [AT42QT1010 momentary breakout](https://www.adafruit.com/product/1374)
for the first hand-tap bench test. A digital touch signal makes it easy to
observe press, hold, and release without choosing an optical opening first.
Budget **about USD 6** for one breakout, before shipping and tax. This is a
2026 planning estimate within the [draft BOM](../hardware/BOM.md), not a
quote or a production part choice. Foot detection is still a hypothesis.

## Reject it if it cannot separate targets from background

- Make 20 deliberate contacts per target: bare hand, gloved hand, and a
  shoe held by hand. Keep the cover and sensor position fixed. Record the
  number of contacts that produced one event, and check that a held contact
  does not become repeated hits.
- With no contact, observe two minutes each with dry and damp grass moving
  near the cover. Keep damp material away from exposed electronics. Use
  a stationary, USB-powered bench setup, not a running or kicking trial.
- A draft screening rule is at least 19 of 20 single events per intended
  target and no false events during either background run. Reject it for
  any intended target that misses that bar. If only the hand passes, keep
  it as a hand-only bench input and try time-of-flight for a shoe target
  next, repeating the background check in shade and bright light.

These are screening criteria for an unbuilt design. Passing would not
establish outdoor reliability or a timing accuracy claim.
