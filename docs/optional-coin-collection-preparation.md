# Optional coin collection preparation

This is a source budget for the genuine Boss1 completion save, not a played
collection route. Current and Slot7 contain1,244 native bytes with SHA256
`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`.
The active Level08 pickups are uncommitted and are excluded.

| Stage | Committed main + bonus | EXTRA target | Still needed | Uncollected fixed bonus value | Main value needed if all fixed bonus coins are obtained |
|---|---:|---:|---:|---:|---:|
|level.01|50 + 0|100|50|30|20|
|level.02|43 + 0|60|17|50|0|
|level.03|28 + 0|70|42|50|0|
|level.04|69 + 0|110|41|40|1|
|level.05|14 + 0|90|76|40|36|
|level.06|42 + 0|90|48|30|18|

The six-stage shortfall is274. Fixed bonus contents can cover the entire
current deficit for Levels2 and3. Even collecting all fixed bonus contents
leaves20/1/36/18 to collect in the main routes of Levels1/4/5/6 respectively
(75 total). These are conditional collection budgets. They do not establish
that every bonus pickup is reachable in one visit, that a timer permits the
route, or that any bonus return and parent exit have been completed.

Coin bundles contribute10, single coins1. In particular, bonus04 contains
four ten-coin items and no single coins, so its40 cannot cover the current41
deficit alone. Random pickups are excluded from guaranteed value. Remaining
fixed main placements were checked against the actual committed item bitmaps;
a prior random coin can explain why a stage has more fixed placements left
than its numerical shortfall.

Later revisits must use ordinary world-map selection and bonus entrances.
Bonus return stages the collected bits in the parent; the parent exit must
commit them before claiming persistence or EXTRA eligibility. Preserve the
earned profile and make a fresh audit after a durable save. Eligibility also
requires every regular stage unlocked, Normal/Hard difficulty and no cheat
flag; these six coin budgets do not establish those other conditions.

`tools/plan_optional_coin_budget.mjs` reads an exported storage snapshot,
hashes the exact source/save inputs and refuses to overwrite a report. It
records each remaining fixed pickup index, value and position, separately
from random items. It does not open a profile or run game simulation.

```sh
node tools/plan_optional_coin_budget.mjs evidence/browser/earned-boss01-completed-storage.json NEW_REPORT.json
```

Actual one-time output: `evidence/browser/earned-boss01-optional-coin-budget.json`
and `.log`. This preparation added no browser run or test-suite rerun.

## Earned Level08 completion refresh

The newer exported current save is1272bytes, SHA256
`9c52ba6ad1e0ec9d17b837079dbf6670f49323ee74b56dab9f87893ad3cd754f`.
One read-only budget refresh (`earned-level08-optional-coin-budget.json/.log`)
adds Level08:73main+6bonus coins against120required, leaving41. Bonus08 has
54uncollected fixed coins, so the source budget alone requires no additional
main coins if enough bonus coins can actually be obtained and committed.
This is not a proved full bonus route; only6/60 were genuinely collected.

Levels1–6 retain their historical shortfalls above. Across the seven committed
stages,315coins remain toward EXTRA thresholds; the conditional minimum main
value remains75. Random future drops, unplayed Level09 and future stages are
excluded. This refresh reads the exported save only, performs no simulation
or profile write, and does not replace the earlier Boss1 audit.
