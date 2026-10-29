# Player push and impact sound producers

The original controller has two producers that were absent from the browser
runtime at the start of this audit: `engine/push` and `engine/impact`.
`00461220` loads them into globals `00578db4` and `00565d40`. This document
establishes their producer boundaries; it is not a playback or full-level
parity result.

## Evidence and scope

`tools/native/emulate_player_action_audio.py` executes the complete original
`0046a7b0` dispatcher for64 controlled cases /66 updates, plus12 reset/archive
endpoints. The result and returned log are:

- `evidence/native/player-action-audio-emulated.json`
- `evidence/native/player-action-audio-emulated.log`

The executable SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Original trig initialization runs under FPCW027f, then the original controller
and emitter arithmetic run under the measured gameplay FPCW007f.

Original `00466de0` performs its real test-only rollback and final push commit.
A controlled object transform callback translates a specified box, and the
world-overlap result is controlled. Floor, root movement, body collision,
input/control, graph/ledge and presentation leaves are bounded substitutes.
Body acquisition installs an accepted owner and its reference fields; the
geometric admission predicate is not revalidated here. The sound methods
`0049e620`, `0049ea50`, `0049e950`, `0049f750` and `0049e9d0` execute unchanged.
Only their journal/log observers are intercepted. No physical sound buffer,
device callback, audio mix or audible output is exercised.

The JSON schema has `cases[].native.before` and `steps[]`, each with ordered
`trace` records and the final native emitter/state fields. The separate
`resetArchiveBoundaries[]` records the real26-byte archive cursor and payload.
Sample IDs11/12 are controlled stand-ins for the two loaded samples. Assertions
check observed native branches and order, not a second implementation of the
browser producer. Syntax and this focused capture passed; no broad tests ran.

The earlier `player-action-audio-prototype.json/.log` are retained and marked
superseded: its supposed archive-save used inert mode0, and its controlled new
push owner initially lacked accepted-acquisition reference fields. Neither
prototype endpoint is cited as proof. The final fixture uses real mode2 writes
and the proper accepted-owner reference fields.

## Push: every enabled player dispatch, before body acquisition

The original order is:

1. `0045f4b0` floor/gravity, unless death mode skips it;
2. `004689f0` water and `00468e00` vehicle/sliding displacement;
3. three `004603e0` region passes;
4. `00466de0(previousPosition,1)` test-only push attempt;
5. push sound decision at `0046ac05..0046acd6`;
6. `00469380` vehicle obstacle pass, then eligible `00423820` body collision;
7. local-wrap input/control/graph work;
8. `00466de0(previousPosition,0)` final commit when the stored blocked result
   is zero, then the remaining player tail.

| Existing push owner / probe | Blend frames | Live counter | Sound action |
| --- | --- | --- | --- |
| Absent, disabled owner cleared by probe, or blocked | Any | Nonzero | Stop existing handle |
| Absent or blocked | Any | Zero | None |
| Present and unblocked | Nonzero | Either | Leave the existing emitter unchanged |
| Present and unblocked | Zero | Zero | Create positional push emitter |
| Present and unblocked | Zero | Nonzero | Update its position and radii |

The blend global is `00566b70`, not sliding mode. The live counter is
`00578db0`, and the handle is `004daae0`. Creation passes the counter's address,
so the original emitter allocator sets it to1; stop clears it to0. Source
creation/update both use near256, far1024, journal argument1. The shared push
sample is a loop. The update's fifth argument is present in assembly (pushed
before the center arithmetic), although the generated pseudocode omits it at
this call site.

Position is the midpoint of the current owner min/max box at offsets
`+04..+18`, with PC24 addition then multiplication by0.5. It is read after the
test-only attempt has restored the old box, before the actual commit. In the
fixture, the owner starts with X90..110, the test temporarily moves it to
X94..114 then restores it, and the emitter is created at `[100,210,300]`.
The later commit leaves X94..114. Using post-commit bounds would move this
sound center four units too soon.

