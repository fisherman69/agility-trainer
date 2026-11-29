# Pod firmware

**Status: Early stage, not yet functional.**

PlatformIO sketch for one Agility Trainer pod. It contains a drill state machine and stubs for the LED, the buzzer, the sensor, and ESP-NOW. The sketch was compiled once, as a build check, with PlatformIO and `espressif32` 8.0.0 (Arduino-ESP32 3.3.12) for the `esp32dev` board. It has not been flashed or wired. There is no measured time behind it.

Read [docs/ARCHITECTURE.md](../docs/ARCHITECTURE.md) before changing the packet layout or the states.

## What the sketch will do if you flash it anyway

This is a description of the source, not a test log.

- It prints a banner on serial at 115200.
- It drives the placeholder LED and buzzer pins off.
- It does not call `esp_now_init`. Incoming radio is not registered.
- `readSensors()` always reports "no touch" and "beam intact".
- Letters on the serial port walk the state machine so the transitions can be desk-checked:

| Key | Effect |
| --- | --- |
| `a` | `Idle` to `Armed` |
| `s` | `Armed` to stimulus, then wait for a hit |
| `h` | Fake a hit and print a delta from the stimulus |
| `t` | `Armed` to gate timing |
| `g` | Fake a beam break |
| `x` | `Fault` |
| `i` | Back to `Idle` |
| `?` | Print the keys |

A delta printed after `h` is the time between two serial keys on that desk. It is not an athlete's reaction time.

Pins in `src/main.cpp` are classic-ESP32 placeholders (`esp32dev`). They are not a schematic. Do not treat them as safe on a different module.

## Build

When you choose to try:

```bash
cd firmware
pio run -e pod
```

PlatformIO is required. `platformio.ini` pins `espressif32` 8.0.0 because that is the release the skeleton was compiled against, not because the module choice is final. If the build fails, that is useful news: open an issue with the PlatformIO version and the error, and please do not paper over it by claiming the pod works.

## License

The sketch is MIT, copyright 2026 Paul Thompson. See the repository [LICENSE](../LICENSE).
