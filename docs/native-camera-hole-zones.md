# Original camera height over named hole zones

The port had the camera height clamp but did not derive the hole-type bit
from zone names. Its membership check also incorrectly included Y. Original
loader `00456be0` sets bit0x100 for the case-insensitive `zone_hole` prefix;
the prepared records retain the on-disk type. Original camera `00426eb0`
then calls `004a6260`, an inclusive X/Z rectangle test that ignores hero Y.
The zone's enabled byte is not checked. For overlapping eligible zones, the
camera endpoint is raised to the highest zone maximum Y, never lowered.

`src/game/camera.js` now normalizes its private zone records through the same
loader helper used by scene events, then applies `nativeCameraHoleHeight`.
The existing falling-camera freeze and scripted-path branches still bypass
the clamp. Prepared metadata and original assets are not changed. This is a
port correction restoring original behavior, not an intentional game change.

## Focused evidence

`tools/native/emulate_camera_hole_zones.py` executes the original426eb0
follow/fall/tracking gates, zone traversal,4a6260 membership and clamp. Input,
camera candidate generation, scripted movement and final composition are
hooked to supplied values, isolating the zone rule from collision/projection.
The original executable hash is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`, FPCW007f.

The fixture covers30 controlled cases and all54 authored hole zones across19
scenes. Controlled cases include both rectangle edges, points just outside,
hero Y±10000, an independently disabled zone, unrelated type bits, overlapping
zones and an already-higher endpoint. The original global disabled-camera
gate is retained as native evidence; it is the existing caller's responsibility
and is not exposed as a new `NativeCamera` option.

Five new source checks compare81 eligible cases in both coordinate conventions:
162 exact endpoint heights. They also check actual raw scene names/bounds,
real camera-constructor/update wiring, nonmatching-name bit clearing, metadata
preservation and fall/path exclusions. The affected camera, authored-camera
and scripted-camera checks total23 passes. No full product suite or timing
sweep was repeated for this spatial rule.

```bash
re-python tools/native/emulate_camera_hole_zones.py '.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/camera-hole-zones.test.js tests/camera.test.js tests/authored-camera.test.js tests/scripted-camera.test.js
```

The emulator refuses to overwrite its report. Evidence is
`evidence/native/camera-hole-zones-emulated.json`, its separate
`camera-hole-zones-provenance.json` with19 scene hashes, and
`camera-hole-zones-tests.txt`. These are source/component checks, not captured
native viewpoints or a complete camera parity claim. ProductionChFM9HDm
passes one focused Chromium Level28 entry: raw named hole0x100, heroY−132
below its minimum−56, endpointY exactly189 and smoothed cameraY188.998 at
tick269. The ordinary origin candidate is73, proving the clamp is active.
The controlled save fixture enters via the menu, pauses through the UI, and
reads the existing camera closure without mutating it. There are no browser
or HTTP errors. See `browser/camera-hole-level28.json` and its screenshot.
This is a single production integration case, not earned Level28 progression.
The earned Level08 run and archivedDj retain their earlier implementation.
