# Flying boss floor queries

The original `0041ea20` knockdown copies the boss position, changes state to
`0x27`, and calls `00444d60` with object mask1 and zero height offset. It ignores
the query's return value and sets the fall endpoint to the resulting Y plus8.
Consequently, a valid miss still begins the fall state, with current bossY+8.
The old browser branch incorrectly cancelled this transition on a miss.

The electrical endpoint tail of `0041f6c0` also ignores mask0 floor-query
failures. A newly allocated beam consumes two `00474d60(128)` random floats,
setting endpoint X/Z to boss X/Z plus64 minus those draws. On each subsequent
update, endpoint X/Z stay in the live descriptor while endpointY is reset to
the boss's current Y. At horizontal hero distance at most64, all endpoint
coordinates become the hero position. Otherwise the original probes the
endpoint, retaining its Y if no floor is found. The browser now preserves this
endpoint between updates and includes it in deterministic replay snapshots.

`NativeBossEffectEmitters.rainRecord` already follows the separate rain query's
ignored-return behavior: unchanged bossY on a miss, initial mask1 and update
mask0. Its existing original-execution fixture covers this path.

`re-python tools/native/emulate_flying_boss_floor.py <original kao.exe>` writes
`evidence/native/flying-boss-floor-emulated.json`. Nine full knockdown-function
cases capture transition writes with the crossing predicate controlled true.
Ninety-six original beam-tail executions cover initial/existing descriptors,
four seeds, near/boundary/far hero positions, and found/missed floors. The beam
fixture starts at `0041fb9f` with explicit post-movement inputs; it does not
validate the preceding dive movement. Both native coordinate signs are tested
against the unchanged x86 outputs. Runtime precision is the measured PC24
control word `007f`, and the original initialized sine table is reused.

An absent geometry callback still reports a missing adapter. A provided
callback returning no floor is an ordinary supported world-query result.
