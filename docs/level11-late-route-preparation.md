# Level11 late-route candidates

Static preparation only: no browser, inspector, Wine, save changes, live input,
or detached player/AI traversal. No section below has passed a model or live run.
The existing upper-water center candidates are reused rather than duplicated.

`tools/routes/level11-late-static-candidates.json` contains18 separated sections.
`tools/plan_level11_late_static.mjs` generates them and the source-hashed survey
`evidence/native/level11-rest/late-route-static-survey.json`. Its floor samples
are at most20 units apart, with40-unit perpendicular shoulder probes. All
non-gap center/shoulder probes find support; no center sample has normalY<.7.
These point probes and pillar AABBs do not establish continuous body clearance,
ice steering, inertia, dynamic hazards or enemy safety.

## Third ice and lower bend

The southern third-ice guide is
[12000,-1100]→[12200,-1100]→[12330,-1240]→[12450,-1350]→
[12600,-1480]→[12850,-1500]. All sampled floors stay near-357.76,
with no damage and supported shoulders. Minimum sampled center-to-pillar-AABB
distance is77.64; this is a geometric clearance, not a guaranteed player margin
under steering/ice drift. The final waypoint reaches material0.

`late-penguin-approach` stops at[13030,-1900]. The next separate combat section
passes B97 at[13090,-2092] and continues to[12700,-2500]. B97 is a random type8
item, so it must not be budgeted as health or an extra life before observing
its runtime resolution. The lower bend follows the southern coin corridor
past the snowman, then turns toward[11500,-3100]. Its attack flag provides
ordinary punch input; it does not prove the current enemies can be defeated
without damage. The next short section stages at[11400,-3220].

## Gap and the actual ascent bypass

The gap candidate is a separate aligned jump to[11400,-3500]. Static floor
falls near-751 across the middle of that interval. Keep the candidate minimumY
at-500: a successful jump should not land on the bottom. Raising the allowed
fall depth would hide a missed jump. Both supported banks are near-358/-361;
the jump still needs a fresh model and ordinary landing observation.

The earlier direct ascent from[11700,-3550] to[11870,-3620] rises264 units and
has been removed from executable candidates. Retained32bpp stationary jump
observations `jump32-held50-c.json` and `jump32-held216.json` rise156.95 units.
Those are bounded observed cases, not a universal maximum for every animation,
but they supply no justification for the proposed264-unit jump.

The actual static ramp runs farther south and west, around the rock. A20-unit
layered support search over X10500..12400/Z-4800..-3460 finds123 connected nodes
from the gap landing to the high bank. Every node has normalY≥.7 and clear
radius25 body probes at floor+34 and floor+75; the greatest rise between nodes
is13.41. Lower and upper surfaces overlap in XZ, so a single overhead height
map concealed this route. No layer changes are invented.

`tools/routes/level11-ascent-ramp-candidates.json` supplies four ordinary walking
sections, compressed only along collinear graph edges:

| Section | Supported endpoint [X,Y,Z] | Main concern |
| --- | --- | --- |
|ascent-lower-corridor |[11400,-356.61,-4200] |Seal may approach from its authored vicinity11533/-3886; attack enabled |
|ascent-west-ramp |[10900,-136.39,-4180] |Gradual rising curve through11240/-4340 and10900/-4260 |
|ascent-return-upper |[11320,-96.70,-3820] |Return northeast through11160/-3860 on the upper layer |
|ascent-east-bank |[12000,-97.33,-3800] |Upper rock surface undulates; Eskimo near11925/-3712; attack enabled |

The generator `tools/plan_level11_ascent_static.mjs` retains the complete layered
path and source hash in `evidence/native/level11-rest/ascent-layered-survey.json`.
It does not execute the player's collision solver along edges or an enemy
simulation. Targets use radius10 and a conservative forward cone to reduce
corner cutting; these controller settings are candidates, not validated timing.
Continue with `late-upper-bank` to[12250,-3730], then the existing
`level11-upper-water-center-candidates.json` for pal14–17.

## Final winding ice, health and exit

After the upper chain, `late-final-snowman` ends at[14180,-3700]. Four ice
sections avoid the eleven pillar AABBs, with sampled minimum clearances
76.52,81.02,76.84 and82.82 units. Center and40-unit shoulder probes stay on
static support. Turns are separated into sections, with land-gated targets,
released input and32-tick waits. Neutral waiting is only candidate braking;
the actual inertia and additional pause coast must be observed before chaining.

B108 at[15382,-4416] is guaranteed health25 on Normal. The health detour passes
east and then south of the pillar atX15337..15410/Z-4337..-4264; a straight
line from the coin centerline would cross that hazard. Use the separate return
section afterward, or `late-final-health-bypass` when collection is unnecessary.
Detour/return sampled clearance is79.18/73.26; bypass is72.98. The apparent
extra life B35 at[11543,-3727] is Easy-only, so there is no promised extra life
on this Normal remainder. No further checkpoint pickup follows the earlierB70.
If a carried checkpoint remains, the material0 bank near[12000,-1100] or high
bank[12250,-3730] provides a static staging candidate; placement requires the
actual inventory/support and ordinary input, and is not scripted here.

The final ice section ends at[16765,-4350], followed by the material0 ramp
through[16775,-4230]→[16775,-4100]→[16900,-3940]→[17000,-3780].
The separate exit section targets[17168,-3536]. Its static floor is-84.13,
close to the authored finish-volume lower Y=-82.011. The file includes both an
ordinary approach and an alternative35-tick hop; they are alternatives, not a
sequence. Observe the real script transition and normal campaign return rather
than treating arrival radius as proof of completion.

All candidate sections passed route-schema parsing. Only the focused static
surveys were run; no broad tests or product changes were made for this task.
