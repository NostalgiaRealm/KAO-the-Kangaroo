# Bonus08 optional-area survey

The Level08 portal near X5806–5934, Z8464–8592 leads to `bonus.08`. This
source survey prepares that optional visit; it is not an earned entry or a
completed course. The main Level08 traversal is recorded separately.

The authored spawn is `[-505.359833,-788,-608.211304]`, yaw3040. Its supporting
floor is material1 ice at Y−788. The scene has110 material1 faces and416 ordinary
faces, including the surrounding walls. Initial static
floor queries find support at all60 coin positions and at the outward geometric
targets in `evidence/browser/bonus08-source-survey.json`. This does not include
body sweeps or animated TNT proxy collision.

There are60 ordinary coins, arranged as ten groups of six around TNT crates.
All are visible on Easy, Normal and Hard. The sole `COINS` pig record is disabled
by its original low-byte flags; it is not an active enemy. No health pickup is
authored in this bonus area.

| Coin indices | Nearby trigger | Group center X,Z |
| --- | --- | --- |
| 30–35 | zone_tnt5 | −301.32, −689.27 |
| 36–41 | zone_tnt1 | −767.32, −561.27 |
| 42–47 | zone_tnt4 | −668.32, −67.27 |
| 48–53 | zone_tnt3 | −519.32, 504.73 |
| 54–59 | zone_tnt10 | 168.68, 824.73 |
| 0–5 | zone_tnt8 | 525.68, 521.73 |
| 18–23 | zone_tnt7 | 786.68, −160.27 |
| 24–29 | zone_tnt6 | 509.68, −696.27 |
| 12–17 | zone_tnt9 | 336.68, −172.27 |
| 6–11 | zone_tnt2 | −23.32, 61.73 |

Each TNT zone is approximately96 by101 units in XZ. Entering it switches off its
fuse emitter, disables the trigger, explodes the crate, hides its mirror and
calls `c_Denis.vHurt(20)`. The usual damage admission still applies; the script
does not bypass invulnerability. The inside test uses hero Y+64. Walking through
a coin group's center therefore crosses its hazard even though all six coins
themselves lie outside the trigger rectangle.

The ordinary pickup query is a square extending30 units in X/Z from the player
and100 units upward, sampled at the player quarter wrap. The survey proposes
points25 units outward from each coin's group center. All remain within that
coin's pickup square and outside a15-unit expansion of every group's own TNT
rectangle, with static ice support. These are geometry leads only: retained ice
momentum, turning, actual key delivery and travel between groups still require
a bounded simulation or live observations. They are not an approved automatic
route, and no game parameter is changed to make them reachable.

The initialization script starts the counter immediately. At1800 script frames
(7200 logical ticks,57.6 seconds at125Hz) it stops the counter and calls
`s_game.vNext("bonus_3")`. Because the active scene is a bonus, the campaign's
ordinary return branch restores the parent world archive and carries inventory
and departing bonus health. The string is not a request to load a different
bonus scene. Existing transition evidence is separate from an actual timed
visit to this area.

Reproduce the lightweight read-only survey with:

```sh
node tools/survey_bonus08_route.mjs
```

The report hashes its scene and relevant runtime inputs. No browser, Wine,
original install, saved profile or live game state is touched. No new product
code or broad tests were needed for this survey.

## Bounded route candidates

The authored enter animation switches directly to `ice` at observed tick121.
Ice root motion continues with no keys held, so waiting for `stop` or treating
a neutral wait as stationary is invalid here. The initial small square route
around each crate failed: retained momentum crossed a TNT trigger. A longer
sweep also took20 damage. Both failures remain in the evidence directory.

The revised wide route was run against the SHA-verified archived product
source of `index-0uLME36y.js`, the same snapshot as the current earned Level08
playthrough. Its separate CPU world starts with80 health and zero local coins.
At the original deadline dispatch7200 it queues `next` with target `bonus_3`;
the subsequent observation at7201 has80 health, six collected coins and two
lives, with no damage, pending subsystem or unsupported script entries.
The earlier7200-observation report is retained separately: that run stopped
before dispatching the timer's final tick and did not observe the return.

Evidence: `evidence/browser/bonus08-wide-77-cadence5-readyice-deadline-0uLME36y.json`
and its referenced frozen-planner manifest. The report includes the exact route,
tool/source hashes, milestones and sampled positions. It covers actual port
ice motion, posed TNT proxy collision, pickup queries and script scheduling in
a CPU fixture. It does not perform the browser's parent-world restoration,
enter through the earned portal, collect all60 coins, or establish a safe
live route under different observations or input delivery.

`tools/routes/bonus08-wide-candidate.json` exports those exact21 commands for
the existing ordinary-key continuous driver. Its source report hash and planned
entry state are retained; parsing succeeds without changing the driver or
rerunning the simulation. The runtime observation-gap guard is32ticks; only
the candidate's5-tick cadence was simulated. Start after actual `enter`→`ice`
and assess the fresh state first. The final neutral wait deliberately exceeds
the scene timer, so the generic driver's `scene or mode transition` stop is
expected to require separate observation of the parent-world return. It must
not be reported as all route targets reached or proof of restoration by itself.

## Earned entry and the four-tick pause offset

The ordinary southern-bank/podium/north-tip route actually entered `bonus.08`
with80health,288coins and two lives. Its first `ice` observation at121 exactly
matched the candidate's authored XYZ/yaw. Ordinary Pause settled at125, with
XYZ `[-505.482574,-788,-607.802368]`; no player state was injected.

The planner now accepts an optional readiness tick after its existing arguments.
Only the affected125-tick case was run against frozen0u:

```bash
python3 tools/run_frozen_planner.py --bundle index-0uLME36y.js tools/plan_bonus08_coins.mjs 77 5 wide 125
```

All16 listed player fields/groups match the actual125 observation exactly,
including phase, input counters, root scale and material. A separate read-only
capture also matches ice inertia `[-0.02873474732041359,0,-0.09578263759613037]`.
The same21 commands still reach the7200 return request with80health and six
local coins. The CPU fixture deliberately starts its local coin counter at0;
its particle/RNG/camera state is not a full copy of the actual visit.

The new route file is `tools/routes/bonus08-wide-ready125-candidate.json`.
Evidence is `bonus08-ready125-entry-comparison.json`, the referenced
`bonus08-wide-77-cadence5-readyice125-deadline-0uLME36y.json`, and
`bonus08-earned-entry-inertia.json` under `evidence/browser/`. The actual
parent-handle read taken during transition was quarantined as
`bonus08-earned-entry-stale-parent-handle-rejected.json`; only the refreshed
bonus scene handle supplied these observations. No broader test suite or
cadence sweep was repeated. The live interior/return result is recorded
separately when observed.

The subsequent actual visit now has a verified parent return. The original
leave animation was first observed at7203; after scene disposal/loading, a
separate ordinary Pause captured `level.08` at18948. Health stayed80, lives2,
fall0, and inventory rose288→294. The active parent record has six bonus coins
and its pending bonus archive is cleared. The committed campaign still has
zero Level08 bonus coins; current/Slot7 bytes remain the Boss1 completion save.
`evidence/browser/bonus08-earned-visit-summary.json` indexes the observations
and this persistence distinction. Full60-coin collection remains outstanding.
