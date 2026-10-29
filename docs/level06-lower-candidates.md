# Level6 lower bend and pool: bounded CPU candidates

These continue the isolated grate reconstruction in [level06-corridor-candidates.md](level06-corridor-candidates.md). They do not resume or mutate a live game. All original level programs and the current enemy/collision/particle implementations run, including shark enable/disable timers. Historical script queues, enemy AI state, full camera state and RNG remain reconstructed rather than restored. Audio, camera-derived particle visibility, production leave/transition handling and campaign commits are outside the simulation.

`tools/plan_level06_corridor.mjs public/assets poolpunch 0 4 1` reproduces a complete candidate with the chosen planning RNG seed1 and four-tick steering observations. The final argument is an explicit test seed, not the original or observed process seed. Each report retains source hashes and the seed. The tool stops before the player update when the original script first emits the scene request, so subsequent leave animation, mask, loading and campaign updates are not simulated.

## Ordinary input route

After the corridor's60-tick settle near `[-508,1754,-3807]`, `tools/routes/level06-lower-candidate.json` holds punch to `[-600,-4000]` and `[-680,-4240]`, then walks through `[-720,-4490]`, `[-750,-4600]`, `[-845,-4720]`, `[-960,-4780]`, `[-960,-4900]`, `[-900,-5000]`, `[-725,-5200]`, `[-550,-5440]`, `[-400,-5700]`, `[-300,-6000]`. It releases controls and settles60 ticks at the pool entrance. The punch input avoids the observed `FOKA5000` contact in the initial four-tick candidate; this is not a universal enemy-timing guarantee.

`tools/routes/level06-pool-candidate.json` holds punch while walking to `[-300,-6400]`, then walks through `[-100,-6500]`, `[150,-6600]`, `[150,-6750]`, `[150,-7000]`, `[150,-7250]`. It holds jump for the final leg to `[500,-7420]`. The original end-zone test uses hero Y+64. Its five-script-frame delay eventually emits `vNext("kry.21")`; the planner observes that request and stops. It does not unlock or save anything.

## Observed planning outcomes

| Steering cadence | Chosen seed | First exit request tick | Health at request | Damage observed |
| --- | --- | --- | --- | --- |
|4 ticks|1|10384|100|None|
|8 ticks|2|10804|60|Two20-point `ESKIMOS500` contacts near Z−5103/−5230|
|4 ticks|3|10384|100|None|

The three reports are `evidence/browser/level06-corridor-candidates-poolpunch-0-stand-requeststop-cadence{4,8}-seed{1,2,3}.json` with the combinations shown above. Each request targets `kry.21`. The three runs have no shark contact, but they sample only these reconstructed timings. They do not establish immunity across arbitrary shark phases, browser latency or actual historical state.

The lower-only four-tick candidate `level06-corridor-candidates-lowerpunch-0-stand-cadence4.json` reaches `[-303.3947,1712,-5988.0566]` with100 health at tick8887. A later extra-punch variant around Z−5000..−5440 does not improve the lowest-health outcome: its seed2/eight-tick trial still reaches the request with60 health, from one `ESKIMOS500` and one `ESKIMOS2` hit. It is retained as a comparison, not substituted into the recommended shorter route.

Earlier pool reports without `requeststop` continued hypothetical movement after the request because they did not model production acceptance. Their post-request poses are not production predictions; the request-stop reports above supersede them for exit-boundary claims. Static final-pool geometry work by the reference agent has separate scope and evidence. Actual traversal, transition and saved progression must be recorded in the earned route journal.
