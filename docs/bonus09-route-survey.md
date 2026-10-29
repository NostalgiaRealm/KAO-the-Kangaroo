# Bonus09 source preparation

The optional `bonus.09` area has60 Normal single coins, no enemy placements,
nine moving trap platforms and a finish-zone return. Unlike the inspected
bonus08 programs, its authored scripts contain no global countdown start or
stop. This is source inventory only; no earned entry or simulated route has
been attempted.

Spawn is `[-3200.577881,29.000011,1667.400757]`, yaw38889. A static-only floor
query finds a horizontal material0 surface at the spawn Y. All1,441 collision
triangles use material0; moving and posed-proxy support must still be included
when planning actual jumps.

Each `trap1` through `trap9` begins its one-shot script when the player stands
on the owner. Movement and sound start after10 script frames (40 logical ticks),
then the owner explodes after30 frames (120 ticks). The40-frame motion tracks
lower the platforms832 units by frame36. Safe departure timing depends on the
actual landing, graph phase and the following support; these delays alone do
not establish that a jump will pass.

`zone_finish` spans X−2505.423..−2362.577, Y−14.460..120.460 and
Z−808.423..−665.577. Its `vNext("bonus_4")` uses the bonus return branch to
restore the parent. The existing parent dispatch implementation is separate
from any future observed return from this area.

Run `node tools/survey_bonus09_route.mjs` to create the new, non-overwriting
`evidence/browser/bonus09-source-survey.json`. It retains source hashes,
parsed rules, pickup positions, platform keys and zones. This read-only survey
does not run gameplay, touch the live browser/profile or require a test-suite
rerun. Parent Level09 entry and its portal approach remain ahead.

## Initial support topology (source preparation)

`tools/prepare_bonus09_topology.mjs` reuses the saved survey and checks its scene
SHA before reading geometry. The new
`evidence/browser/bonus09-support-topology.json` records input hashes, all coin
floor queries, trap groups, eleven raised static anchors, and ordered support
intervals along unexecuted XZ chords. It adds the nine paused frame0 trap
transforms and all47 trees at their explicit `prog_ini` integer poses. It does
not advance scripts, platforms, the player, or a clock. The focused geometry
operation and syntax check completed; no gameplay simulation or test suite ran.

This is broad static terrain surrounding trap openings, rather than a chain of
isolated platforms. At the initial poses, all60 coin centers have a floor below
them:44 on static geometry and16 on traps. Every queried surface is material0
with owner damage0. This identifies initial support, not body clearance or a
safe movement sequence. Tree poses change during play, and a floor underneath
a coin does not establish that Kao can stand there or reach it in time.

Coin indices below are zero-based. These rows follow contiguous authored list
entries; their geometric closure is an analysis aid, not an order prescribed by
the game. The scripts do not force a trap1→trap9 sequence.

| Coin row | Ordered static/trap support at frame0 |
| --- | --- |
| Outer,0–26 | trap4(0) → static1–3, including raised `stand13` → trap3(4–5) → static6–7 → trap2(8–9) → static10–22 → trap5(23–24) → static25 → trap4(26), adjoining0 |
| Middle,27–43 | trap6(27) → static28–30 → trap9(31) → static32 → trap8(33) → static34–35 → trap1(36) → static37–43 → back toward27 |
| Inner,44–53 | static44–48, including raised `stand120` at47 → trap8(49–50) → static51–53 → back toward44 |
| Central,54–58 | static54–55 → trap7(56–57) → static58 → back toward54 |
| Link,59 | Static terrain between outer13/14 and middle35 |

The middle and inner rows both use trap8. A future route must combine or avoid
that revisit after arming; the row table is not a proposed complete run.
The exact projected-triangle partition found low support along these initial
row chords except a microscopic2.30e−5-unit seam on25→26, where the midpoint
query selects a deep side face. The report retains that result without treating
it as a required jump or a proven gameplay defect. Body-radius collision,
edge behavior and phase-sensitive motion were not tested.

These raised static owners have no collapse action in the authored programs.
Their center points are supported by their actual top triangles, not merely
their AABBs. Coordinates use the prepared world convention (native Z reflected):

| Source owner | Center X,Y,Z | Role in this preparation |
| --- | --- | --- |
| `s139840`,60702 | −3189.127,29.000,1705.163 | Spawn stand; actual authored spawn remains −3200.578,29.000,1667.401 |
| `s13984`,62604 | −3933.792,29.000,1215.206 | Raised static anchor near outer coins10–11 |
| `stand13`,54630 | −4380.075,29.000,−62.478 | Raised support at coin2 |
| `stand120`,52604 | −3772.318,24.155,838.848 | Raised support at coin47 |
| `t38216`,204 | −3567.000,30.055,66.326 | Raised anchor between inner52 and central58 |
| `stand10`,16476 | −2459.139,29.000,−746.197 | Finish support; zone center is −2434,53,−737 |

The report also retains five further raised static anchors on the east/south
side (`stand11`, `temp0`, `temp00`, `stand12`, `stand1`). These are potential
observation/rest points only; no approach to them has been executed.

Seven explicitly unexecuted connector chords have continuous initial low-floor
coverage in this calculation: spawn→coin13 (411.805 units),13→59 (402.259),
59→14 (201.362),59→35 (363.879),38→47 (269.135),52→58 (241.065), and21→finish
center (841.525). The final connector uses static terrain5248 followed by
`stand10`. The52→58 connector crosses the raised `t38216` top, so even its
floor coverage does not establish a walkable step. No steering, hold duration,
jump admission or successful landing is inferred from these distances.

Trap timing must be measured from the script's recognition of `bHeroStand`,
which is consumed on a global-quarter script dispatch. The40/120-tick authored
delays are not a guaranteed dwell allowance measured from first foot contact.
The platform track has zero tangents: evaluating frame10 gives about−156.927
Y displacement, frame20 about−485.048, and frame36 about−832. These are track
samples, not a simulated arrival/departure schedule. Explosion activation also
disables collision; its later disappearance is not the deadline for support.

Before any optional traversal, inspect actual grounding/owner, local phase,
trap Boolean latches and queued actions, current platform frame, tree pose and
collected bits. A nearest-static point in the report is a geometric boundary
contact with no body-radius margin and must not be used directly as a landing
target. Actual parent Level09 entry, bonus entry, coin collection and return
remain unperformed.
