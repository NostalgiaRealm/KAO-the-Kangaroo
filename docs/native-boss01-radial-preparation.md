# Native Boss1 radial strategy

The later single32bpp native trial now succeeds at the first accepted hit,
tick1024, with100health. Its actual execution and audiovisual limits are in
`native-boss01-radial-session32.md` and `native-boss01-radial32-av.md`.
The preparation and offline evidence below retain their original scope.

`tools/native/capture_boss01_first_cycle.py --strategy radial` explicitly selects
the new external route. The existing first-cycle strategy remains the default
(`--strategy direct`), and its failed native recording is unchanged. Neither
strategy changes product code or native gameplay rules.

The exact executed pre-radial tool, inherited guards, JavaScript controller and
prior test are preserved under
`evidence/reference/boss01-first-cycle32-20261024-tool-source/`. Its
`reconstruction-manifest.json` verifies all four files against the already
recorded trial/offline hashes. The two edited files were recovered by reversing
only this later patch; the manifest explicitly distinguishes that recovery from
a contemporaneous backup. The new radial files are not substituted into the
historical trial's provenance.

The independent helper `tools/native/boss01_radial_controller.py` translates the
radial approach from `tools/observed_boss01_repeat_controller.mjs`. It consumes
prepared `[native X,Y,-Z]` observations; the capture tool retains native XYZ in
the raw journal and performs the conversion at the controller boundary. Returned
targets use prepared XZ. All runtime output records the selected strategy and
hashes the native helper and original JavaScript controller.

## Reused behavior and new capture policy

The existing repeat approach retreats toward an opposite300-unit point, waits
for a reset anvil/state8 and a walking boss with cooldown≤0 more than260 units
from the anvil, then advances around180-unit radial waypoints. Angular waypoint
steps are limited to0.5radians, with a140-unit final alignment target. Observed
chase/state2 or4 selects the trap center; arming selects an immediate opposite
120-unit dodge. Vulnerable state0x41 with slot other than4 selects the same
approach/punch policy as before. These distances are browser-tested external
strategy choices, not native constants.

Fresh first-cycle entry needs an explicit admission rule because its anvil is
state1, not state8. The optional strategy requires:

- Anvil exactly at its sampled home, state1 with wait−1/fade−1, or reset state8.
- Boss walking/state1, cooldown≤0 and XZ distance strictly above260 from home.
- Zero accepted hits; the shared capture admission also requires settled ground,
  stop animation, no effective movement input and no active attack.

If admitted, it starts the radial lure immediately instead of waiting for a
state8 reset that may never occur. An ambiguous entry aborts without issuing
steering. These are deliberately narrow **capture admission choices**, not
additional original-game restrictions.

A newly observed armed state0x40 is accepted only when a preceding observation
already established the trap phase and the boss is still in chase/state2 or4.
Otherwise the controller aborts and releases its keys. This includes the
conservative case where chase and arming first appear together in one sample.
The policy prevents continuing the known unaligned-drop failure; it does not
prove that the radial path avoids every hazard or guarantees a hit. Post-hit
repeat recordings may begin with an already armed/fading anvil; that initial
condition is not treated as a new arm during offline translation checks. The
live first-cycle tool still refuses such an entry.

## Future invocation and limits

After a separate authorized native runtime/GPU handoff and ordinary Boss1 entry:

```bash
python3 tools/native/capture_boss01_first_cycle.py \
  --pid "$KAO_OWNED_PID" --window "$KAO_WINDOW_ID" \
  --d7vk-log "$KAO_CURRENT_D7VK_LOG" \
  --strategy radial --label boss01-radial32-YYYYMMDD-HHMMSS
```

The existing ownership,32bpp, focus, death/damage/fall, scene, tick-gap/stall,
raw-journal and cleanup safeguards are unchanged. Defaults remain20 capture
seconds and1500 native ticks, with the first new accepted hit ending the attempt.
The tool leaves the process alive and does not send a pause key. No Wine launch,
save installation, AV routing, runtime input or retry occurred during this work.

## Focused offline evidence

`python3 -m unittest tools.native.test_boss01_radial_controller tools.native.test_capture_boss01_first_cycle -v`
passes20 tests. The retained report is
`evidence/native/boss01-radial-offline-tests.txt`.

The translation agrees with the existing JavaScript repeat controller across
all390 second-cycle and404 third-cycle browser observations:794 total. Keys,
phases, attack/stop outcomes agree; computed targets/distances agree within1e−10.
Those historical repeat comparisons explicitly retain the original4000-tick
planning limit and allow a post-hit initial state. They are not a fresh native
trial or proof that the1500-tick live first-cycle limit is sufficient.

Additional checks cover fresh state1/state8 admission, rejected ambiguous entry,
the recorded native baseline's180-unit first waypoint, early/simultaneous arming,
loss of chase before arming, immediate dodge after verified alignment, explicit
strategy selection, unchanged direct default, first-hit stop and key release on
the new abort. Existing162 first-cycle browser comparisons and original capture
guards still pass. No full product suite or browser/GPU validation was run.
