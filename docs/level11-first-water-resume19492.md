# Level11 first water chain from the resumed D7 run

Reference only: actual paused observation `user-stop19492`, player
[8008.484375,-357.753693,-1781.887085],50 health,587 coins,2 lives.
Root owns live controls and the middle checkpoint. This preparation reads
the retained snapshot and immutable D7 assets only.

Files:

- `tools/routes/level11-first-water-detached-candidates.json`:27 parsed
  candidate sections, never executed by this preparation.
- `evidence/native/level11-rest/first-water-user-stop19492.json`:72 bank
  line-support queries,63 grid queries, actual enemy/proxy records and
  three-cycle restored-motion forecast.
- `evidence/browser/frozen-planner-D7-wt8RR-plan_level11_water_candidates-24810713.json`:
  exact archived-source/tool provenance.
- `docs/level11-rest-water-edges.md`: all remaining water-chain edge pairs.

The bank approach guide is [8060,-1900]→[8120,-2020]→[8170,-2140]→
[8230,-2250]→[8330,-2320]→[8460,-2320]→[8610,-2320]→[8770,-2316]→
[8865.23,-2316.18]. All72 sampled points have material0 support,
Y=-357.754…-357.942 and near-horizontal normals. These are point queries,
not swept movement or encounter validation. The pre-seal, seal-pass and
bank-edge sections are intentionally separate.

At19492, FOKA2 is alive at[8406.69,-357.75,-2195.61], health100,flags3,
attack power20. The guide passes about124 units south of that observed
position. Its movement and attacks require a current detached continuation.
ROS2 proxies lie at[8413,-2132],[8248,-2446],[8348,-2509]; floor support alone
does not establish body clearance around them. Island PINGWIN5 is recorded
at[10373.98,-355.40,-1688.21],flags0; that captured inactive flag does not
promise it remains inactive when approached. B112 is an active Normal health
pickup at[9709.02,-309,-2340.07], near pal6.

## Candidate sequence

Start each jump from its matching `-edge` section, pause, obtain a fresh
state/context, and model one of `-jump60`, `-jump75`, `-jump90`. Those numbers
are jump-hold alternatives, not validated flight durations. Each jump section
faces the landing edge, waits8 ticks, approaches with jump held, requires
grounded arrival, then releases input for24 ticks and pauses. The facing,
wait and driver cadence consume phase time, so use the real detached player
model rather than timing from the initial paused tick alone.

| Jump | Takeoff X,Z | Landing X,Z | Gap |
|---|---|---|---:|
|bank→pal4|8865.23,-2316.18|9040.30,-2308.32|175.25|
|pal4→pal5|9139.80,-2315.59|9353.20,-2358.41|217.65|
|pal5→pal6|9451.87,-2364.33|9655.13,-2349.67|203.79|
|pal6→pal7|9748.67,-2325.14|9931.33,-2235.86|203.31|
|pal7→pal8|10005.31,-2175.70|10126.69,-2023.31|194.82|
|pal8→island|10187.25,-1944.07|10253.74,-1853.31|112.51|

Points are18 units inside source top-face/shore boundaries. Walking between
one landing edge and the next takeoff edge is a distinct motion on the stone.
The pal4→pal5 gap is longest; do not substitute stone centers.

## Observed phase, not nominal startup phase

The captured update last ran at19491. Even stones4/6/8 have frame59;
odd stones5/7 frame140. Thus actual separation is81 frames=324 ticks,
with316 ticks in the reverse direction. This differs by one frame from the
nominal320-tick initialization delay. Normal update19492 advances even to60,
odd to141. The exact source `OriginalMotion.step()` forecast gives:

| Stones | Next high ticks without load/suspension | Low ticks |
|---|---|---|
|pal4/6/8|19892,20532,21172|high+320 modulo640|
|pal5/7|19568,20208,20848|high+320 modulo640|

A checkpoint **load/retry**, bonus return or suspension invalidates the
absolute forecast. A fresh observed motion frame/lastTick is authoritative.
Collecting or committing a checkpoint should not be assumed to be a load.

As a geometry-only example, assuming100 ticks between takeoff and landing,
pal4→5 and pal6→7 have target top no more than20 units above takeoff top at
departure ticks19663–20017, repeating every640 uninterrupted ticks.
Odd→even has the corresponding window19983–20337, also repeating640.
The JSON additionally contains80/120-tick screens. These broad windows do
not prove jumping range, vertical clearance, input timing or landing.

No live input, game state write, browser/Wine access or product modification
occurred. No jump or bank route has passed a full player simulation here.

## Edge braking finding during continuation

The root-generated detached report
`level11-continuation-course2-latest-pal4-land-first-water-pal4-to-pal5-edge-D7-wt8RR.json`
returned `ok:true` but ended at22203 with `grounded:false` and
`floorQueryFound:false`, position[9159.82,-536.99,-2331.01]. The original
18-unit-inset walking target[9139.80,-2315.59] did not reserve enough
deceleration distance. Static foot support at the target was insufficient.
That edge section must not be treated as validated.

The root reported that the old edge section had already been executed when
the warning arrived, with actual22205 ungrounded at roughly[9159.5,-519].
The intended recovery is the original fall/retry from checkpoint20020.
All absolute pre-retry phase windows above must be refreshed afterward.

`tools/routes/level11-pal4-edge-braking-candidates.json` supplies earlier
targets[9115,-2311] and[9108,-2310], with32 released ticks before facing the
next stone. These alternatives require an actual-state detached check.
Every moving-stone edge stage should explicitly end grounded with the
expected `groundObject`, not merely `result.ok`. The same braking concern
applies to the other unexecuted18-unit-inset edge sections.

All edge sections in `level11-first-water-detached-candidates.json` have now
been revised to earlier approach points25 units from each stone center,
with32 released ticks before turning and16 before finalpause. Bank staging
now targets[8840,-2316] rather than the physical shoreline inset. The
source-supported geometric edge table remains useful for distances, but its
coordinates must not be interpreted as stopping-safe walking targets.
`reviewExpectations` records the required endpoint owner/grounded fields;
it is explicit review metadata, not an implemented owner-check driver option.
All stone approach walks now use `land:true`; their face steps also activate
the route controller's grounded observation requirement.
