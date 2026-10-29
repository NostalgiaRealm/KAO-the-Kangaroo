# Ordinary patrol query admission and initial blocked timer

The retained Boss1 AV startup positions differ before the first anvil cycle.
This audit isolates two source rules omitted by the port at the time of the
audit. It does not infer a whole-fight correction from the AV alone.

`tools/native/emulate_enemy_patrol_admission.py` executes readonly original
code under gameplay FPCW007f, after the existing027f trig initializer. The
original EXE SHA is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Results and the returned log are
`evidence/native/enemy-patrol-admission-emulated.json` and `.log`.

## Reset and caller boundary

The real `0040e5f0` reset is exercised with1,2,5 actors. Model/path-pose and
secondary initialization leaves are controlled, and its initial `0040b420`
calls are observed instead of executing the whole AI. All eight observed
actor boundaries have path direction1 and blocked timer2, replacing deliberately
seeded values−1 and77. These are canonical actor offsets`+21c` and`+220`;
canonical actor0 starts at`00513c40`, while its XYZ starts eight bytes later.
The reset's pointer at`00513c58` is canonical actor+18, so its short-pair write
at pointer index`104` is the DWORD at actor+220.

Reset does not itself replace the artificial stored-subtick99 before the
controlled initial-dispatch boundary. Separately executing the actual
`0040b420` prefix proves that its argument3 is stored at actor+224 for all
four values0–3, before the motion-count call `0043c500`. The fixture stops
at that leaf; it does not claim a complete actor update. The same prefix
increments the ordinary frame only for argument0, as recorded in the output.

## Original patrol behavior

The full `004099c0` and its actual spline routines execute on the authored
Boss1 path, native Z convention, initial yaw−112, gravity1 and walk speed1.8.
Only `00409840` is intercepted to supply a declared collision return0/1/2;
its exact point,8-unit extents and gravity argument are captured.

| At entry to the final query branch | Source result |
| --- | --- |
| Blocked timer nonzero | Decrement once; skip query even when it becomes0 |
| Timer0, stored subtick1/2/3 | Skip query |
| Timer0, subtick0, collisions disabled | Skip query |
| Timer0, subtick0, collisions enabled | Call `00409840` |
| Query returns0 | Continue movement and yaw commit |
| Query returns1 or2 | Set timer300, negate path direction and return |

The blocked-query return leaves actor XYZ, yawDegrees and yawIndex unchanged.
Path advancement has already occurred, so pathFraction can change. For the
authored input, a blocked query keeps yaw−112/index0 and pathFraction becomes
0.0149999987334. An allowed movement stores yaw−114/index5597. The port's
then-current early assignment to `a.yawDegrees` before querying is therefore
a separate concrete mismatch at the same branch, not a rounding tolerance.

The fixture has44 independent cases: blocked timers0/1/2 × subticks0–3 ×
query returns0/1/2, plus disabled-collision and state3 boundaries. State3
forces speed0 but does not remove an otherwise-admitted query. No proposed
optimization suppresses that original branch.

Two declared six-call sequences additionally compare initial timer2 versus0,
using subticks`[0,0,1,2,3,0]` and a constant query result2. With timer2, the
first two calls consume2→1→0 without querying; the following nonzero subticks
also skip it, and the last0 queries. With timer0, the first call reverses
immediately and sets300. These sequences demonstrate the timer/cadence effect;
they are not a native startup trace. They do not execute the floor tail or
change query results when the actor reaches the floor.

All eight reset boundaries, four caller-prefix cases,44 patrol cases and12
sequence calls passed their original-output assertions. No Wine, GPU,
browser, physical input, broad tests or product edit was performed here.

## Integration boundary and limits

A narrow source correction should initialize blocked timer2, use the current
actor-update subtick to admit patrol collision queries, and commit yaw only
after an admitted query permits movement. The timer still decrements on every
patrol call, independent of subtick. Preserve the existing path advancement
before the blocked return. Initial dispatch must retain its explicit subtick0.

This evidence does not revalidate `00409840` geometry or prove that the
specific authored high starting Y causes a real query result2. It establishes
why such an early result must not be asked during the first two patrol calls.
Matching actual startup/AV positions requires a separately declared full
initialized-scene comparison. Existing collision-free patrol fixtures and
earlier sampled Boss1 comparisons remain unchanged.

`evidence/native/enemy-patrol-admission-manifest.json` hashes this tool,
helpers, source endpoints, authored inputs, report/log and note. Product
integration and any focused regression results are owned by the parent task
and are not included in the native execution counts above.

## Initialized Boss1 startup comparison

The separate `tools/compare_boss01_patrol_entry.mjs` comparison constructs the
actual authored Boss1 scene, object scripts, collision geometry and AI, then
holds the player at the authored spawn. It does not seed the boss from the
captured actor state. Its pre-fix result at next-tick125 reproduces the retained
C4 browser boss XYZ exactly. This links the isolated admission correction to
the earlier startup divergence without fitting the actor position.

The comparison must distinguish the sample phase. Native world tick145 has
player gravityTicks146: update145 has already completed. The port's next-tick146
is therefore the explicit corresponding completed-update sample, rather than
its next-tick145. Both raw comparisons remain in
`evidence/native/boss01-patrol-entry-comparison.json` and the retained-data-only
`boss01-patrol-entry-phase-analysis.json`; no simulation was rerun for that
phase analysis. At numeric next-tick145 the corrected boss XYZ residual is
0.9000509872 units, with clock24 versus native25. At next-tick146 it is
0.00005501635 units, with exact yawIndex, state, frame, clock, pathIndex and
pathFraction. The anvil XYZ is exact, and its clock also matches at that phase.

The remaining boss coordinate differences, port minus native in prepared XYZ,
are `[0.0000457763671875,0,-0.000030517578125]`: three float32 ULPs in X and one
in Z at these magnitudes. Stored yawDegrees differs by
−0.000213623046875 degrees (14 ULPs), while its integer yawIndex is identical.
These are consistent with accumulated arithmetic precision differences, but
the retained endpoint does not identify the first differing operation.
`004099c0` uses continuous x87 `fpatan`, `fsin` and `fcos`, not the integer-angle
sine table. The port uses `Math.atan2`/`Math.sin`/`Math.cos` with selected PC24
rounding boundaries. Transcendental precision, angle conversion and adjacent
rounding are therefore plausible candidates; this is an explanation to test,
not an established specific defect. The earlier2,048 independently seeded
patrol comparisons remain exact and are not replaced by this cumulative case.
No additional product arithmetic correction follows from this small residual.

This is a static-player initialized-scene component comparison. It excludes
player physics/control, full camera/audio/particle simulation and process-wide
history, and does not establish whole-fight, AV or campaign parity. Parent-owned
focused integration and production findings are recorded separately in
`docs/enemy-patrol-admission-port.md`; this appendix adds no native execution
or runtime validation count.

The original note bytes are preserved at
`evidence/native/enemy-patrol-admission-original-doc.md` with the original
manifest hash. `enemy-patrol-admission-startup-manifest.json` records this
appendix and the retained comparison inputs without changing earlier evidence.
