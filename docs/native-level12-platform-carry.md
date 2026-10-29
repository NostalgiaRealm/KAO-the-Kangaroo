# Level12 moving-platform carry: bounded original-code comparison

This work uses the original executable in isolated Unicorn, not Wine or a live
campaign. The initial comparison established a carry cutoff difference; the
minimal cutoff correction is now applied in source, as described below.

## Original update order

`0046a7b0` calls `004671c0` before saving its prior player position/yaw and
performing the ordinary player update. Near the end it calls `00467550` with
that prior position/yaw. `00467550` refreshes cached support-local position and
heading anchors when the player moves/turns or support changes. `004671c0`
reprojects those anchors through the new support matrix, checks the prior and
current support normal, and applies the new position and yaw only when the
displacement length is within `MovingObjMaxDelta`.

The default is100.0 in `charact/denis.win/anim3.def`; native loader `00461220`
stores it at0056593c. Assembly `00467388..0046739d` compares the length against
that field and branches past the position/yaw writes when it is larger.
For an ordinary moving map object, `00466f50` invokes its pose callback and
copies object matrix+0xb8. Animated model-face support uses a different branch
and is outside this fixture.

The port's `TriangleWorld.move` transforms the previous player
position through inverse(previousMatrix) and currentMatrix, adds the delta to
the requested position and pre-gravity floor query, and then resolves floor and
body collision. `SceneEvents.render` preserves the previous matrix before
composing the new one. For pure translation the formulas can coincide, but the
pre-correction port did not implement the native100-unit cutoff or cached
heading anchor in this path. The cutoff is now applied; cached heading/anchor
ordering is unchanged. No gameplay impact is inferred solely from the other
structural differences.

## Executed fixture

`tools/native/emulate_level12_carry.py` executes original functions00467550,
004671c0,00466f50 and00494e60 (and their original math callees) with x87 PC24
control word007f. It verifies the executable SHA256, the existing native-motion
fixture, and its Level12 scene hash. It loads the retained native sine table.

For each of the11 actual Level12 boats/lifts, it chooses an authored top
triangle and three translation-frame pairs, quarter0→quarter1. Collision
vertices are transformed by original00494e60. The previous pose is used to
create the native local support anchor; then the next pose is supplied and the
original carry function runs. Only the owner pose-update callback is an inert
RET, because the exact prepared pose has already been supplied. Native support
acquisition, motion loading/tangent construction, script clocks, collision
regeneration as a whole, and the full player update are not executed.

`tools/compare_level12_carry.mjs` compares against the current source's actual
`TriangleWorld.move` carry path with floor/body callbacks disabled, and against
its matrix vertex transform. This intentionally isolates arithmetic from
landing, floor snap and collision decisions.

| Check | Result |
| --- | --- |
| Authored translation carry vectors |33/33 match after float32 rounding |
| Raw double carry result |1/33 differs; maximum4.76837158203125e-7 |
| Prior collision vertices |15/33 authored cases differ before rounding; maximum0.000030517578125 |
| Vertices after float32 rounding |All sampled coordinates match |

`NativePlayer` subsequently rounds player positions, so the tiny isolated carry
double difference is not an established persistent player-position defect.
The moving collision vertices are left in double precision by
`setMotionTransforms`, however. The measured vertex residual is real, but this
fixture does not prove a changed floor/body decision and does not justify a
blanket plane/normal rewrite without a separate original-plane comparison.

## Confirmed cutoff mismatch, explicitly synthetic control inputs

Three separate probes hold the same actual support triangle and set a prepared
translation delta of99,100 or101 units. These are control cases, not authored
adjacent Level12 animation frames or an earned traversal.

| Input displacement | Original applied X delta | Pre-correction port applied X delta |
| --- | ---: | ---: |
|99 |99 |99 |
|100 |100 |100 |
|101 |0 |101 |

The cutoff difference is therefore measurable. The original retains the support
owner even when it rejects the101-unit displacement; it does not detach simply
because this test fails. No observed Level12 trajectory is claimed to exceed
the threshold.

## Minimal applied correction

`TriangleWorld.move` now adds carry to the requested position and pre-gravity
floor origin only when the delta length is at most the player's configured
`MovingObjMaxDelta` (default100). Rejected displacement does not explicitly
clear support or skip ordinary floor/contact resolution. Transform rounding,
cached anchors, heading and movement ordering are unchanged. This fixes the
confirmed cutoff case without claiming those wider paths match the original.

