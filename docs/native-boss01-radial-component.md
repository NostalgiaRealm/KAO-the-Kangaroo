# Boss1 radial32: bounded component comparison

The fresh native first-hit capture supports a precise post-stun component
comparison, but does not establish the preceding anvil/boss collision time.
No product correction follows from the uncertain crossing result.

`tools/compare_boss01_radial32.mjs` imports the immutable
`index-C4EJp4cE.js` source archive and verifies every archived `src/` hash before
execution. It loads and verifies the five matching archived assets: Boss1
scene, anvil and boss models, and both enemy definitions. The resulting report
contains the source, asset, tool and raw-trace hashes. The older119-observation
`compare_native_bosses.mjs` tool and `boss1-comparison.json` remain unchanged.

## Capture and method

The input is `boss01-radial32-20261024.samples.jsonl`, with1511 raw rows:
1504 stable reads,7 crossed-tick reads and212 distinct stable world ticks
from145 through1024. The maximum observation gap is5 ticks. Both actors have
constant clock/world-tick offsets modulo1024 across every stable row, and no
stable same-tick actor byte records differ. The replay uses the last stable
read per tick and **no time-window fitting**. Equal sampled ticks still do not
make the separate player, camera, global and actor reads atomic.

Two bounded segments use each of two external-pose treatments:

1. **Armed anvil633→1024.** Seed the recorded actor fields, including raw
   actor-record values needed by the runtime. Execute the normal enemy
   animation/state and anvil post-update. Supply player/camera poses and boss
   movement/heading from recorded operands. The anvil is actor0, so its query
   sees actor1's preceding-update position before actor1 movement. Boss XYZ in
   this variant is an external input, not a predicted result.
2. **Post-stun812→1024.** Seed the first observed vulnerable state and advance
   both actors normally. Only player/camera poses are external; neither actor
   position, state nor animation is replaced after seeding.

The `linear` treatment linearly interpolates recorded positions/headings
between observations. The `held` treatment retains the preceding observed
values. These are sensitivity checks, not measurements of intermediate
positions. Both use the observed flat arena floor. No player controls,
camera dynamics, scene geometry, particle rendering or sound are replayed.

**The punch at1024 is explicitly supplied to `NativeBosses.attack`.** It is
the first observed accepted-hit boundary, consistent with the recorded boss
animation frame1 after the same global-quarter update. Its exact input/window
timing is not independently predicted. The report retains the pre-injection
snapshot and whether the actual port geometry/state check accepts the call;
it does not force acceptance or overwrite the hit count.

## Results

| Segment / external poses | Observations after seed | Result |
|---|---:|---|
| Armed / linear |94|Anvil exact through807; predicted stun811, with later anvil position error up to20.49634 units. Supplied punch accepted.|
| Armed / held |94|Anvil exact through807; no stun, ordinary ground impact822, supplied punch rejected and later contact reduces health.|
| Post-stun / linear |51|All compared discrete fields and scalar velocities/blends match; boss XYZ exact, anvil maximum XYZ residual0.00000095367431640625. Supplied punch accepted.|
| Post-stun / held |51|Same post-stun result and residual.|

The42 observations from637 through807 match the anvil's position and compared
animation/state/counter fields exactly in both armed variants. This confirms
the seeded wait and free-fall portion, not initial arming admission.

The post-stun segment covers212 simulated ticks. Compared fields include
motion/source motion, frame/source frame, animation slots, blend duration and
progress, actor clocks, state, flags, alpha, attack power, cooldowns, anvil
wait/fade, velocity/push and direction. Shared health, contact counter, hit
count and anvil lock also agree at every sampled point. The small anvil
position residual is retained; this is not bit-identical position arithmetic.
Before the supplied punch, the boss remains in vulnerable state65/slot3.
The supplied call is accepted and produces the observed slot4/frame1 and one
accepted hit. This validates that component response, not an independently
generated attack opportunity.

## Why the earlier crossing remains unresolved

The native trace first **observes** the stun at812. Its anvil fade797, with
the source assignment800 and subsequent decrement, is consistent with the
collision at809. That809 time is an inference from the state/counter, not a
sample or instruction timestamp. The last preceding observation is807.

There are no recorded808–811 operands. In particular:

- The boss moves from native XZ`[-97.1834716796875,84.923583984375]` at807 to
  `[-95.97079467773438,84.62039947509766]` at812, then is stationary. The exact
  boss position presented to actor0's collision test after actor1's808 update
  is not observed. Linear motion across all five ticks and held motion are
  materially different at this narrow crossing.
- Player XYZ is identical at both endpoints, but the camera's smoothed XYZ
  changes from`[-250.02874755859375,-150.08966064453125,179.88623046875]` to
  `[-249.40350341796875,-150.08966064453125,179.10162353515625]`. Its unobserved
  value at the collision feeds the bounce direction.
- The capture supplies actor motion/frame snapshots and complete actor bytes,
  not the exact bounds-query operands, predicate result, or per-call timing
  inside those missing ticks. The replay uses global substep`tick&3` and source
  actor order; it does not reconstruct those missing observations by fitting.

The linear result's811 collision falls inside the observation gap but differs
from the counter-derived809. The held result misses the collision entirely.
This sensitivity prevents identifying either the crossing residual or its
later bounce drift as a proven product defect. Both failed armed variants and
all raw differences remain in the report. No additional pose treatment or
runtime attempt was performed.

## Artifacts

- `tools/compare_boss01_radial32.mjs`
- `evidence/native/boss01-radial32-component-comparison.json` and `.log`
- `evidence/native/boss01-radial32-component-manifest.json`

One coordinated, subsecond CPU command ran the four declared variants. No
test suite, browser, Wine process, save, earned state or product source changed.
The successful native first cycle and its separate AV recording retain their
own scope in `native-boss01-radial-session32.md` and
`native-boss01-radial32-av.md`; this comparison adds no full-fight, input,
controller or audiovisual parity claim.
