# Level11 remainder and campaign handoff

Prepared from the shipped level assets, the retained course2 observation, and
current source on 2026-10-25. No live browser, inspector, Wine, save, or runtime
state was accessed. These are route candidates and static support facts, not
passed traversal checks.

## Immediate continuation after Bonus11

Use `tools/routes/level11-rest-postbonus-candidates.json` one section at a time
with the existing exact-build detached planner and a fresh actual observation.
The file contains no assumed wait for a moving platform phase. It must not be
sent as a continuous untested sequence.

1. `rest-island-stage`: [2150,-2250], then [2190,-2310]. Both have flat static
   support near Y=-307.8, object267138.
2. `rest-third-stone-jump`: pal3 at [2438,-2272]. Its top ranges from
   -311.505 to -448.505; it has no static fallback support. Observe the phase.
3. `rest-east-bank-jump`: [2660,-2530], flat bank near Y=-357.75.
   Do not use [2520,-2480] as the landing target: the highest surface there
   is a rock at Y=206.8. The intended diagonal crosses east of that rock.
4. `rest-east-bank-stage`, then separate seal and Eskimo encounters near
   [2939,-2705] and [3241,-2627]. These enemy locations are authored origins,
   not their future positions.
5. Corridor coins lead through [3600,-2519] and [3799,-2469], past the
   snowman at [4075,-2432]. The next extra life is B109 at
   [4801,-320,-2444]; B110 at [4982,-320,-2443] is health25.

Each candidate ends with released input and a pause. The two jumps hold jump
for75 ticks as an initial candidate only. Existing live evidence already shows
that an unobserved chained jump can diverge from the detached model; retain
separate landing checks and adjust from the current actual state.

## Rest of the level

`evidence/native/level11-rest/topology-guide.json` records the full waypoint
guide, deliberately outside the continuous-driver format. The six maps in
that directory show the authored surface geometry, ice, damaging surfaces,
moving supports, pickups, and enemies. The floor queries in
`support-points.json` do not establish swept body clearance.

| Part | Route and important boundary |
| --- | --- |
| Second ice patch | X5000–5840 around Z-2400; three damaging pillars. A southern-edge guide runs [5150,-2600]→[5300,-2680]→[5570,-2580], then turns toward [5900,-1950]. Check inertia and clearance before use. |
| Middle corridor | Follow the bend through [6331,-1527]→[7152,-1140]→[7990,-1300]→[8010,-1800]. Penguin, snowman, Eskimo, and elevated penguin encounters remain. B80 at [7152,-1140] is health50. |
| Useful checkpoint | B70 at [7549.85,-246.75,-1775.52] is explicitly Normal-only. Approach west from [8000,-1800]; the bank rises about50 units near X7730. A separate hop may be necessary. Collect it and place it on safe support before the long water chains. |
| First long water chain | Bank[8780,-2320]→pal4[9092,-2306]→pal5[9401,-2368]→pal6[9706,-2346]→pal7[9974,-2215]→pal8[10158,-1984]→island near[10410,-1640]. B112 on pal6 is health25. A penguin occupies the island. |
| Second long water chain | pal9[10628,-1384]→pal10[10866,-1231]→pal11[11146,-1140]→pal12[11415,-1091]→pal13[11688,-1101]→bank[12000,-1100]. |
| Third ice and lower bend | Ice near X12400–13000/Z-1100 has three damaging pillars. Turn south past the penguin/random B97 at[13090,-2092], then west through[12600,-2510] and[11900,-2470], then south toward[11400,-3230]. |
| Gap and elevated approach | At X11400, static support is near-358 at Z-3230, drops to-751 at Z-3300…-3440, and returns near-361 at Z-3510. This is a real jump gap. The elevated area beyond rises towardY=-97; its ascent and nearby seal/Eskimo need a separate segment. |
| Upper water chain | From upper bank near[12250,-3730], cross pal14[12574,-3730]→pal15[12849,-3730]→pal16[13138,-3730]→pal17[13408,-3730]→bank[13750,-3730]. Snowman beyond at[13854,-3721]. |
| Final winding ice | Use the authored coin chain only as a coarse centerline;11 damaging pillars require explicit clearance. It winds from[14211,-3760] through[15706,-4777] to[16775,-4373]. B108 at[15382,-4416] is health25. |
| Exit | The final material0 ramp follows[16775,-4100]→[16900,-3940]→[17000,-3780]→[17168,-3536]. Finish zone is X17104…17232, Z-3600…-3472, Y-82.011…607.989. The original predicate tests heroY+64, so the floor near−84 does not itself require a jump. Follow `level11-exit-protocol.md` for the exact authored request and normal transition/map/save boundary. |