`node --test tests/platform-carry-native.test.js` passes3 focused checks:
the native99/100/101 cases (including retained support and floor-origin checks),
the configured cutoff value, and an actual `szalupa_end2` frame44 quarter0→1
case against the original rounded position. No broad suite, build, browser or
Wine test was run at that source-correction stage. The later built-browser
check below supersedes the earlier build/browser validation gap.

## Focused built-browser validation, ooNM-ht5

`tools/validate_built_platform_carry.mjs` ran against the unchanged built
`index-ooNM-ht5.js` (SHA256
`44f935ebfe57028b9200fd15ff3a76f0ca4adc2ec28f5a9beb9c26e0dc832714`) in Chromium
155.0.8059.84. A private ephemeral browser context and preview server on4181
were used; the paused earned campaign on4179 and its inspector/profile were
never accessed. No product source or built artifact was edited.

The script obtained `TriangleWorld` and matrix/vector constructors from the
actual loaded minified scene closure. It did not import working-tree product
modules. The native99/100/101 controls produced99/100/0 respectively, including
matching floor probe positions and retained grounded support. The original
`szalupa_end2` frame44 quarter0→1 case matched all three native position
coordinates after float32 rounding. As before, its raw double Y residual is
4.76837158203125e−7; this is not a new mismatch.

A separate part of the same browser fixture exercised normal player update,
floor acquisition, script animation, transform updates and carrying. Its
test-only Level1 asset response contains the shipped Level12 `szalupa_end2`
meshes, collision part and motion track. It changes the spawn to that boat's
top, removes unrelated scene components/scripts and disables the sea. Original
`vPlay(0,0)`, `vPause(T)`, then `vPause(F):100` script commands start the authored
motion at tick400 after the player has acquired ordinary support. These are
declared test inputs; this is not earned Level12 entry, a route, or a matched
native support-acquisition trace.

The observed built player remained grounded on owner/motion387212 through73
active samples at ticks423–648. The boat moved474.2674856688266 units across
that interval. Local support-anchor span was exactly0 in X/Z and
0.00002288818359375 in Y. Final ordinary pause at tick656 retained the same
support, health100, no fall, no pending component and no unsupported event.
The unchanged bundle hash was checked again after the run.

`evidence/browser/platform-carry-built-oonm-c.json` records the passing checks,
all observations, native-fixture/source hashes and cleanup. Its `.png` shows
the paused controlled fixture; it is not visual-parity evidence. There were no
page/console errors, HTTP failures or unexpected failed requests. Two
`net::ERR_ABORTED` requests for obsolete intro/menu music80/100 remain recorded
and are classified as ordinary scene-replacement cancellations. Gameplay
asset failures are not suppressed. The browser and4181 server both closed.

Two preceding harness failures are preserved, not counted as product failures:
`platform-carry-built-oonm-a.json` rejected the built relative script URL
(`./assets/...`) before startup; the URL assertion now resolves it normally.
`platform-carry-built-oonm-b.json` passed the built arithmetic controls but
clicked Pause during the native startup/enter interval, when pause was not
admitted, then timed out waiting for Continue. The passing run waits for
ordinary startup completion and confirms paused mode before continuing.
No broad suite, Wine run or campaign traversal was performed.

## Evidence and next comparison

- `evidence/native/level12-platform-carry-bounded.json`:33 authored and3 cutoff cases.
- `evidence/native/level12-platform-carry-bounded-comparison.json`:current-source comparisons, hashes and every input/output.
- `evidence/native/level12-platform-carry.asm`:original carry disassembly.
- `evidence/native/level12-platform-carry-provenance.json`:tool/evidence hashes.
- `evidence/native/level12-platform-carry-applied-provenance.json`:applied source/test hashes and focused check boundary.
- Earlier33-case `level12-platform-carry.json` and its comparison are retained.

The next live comparison should observe one normally reached Level12 platform
contact, including support-owner/face changes, local anchors005669f4/8/fc,
heading anchors005660c4/c8/cc, prior support-normal0056699c, transform and actual
player pose over time. Only a shared native32 lease and an ordinarily reached
native start permit that run. This source fixture does not supply a route or
authorize injected native position/state.
