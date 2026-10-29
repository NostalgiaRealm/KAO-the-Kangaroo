# Boss1 radial32: one normal-actor crossing case

A five-tick replay from native tick807 predicts the counter-inferred stun at809
without supplying or replacing boss movement. The boss's predicted position
matches the native812 endpoint exactly. This narrows the earlier crossing
uncertainty; it adds no full player-control, camera, AV or fight comparison.
No product code changed.

## Declared case and available operands

`tools/compare_boss01_radial32_crossing.mjs` verifies and imports the immutable
C4 product source and assets. It reads the same successful native32 capture as
`native-boss01-radial-component.md`, selects its last stable807 and812 rows, and
executes exactly ticks808–812. The previous four captured-pose variants, raw
failures, reports and tool remain unchanged.

The807 boss is in chase state2, slot1, speed2.5, with no pending animation.
Its raw record supplies the remaining scale, avoidance, chase-block, path and
lifecycle fields. Anvil wait−27/velocity9 and shared hit/lock/RNG counters are
recorded. Player XYZ is unchanged in the available799/803/807/812 samples;
807 also records that same prior-quarter position, stationary=true and zero
forward/strafe/turn displacement. The replay holds this observed pose and yaw
constant. It seeds enemy-history previous-player XYZ from that same position;
native global513bd4/d8/dc was not directly sampled, so this remains a declared
history assumption supported by the surrounding observations.

Only the camera is interpolated between its807 and812 measured endpoints.
There is no alternate pose treatment, fitting, actor movement replacement,
observed punch injection, control simulation or additional runtime attempt.
Both actor updates, including normal boss chase, contact, animation, anvil
collision and post-update logic, execute in native actor order.

The Boss1 scene contains52 static map collision parts, no moving/pushable
collision parts and an empty running script. Its initial script only starts
proxy animations and sets the Windows DSP no-op. Static floor, visibility-ray
and chase-obstacle callbacks use the archived production geometry adapters.
All queried broadphase footprints are disjoint in XZ from all32 proxies'
transformed authored model bounds; that check is retained in the report.
Current animated proxy poses are therefore not invented or advanced. This is
an authored-bounds exclusion, not a capture of their native posed vertices.

## Result

The first808 actor update produces this native-coordinate boss position:

`[-95.97079467773438, -350.0894775390625, 84.62039947509766]`

It exactly matches the later812 native position. Actor0/anvil at809 then sees
that preceding boss position, before actor1's next movement opportunity, and
sets vulnerable state65. The normal boss branch consequently holds position.
The single predicted stun is809. Native first **observation** remains812;
809 is still the native counter inference from fade797, rather than a captured
instruction timestamp.

At812:

- All selected animation/state/cooldown/clock/flag/alpha and scalar fields match.
  The report explicitly lists its comparison fields; this is not an assertion
  that all bytes of each native actor record match.
- Boss XYZ is exact, with yaw104.03680419921875/index2367 retained.
- Shared health100, contact counter0, hits0, lock=true and enemy RNG903392861 match.
- Anvil XYZ differs by0.0005042908590594709 units in Euclidean distance.
  Its largest direction-component difference is0.00006669759750366211.
- No pending gameplay adapter or geometry operand is reported.

The six geometry callbacks are three clear chase rays and one unblocked chase
query at808, followed by the two ordinary floor queries at808 and812; both floor
heights are−350.0894775390625. All query operands/results and each tick's actor
snapshot are preserved, including the anvil collision inputs before the call.

The small post-bounce residual is retained. The actual camera value at809 was
not observed, and this case uses linear interpolation; it does not establish a
camera or bounce-arithmetic defect. No product correction or tolerance change
follows from this result.

## Relation to the earlier sensitivity report

The earlier633-start cases controlled boss movement from sampled poses. Linear
motion spread the last observed movement across the whole807–812 gap and
predicted811; held motion missed the narrow crossing. This new case instead
executes the chase update once at808 from its captured state and lets the809
stun prevent subsequent movement. It explains why those two externally supplied
boss-pose treatments were not adequate to determine this collision time.

This is a local component result with non-atomic sampled endpoints and a
maximum five-tick native observation gap. It does not extend the exact segment
back to initial arming, recover unobserved player inputs or camera dynamics,
predict the punch at1024, or validate the external controller and AV playback.
The prior failed variants remain valid sensitivity evidence, not discarded
failures or proven product defects.

## Evidence

- `tools/compare_boss01_radial32_crossing.mjs`
- `evidence/native/boss01-radial32-crossing-comparison.json`
- `evidence/native/boss01-radial32-crossing-comparison.log`
- `evidence/native/boss01-radial32-crossing-manifest.json`

One coordinated subsecond comparison ran. Only this tool's syntax check and
single declared component case were executed; no suite, product build, browser,
Wine process, save or earned state changed. The manifest also hashes the earlier
comparison/report so their preservation is independently checkable.
