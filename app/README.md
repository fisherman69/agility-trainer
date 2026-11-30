# App

**Status: Early stage, not yet functional.**

There is no phone app and no web app in this folder. No framework has been chosen. No screen has been designed beyond the list below.

The planned job is small. A coach starts a drill, watches times arrive, and saves a CSV on the phone. The drills are specified as drafts in [docs/DRILLS.md](../docs/DRILLS.md). The radio path that would feed the app is a draft in [docs/ARCHITECTURE.md](../docs/ARCHITECTURE.md).

## Planned screens

1. **Session.** Pick `random_light`, `shuttle`, or `sprint`. Set rep count and a timeout. No athlete profile.
2. **Live.** Show the current rep and the last result in milliseconds. Provide a stop control.
3. **Export.** Write the CSV locally and hand it to the phone's share sheet or a file download. Columns are drafted in the drills doc. They are not frozen.

## Data plan

- Times and pod ids stay on the device.
- No account, no server, no analytics in the first version.
- Do not add fields for a child's name, photo, or birth date. The project is aimed at youth sports, and a roster is out of scope.

## Proposed approach

| Approach | Good for | Trade-off |
| --- | --- | --- |
| [Web Bluetooth](https://developer.chrome.com/docs/capabilities/bluetooth) | A small HTTPS page on a supported Android phone. A tap opens the device chooser; the page can receive a result and save a local CSV without installing an app. | Check the target browser first. Keep the page in the foreground and do not treat it as a cross-phone solution. |
| Small native app | Platform BLE APIs on [iOS](https://developer.apple.com/documentation/corebluetooth) and [Android](https://developer.android.com/develop/connectivity/bluetooth/ble/ble-overview) can use the same hub service. Native file sharing can handle the CSV. | More build, permission, and device testing work. Start with one target platform if browser support rules out the web approach. |

**First experiment, not implemented:** Use a foreground HTTPS page on a
supported Android phone to verify the Phase 4 link. Tap Connect, select the
test hub, subscribe to one result, show its time, and save a CSV containing
one row. Begin with a synthetic result from the hub, not an athlete
measurement. Reopen the file and check the pod id and integer milliseconds.
If the intended phone cannot connect from its browser, try the same steps
with a small native client before choosing a framework.

## What the hub needs to expose over BLE

- For the first experiment, advertise a test GATT service and expose one
  notify characteristic that carries the draft 16-byte result described in
  the [protocol notes](../docs/ARCHITECTURE.md#draft-protocol-version-0).
  The phone should wait for a notification before showing a result. A lost
  connection should be visible, not presented as a valid time.
- Before a coach can start or stop a real drill, plan a writable control
  characteristic and hub status that confirms whether the request was
  accepted. Leave the command encoding and pairing rules for a separate
  design. For the first experiment, trigger the synthetic result at the hub.

This is a bench plan only. It does not add a web or native runtime, choose
a framework, or change the draft packet or CSV schema.