An owner acquired during body collision has no push sound in that update.
The next update creates at its old center `[700,810,900]`. Conversely, input
release is processed after this tick's sound decision: the source may create
or update the loop, clear the push owner on that same wrap, then stop the
emitter on the following player update. A live loop also remains unchanged
during blending unless the absent/blocked rule takes precedence.

There is no health, attachment or death-mode guard around this producer.
Controlled retained-owner cases still emit with health0, death mode2 and an
attached vehicle. Those are dispatcher branch facts, not claims that ordinary
play naturally retains a push owner in every such state. Disabled hero returns
before all this work. The model-loaded flag does not independently guard the
whole update; its artificial unloaded case is only a boundary observation.

## Impact: target-animation attribute transition on the local wrap

The loader `00461220` ORs attribute bit4 for `NoGndXAnims`; the shipped
`decoded/charact/denis.win/anim3.def` lists only `jmp4`.

At the local wrap, `0046a7b0` first increments `00566898` if the current target
has bit4, or clears it otherwise. After input and mode selection,
`004681e0` runs. Only then does `0046b35b..0046b373` capture the old **target**
bit. It performs the eligible death graph, sliding frame advance, ordinary
ledge/graph, or attached-mode branch. At `0046b431`, a captured set bit and
new target clear bit create the impact sound. Source animation alone is not
tested.

This is not a grounded/landing event. The controlled original
`jmp4→fly` transition emits just as `jmp4→stop` does. A ledge transition or
death graph can also emit. An attached vehicle's control helper clearing
`jmp4` before the old bit is captured does **not** emit. Sliding modes1/3 only
advance frames in the tested branch; mode2 skips the ordinary graph. A
non-wrap update does not enter this impact predicate at all.

The emitter is positional at the current player XYZ, near512, far1024,
counter pointer0, journal argument1. Immediately afterward, `0049f750`
sets volume with journal argument1. The counter at that boundary is already
updated for the current wrap; tests named `impact-natural-N-*` seed the
pre-wrap counter, so their observed value is normally N+1. A body collision
failure first clears it, after which the wrap increments it to1.

| Counter at impact boundary | Native volume | Float bits |
| --- | --- | --- |
| 0 | 0 | `00000000` |
| 1 | 0.10000000149011612 | `3dcccccd` |
| 9 | 0.9000000357627869 | `3f666667` |
| 10 | 1 | `3f800000` |
| 16 | 1 | `3f800000` |

Below10, the operation is PC24 `float(counter) * float(0.1)` using source
constant `004c7824` =0.10000000149011612; a double `counter/10` rounded only
at the end differs at9. At10 and above, the source directly assigns1.
The zero-volume case still allocates an emitter; the sound system handles its
subsequent admission. No new producer-side silence optimization is inferred.

## Reset and archive lifetime

Real `00460600` stops a live push emitter inside the enabled/model-loaded
reset branch. It clears the push owner but leaves the numeric handle untouched.
The fixture reserves slot0, so the push handle is1 before and after reset;
the live counter and active emitter disappear, proving this is not a handle
being reset to zero. Disabled or unloaded reset branches leave the loop and
pointer alone. These are original boundary semantics, not proposed new user
flows.

Real `0046d2f0` mode2 writes26 bytes and leaves the live push emitter untouched.
Mode1 reads the archive and calls the real player reset, which stops the
current push emitter under its normal guard. The archive contains no push
handle, live counter or emitter record. `0041bc60` invokes this player archive
endpoint in the world archive sequence. Full reset `00443340` clears sounds
with `0049e9d0` before calling `00460600`; the fixture executes that endpoint
pair and observes the counter already zero, so no redundant stop is issued.
The full world archive/reset functions themselves are source-inspected, not
executed wholesale by this fixture.

For component replay, the browser helper retains its local handle state
alongside the existing sound-runtime snapshot. That is a replay
facility, not a newly discovered native save field. Native checkpoint/bonus
load must retain the source reset behavior instead of restoring a saved loop.

