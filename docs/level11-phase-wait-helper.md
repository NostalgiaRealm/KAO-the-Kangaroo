# Detached Level11 phase helper

```sh
node tools/plan_level11_phase_wait.mjs ACTUAL_TAG SOURCE_OWNER TARGET_OWNER ROUTE_FILE BASE_SECTION [STATIC_TARGET_Y]
```

Example after an actual pal10 edge pause:

```sh
node tools/plan_level11_phase_wait.mjs pal10-edge 343386 341552 \
  tools/routes/level11-second-water-braking-candidates.json \
  second-water-pal10-to-pal11-jump60
```

Use the actual captured tag. The default retained prefix is
`level11-course2-latest`; override it with `KAO_LEVEL11_RUN_STEM` only for a
different existing run. Owner IDs or `pal10` names are accepted. Static
source height comes from the grounded player. A static target requires its
numeric owner ID and explicit final floor-Y argument; for example the first
island is owner69930, Y=-355.404724.

The helper checks the paused D7 snapshot, matching tick and actual supporting
owner, then verifies archived `object-motion.js` against the D7 validation
index. It samples restored `OriginalMotion` clocks without runtime access.
It creates fresh route/evidence files and prints the recommended section,
wait, geometric gap and required landing owner. Existing output is preserved
and a repeated identity is rejected.

Selection is a conservative **geometry screen**, not jump validation. It
assumes40 ticks to takeoff and140 to arrival, consistent with one prior
modeled running jump but sensitive to actual turning, phase and feedback.
Moving-to-moving gaps above210 units seek at least70 units of descent;
shorter gaps seek50. Static-bank landings seek no more than20 units of rise.
Bank-to-moving gaps above210 seek40 units of descent. The first qualifying
20-tick wait within640 ticks is selected, with alternatives40/80 ticks later.
These thresholds are planning heuristics, not recovered native gameplay
rules. The result must pass the existing exact-state detached player model
and finish grounded on the stated owner before live execution.

The helper never connects to the browser, sends inputs, advances a live
clock or writes game state. Any intervening control or world load makes its
waits stale. It only supports the verified D7 source used by this live run;
newer product motion arithmetic is not mixed into the forecast.

Initial focused check on actual `pal9-edge` tick27822 selected60 ticks,
screened descent60.48 units, gap199.71, target owner343386. This is preserved
in `evidence/native/level11-rest/phase-pal9-edge-pal9-pal10.json`; it is not a
separate player traversal result.