All17 moving stones have160 animation frames at4 ticks/frame:640 ticks per
cycle. Their low key is frame80. Even-numbered stones start80 script frames (320 ticks) later
according to the initialization script; this is half a cycle. The earlier
80-tick statement was incorrect: NativeEvents schedules delay * 4. Pal4–13
top range is -358.505…-495.505. Pal14–17 top range is
-116.505…-286.505. Current phase must come from the restored actual state,
not a fresh scene's time origin.

The later layered survey corrects the coarse elevated-approach guide above:
there is no justified direct264-unit jump from the lower bank to the upper
platform. Continue south to[11400,-4200], climb the western ramp around
[10900,-4260]→[10900,-4120], and return northeast/east to[12000,-3800].
`level11-ascent-ramp-candidates.json` preserves this123-node static support path
as four ordinary walking sections. Third-ice, final-ice and finish candidates
and their limits are in `docs/level11-late-route-preparation.md`; these remain
unverified by player simulation/live traversal.

## Campaign order and controller barriers

The next main scene after Level11 is **level.12**. The literal
`vNext("statek.24")` in the old scene script does not change that: normal main
completion commits the record and returns to the map; the native progression
table selects the next entry. `public/assets/progression.json` is the source
for the order below.

| Order after Level11 | Additional controller or validation concern |
| --- | --- |
| level.12 → bonus.12 → boss.02 | Ordinary Level12 has11 moving objects. Boss2 needs its own missed-attack vulnerability controller; Normal requires3 hits. Existing native component evidence covers its phases, not a complete earned fight. |
| level.14 → bonus.14 → level.15 | Level15 boards the SKUTER vehicle. Extend the full vehicle/context planner; ordinary walking prediction explicitly refuses rideable scenes. |
| level.16 → bonus.16 → level.17 → bonus.17 → level.18 → bonus.18 → boss.03 | Material9 hazards begin in this group. Level18 includes a `swietlik` enemy: the current Level11 planner explicitly rejects that attachment context. Boss3 requires ordered crossing volumes, knockdown, and a timed melee approach. |
| level.20 → bonus.20 → level.21 → bonus.21 → level.22 | Main scenes enable `denis.cosmos`; preserve accessory/configuration state across bonuses. Level22 boards SLIZGACZ. Level20/21 have42/33 moving objects. |
| level.23 → bonus.23 → boss.04 | Level23 includes material5 automatic sliding and material9 hazards. Boss4 needs the original button/zone/electricity disconnect sequence, shield-drain phase, then timed melee; merely approaching and attacking cannot substitute for it. |
| level.25 → bonus.25 → level.26 → bonus.26 → level.27 | Water materials6/7, automatic sliding, and hazards coexist. Bonus25 contains live enemies. Bonus26 boards LOTNIA, so bonus return must also preserve the parent archive after vehicle traversal. Level26 includes `swietlik`. Level27 boards ALIGATOR. |
| level.28 → bonus.28 → level.29 → bonus.29 → boss.05 | Water and hazards continue; Level29 has49 moving objects, material5 slopes, and `swietlik`. Bonus28 has a live `rybki` enemy. Boss5 requires all six named paths, cork projectile/cage phases, and timed vulnerability. |
| outro → conditional extra | Boss5 completion starts the outro; the campaign commit follows `finishOutro()`. EXTRA is conditional on original Normal/Hard unlock and per-stage collection rules, not a guaranteed next map entry. It boards DECHA_EX. |

The table puts optional bonus visits next to their parent; they are not
automatic progression transitions. The full machine-readable survey is
`evidence/native/level11-rest/remaining-campaign-modes.json`. Its `cosmos` field
describes the scene's explicit configuration only, not any inferred runtime
inheritance.

Prioritize the next actual entry and its relevant adapters, not another full
suite. Existing six-vehicle controlled boarding fixtures and boss component
tests are useful source evidence but do not establish full earned courses or
fights. Product systems exist for these modes; the identified planner gaps
must not be mislabeled product defects.

Sources: prepared scene collision types, motion tracks, enemy records and
scripts; `docs/campaign-integration.md`, `docs/native-boss2-validation.md`,
`docs/native-boss3-crossing.md`, `docs/native-vehicle-kernels.md`,
`docs/player-water-effects.md`, `src/game/boss-shield.js`,
`src/game/boss-final.js`, and `tools/plan_level11_continuation.mjs`.