## Integration contract and remaining validation

The push probe/audio boundary must run once, after floor/water/displacement
and before vehicle obstacles/body acquisition, on ordinary, dead and vehicle
paths. At audit time, the existing production `contacts.beforeMove(to)` call
was at the wrapper's start, before `TriangleWorld.move` performs its floor
stage. Merely attaching sound there preserves pre-body ordering but remains
too early relative to floor and sliding displacement. Likewise a vehicle
`afterMovement` fallback is after its combined displacement/obstacle method,
later than the original producer. This should be resolved by a narrow hook at
the established source boundary, without an extra push commit.

Capture impact's old target flag after vehicle/sliding controls and compare
after the eligible graph/ledge branch, before the refreshed control cache.
Do not infer it from `grounded`, `land` events, source motion, or a control
change made before the capture. Stop the live push handle in real reset;
preserve numeric handle lifetime separately from managed-emitter liveness.

Prepared source audio is mono16-bit PCM at22050Hz: push79134 samples with a
loop, impact2722 samples without a loop. These are asset rates, not an output
device cap. The fixture does not change or validate the browser/device output
rate. Audible/browser validation remains separate work.

## Bounded JavaScript comparison

`tools/compare_player_action_audio.mjs` replays the64 original case inputs,
including both two-update traces, through `NativePlayerActionAudio`, real
`NativePushables` rollback/commit, and `NativeSoundEvents` attached to
`NativeSoundRuntime`. Both native and reflected Z conventions are checked.
All132 update comparisons match exactly: ordered creation/position/stop/volume
calls, float32 positions and volume bits, retained handles, active emitter
slots, radii and metadata. The real audio clock and physical allocation are
not advanced. Input/control/graph/ledge leaves remain the same controlled
substitutes as in the original fixture; this is not an independent comparison
of the complete browser player dispatcher. Native output predicates never
drive the replay.

All12 source reset/archive endpoints remain in the report. The eight loaded
endpoints use real `NativePlayer.reset` and the native player archive helper,
in both Z conventions: all16 audio-state comparisons match. The four
model-unloaded endpoints are explicitly source-only, because production
`NativePlayer` construction requires a model. They are not silently counted
as browser matches. Journal parameters and raw counter-pointer ABI remain
original evidence; managed-emitter liveness is their browser representation.

Results are saved in `evidence/native/player-action-audio-comparison.json`
and `.log`. Four focused checks in `tests/player-action-audio-native.test.js`
pass, with the returned output retained as
`evidence/native/player-action-audio-native-tests.log`. No broad suite or
browser session was run for this comparison.

The subsequent integration review also confirmed an existing push-commit
ordering discrepancy: `contacts.afterMove` committed within the body wrapper,
before quarter input could release the owner. In the original
`push-input-release-next-tick` case at tick100, X90..110 remains unchanged
after release, whereas an early commit would retain X94..114. The source
final commit follows leave interpolation and glove-flight follow-up, and runs on all common
player paths when the stored blocked flag is zero. This finding is separate
from the exact producer comparison above; the production correction and its
focused integration checks belong to the main integration batch.

Final read-only integration review: `contacts.afterMove()` now only restores
the temporary owner flags. `NativePlayer.commitPush()` runs after
`leave.afterMovement()` in ordinary, dead and vehicle branches, so quarter
input/graph can clear ownership before any final translation. This resolves
the release-case discrepancy above. The comparison helper and metadata did
not change; its132 comparisons were not rerun merely for this review. The
parent integration batch owns the focused call-site regression and build.

Trace-label correction: the retained native fixture names its controlled
`00466300` leaf `blink`, but that function is glove-flight follow-up, not eye
blink. The original final push commit follows this glove leaf; eye blink
advancement is earlier inside the quarter block. The leaf was controlled in
the fixture, so the label does not alter its observed audio or push results.

Reproduction (read-only original, output inside the project):

```sh
nice -n 10 re-python tools/native/emulate_player_action_audio.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
```
