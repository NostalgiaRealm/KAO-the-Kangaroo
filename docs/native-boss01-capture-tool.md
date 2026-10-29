# Bounded native Boss1 first-cycle capture preparation

`tools/native/capture_boss01_first_cycle.py` is an external observer and keyboard
controller for the **already running owned reference clone**. Its first live
attempt subsequently aborted on damage with zero hits; see
`native-boss01-first-cycle32.md`. The preparation below proves offline structure
and controller translation only. A successful native first cycle remains
unvalidated.

The tool neither launches Wine nor installs a save, changes focus, pauses or
stops the process, or writes game memory/files. It opens `/proc/PID/mem` read-only
and sends ordinary XTest Up/Left/Right/left-Control requests to the active owned
640×480 reference desktop. The default native key bindings must be in effect.
Only tool-owned held keys are released, including on every failure path.

## Strategy and coordinates

The route is translated from `tools/observed_boss01_controller.mjs`, used by the
successful earned browser first cycle. Its 140-unit lure point, 120-unit opposite
dodge, 650-unit angle deadband, 4096-unit forward cone and punch distances are
external steering choices, **not original engine rules**. Unlike the historical
`control_reference_target.py --lure-anvil`, it starts dodging as soon as an armed
anvil's wait is below150, rather than waiting until below25.

That strategy remains the default, named `direct`. An explicitly selected
`--strategy radial` now uses the separately successful browser repeat approach,
with new fresh-entry admission and early-unaligned-arming guards. See
`native-boss01-radial-preparation.md`. The radial native route has not been run;
the failed direct trace is retained unchanged.

All stored raw poses use native XYZ. The steering adapter alone converts
`[X,Y,Z]` to `[X,Y,-Z]`, preserving native yaw, so the same browser-space bearing
formula applies. Raw samples and controller targets are labelled separately.
Python uses `floor(angle+.5)` to reproduce JavaScript `Math.round`, including
negative half values.

The actor array is `0x513c40`, count `0x513c30`, stride `0x2e0`. This bounded
scene requires exactly two actors, uniquely identified by type5/type6 at
`actor+0x210`; it checks the type6 index against native `0x523868`. It does not
assume anvil/boss array order. Other fields reuse the existing enemy sampler,
including state `+0x60`, animation slot `+0x228`, wait `+0x258`, fade `+0x24c`,
velocity `+0x264`, push `+0x268` and direction `+0x270`.

The anvil home is read directly from shared native `0x523870..78`.
`0041d470` initializes it through `004a3ab0` for the type5 actor, and `0041de70`
copies it back when the anvil resets. Using the current falling/bouncing anvil
position as the lure origin would be incorrect. Hit count `0x523860`, required
hits `0x4cf1a0`, locks and smoothed camera XYZ are retained alongside the player
sampler's54 fields. Death `0x565c64`, fall `0x578d84` and pending outer state
`0x557d38` are additional stop guards; see `004485b0`.

## Admission, limits and cleanup

The existing `capture_player_controls.py` guards are reused: exact clone EXE
command, current-user ownership, unchanged PID start time, no debugger, owned
active window/prefix and no already-held capture key. Current launch-log proof
must show requested X8R8G8B8 and actual B8G8R8A8; both launcher BPP32 and live
640/480/32 globals are checked. All21 protected source hashes are checked before
and after; clone INI, SET and current-save hashes are recorded and compared.

Start on settled Boss1 ground, zero accepted hits, no effective movement input,
and no active boss/anvil attack. An ordinary idle gesture may return to the stop
animation during a bounded no-input wait. Default limits are10 idle-wait seconds,
20 capture seconds and1500 native ticks. The capture uses approximately4ms polling;
it does not simulate absent observations. A gap above32 ticks, clock rewind or
250ms without an advancing tick-stable observation stops and releases input.

It also stops on any health/life change, death/fall counter, scene/mode/transition
change, nonfinite pose, actor identity change, reset of arena metadata, or exit
from a bounded central-arena region (Y −450..−200, XZ radius650 from the anvil).
These are capture safety bounds, not arena geometry or gameplay rules. The first
new accepted hit is successful only if the damage guard also passes. The
controller does not continue into recovery or a second hit.

Every read has Unix/monotonic timestamps and tick-before/tick-after values. Each
observation is immediately appended to a unique `.samples.jsonl`, including
duplicate ticks, crossed-tick rows and invalid observations before guard failure.
Full raw bytes for both actor records are retained. Crossed-tick rows never drive
steering. A stable tick still does not make the separate reads atomic. Key intent,
completion times and decision-to-observation sequence numbers are in the final
`.json` report, together with final cleanup and before/after provenance. Existing
evidence filenames are rejected, not overwritten.

The tool leaves the native process running and sends no Escape or pause command.
After completion an operator must promptly inspect/pause or exit normally; the
controller does not protect an idle player indefinitely. SIGINT/SIGTERM cleanup
is handled, but no program can guarantee cleanup after SIGKILL or host failure.

## Future runtime invocation, not executed

First obtain the shared runtime/GPU handoff, back up the clone as specified in
`reference-next-captures.md`, install only the permitted clone fixture and reach
Boss1 through ordinary UI. Identify the current owned game PID, active reference
window and launch log; use a fresh timestamped label:

```bash
python3 tools/native/capture_boss01_first_cycle.py \
  --pid "$KAO_OWNED_PID" --window "$KAO_WINDOW_ID" \
  --d7vk-log "$KAO_CURRENT_D7VK_LOG" \
  --label boss01-first-cycle32-YYYYMMDD-HHMMSS
```

This command is preparation, not authorization to run while another agent owns
the runtime. The report records raw timestamps for a separately coordinated AV
capture. It does not configure audio routing. A future owned per-game Pulse sink
may isolate Wine from unrelated desktop/microphone audio without changing the
default sink. Measure the actual capture/output rate then; neither a22050Hz cap
nor exact audio/video synchronization is implied by these timestamps.

## Offline validation

`python3 -m unittest tools.native.test_capture_boss01_first_cycle -v` passes12
focused tests. One compares all162 recorded observations from
`earned-boss01-course1-first-cycle.json` against the current JavaScript controller:
all keys, phases, attack states, integer yaw deltas and stop outcomes agree;
derived distances/targets agree within1e−10. This is replay of observations,
not a native simulation or a fresh execution of the browser route.

The other tests use fake memory/window/time providers to cover actor offsets and
raw-byte retention, coordinate reflection, early dodge, first-hit termination,
simultaneous damage/hit rejection, crossed ticks, stall/gap/rewind, focus loss,
unsupported keys, held-Control release, bounded scene/pose/death/reset guards,
no-input idle waiting, wrong-process rejection and nonfinite evidence handling.
No X server, Wine process, saved state or runtime key input is used by the tests.
