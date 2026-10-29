# Level10 finish: source and initialized geometry

The archived C4 finish has a material3 approach that becomes material0 on the
flat `detach3` platform. That platform's source owner flag0x4000 permits the
original safe vehicle-leave branch. A candidate centreline through this platform
reaches `zone_the_end` without requiring a jump. This is **geometry preparation,
not a completed snowboard ride, dismount or earned Level10 traversal**.

## Reproducible scope

`tools/plan_level10_finish_geometry.mjs` ran through `tools/run_frozen_planner.py`
against immutable `index-C4EJp4cE.js` source and
`.local/reference/validated-C4EJp4cE-site/assets`. The runner verified and copied
178 archived product files. The tool verified every loaded scene/model/definition
against the C4 runtime index, created all217 posed proxy colliders, executed the
actual `prog_ini`, and queried the resulting collision/zone state at frame0.
It did not update the player, AI, vehicle, physics clock or running script.

Evidence:

- `evidence/browser/level10-finish-geometry-C4EJp4cE.json` contains raw owner,
  category, material, flags, source planes/vertices and query results.
- `evidence/browser/level10-finish-geometry-C4EJp4cE.log` preserves the completed
  run and its frozen-planner manifest path.
- `evidence/browser/level10-finish-geometry-C4EJp4cE-manifest.json` hashes the
  report, tool, log, this document, frozen-run manifest and native source notes.

The prior source map remains
`evidence/browser/level10-course-geometry-C4EJp4cE-v2.png`; it is not overwritten
or upgraded to a traversal claim. There was one initialized query run, no route
simulation or parameter sweep, and no browser, Wine or save access. Validation
was the tool syntax check and its source/asset/script/geometry assertions. No
product tests were rerun.

## Actual initialization and native rules

`prog_ini` runs `x_face1.vCollideFO(F), x_face2.vCollideFO(F)` and starts20 tree
animations. Source handler0043dfc0 sets runtime bit0x10 on false; it does not hide
or universally disable the owner. The query records show both faces changing
runtime flags6→22. Vehicle floor mask24 newly excludes them; ordinary floor/body
mask9 retains them. Obstacle mask21 already excludes them through existing bit4,
so the before/after result does **not** establish a newly removed obstacle.
The20 animated trees are at their initialized frame0; no future pose is inferred.

`face2`, owner46816, is a sloping curtain at the finish entrance. Its source
bounds are X15148.544..15724.492, Y272.403..722.102,
Z15575.795..15850.946. Four independent interior-face queries retain `face2`
with ordinary mask9 after initialization, while mask24 selects the underlying
`detach3` floor or the adjacent `detach0` side. They are controlled geometry
points, not predicted arrival positions.

Original45f4b0 queries an attached vehicle's floor with mask24 and +50 height.
It classifies grounded against floor+10. Materials2/3 retain riding. In its
ordinary non2/3 grounded leave branch, an owner with source flag0x4000 avoids
the100-health destruction path, disables further vehicle admission and clears
the attachment/mode. A prior-grounded unsafe-surface path and an owner0x8000
activation/requery path also exist; this report does not emulate those branches
or simplify all detachment to one predicate. The selected finish owners have
0x4000, no0x8000 and zero damage. The DECHA definition specifies `fallfrnt` for
hero leave; no animation travel distance is predicted here.

The relevant owner is `detach3`8330: static category0, source flags0x1400f,
runtime flags4, Y272.403..272.440. It contains22 display triangles representing
13 original faces: material3 at the entrance, material0 after the seam. Owner
6136 (`detach5`) also supplies some first-section offset queries and has the same
flags. Adjacent owner210354 (`detach0`) forms the sides/roof; those polygons and
the two nearby original rock proxies remain in the world.

Original469380's DECHA obstacle test is a radius10 sphere at playerY+20 with
mask21. This query is included at every sampled floor position. A separate
radius25/Y+40/mask9 sphere is included only as an ordinary-body **diagnostic**;
it is not the complete original two-sphere body solver or a swept-volume proof.

## Unexecuted final approach

Coordinates below are prepared XYZ, with preparedZ = −nativeZ. The first four
points are midpoints of actual left/right floor vertices, not fitted physics
results. Their width is336.8934..336.8938 units along the authored cross-sections. The final
point uses the authored teleport X/Z; its Y comes from the floor query.

| Geometric point | X | Queried Y | Z | Vehicle-query material |
| --- | ---: | ---: | ---: | ---: |
| Entrance section | 15418.9204 | 272.42163 | 15687.3149 | 3 |
| Material seam section | 15364.2241 | 272.42163 | 15954.6328 | 3 at the exact centre |
| Dismount platform section | 15291.7446 | 272.42163 | 16226.7505 | 0 |
| Inside exit zone | 15199.2515 | 272.42163 | 16494.7930 | 0 |
| Teleport axis | 15160.0000 | 272.41998 | 16572.7000 | 0 |

The polyline is925.25 units long. The tool samples50 positions at intervals no
larger than20 units and at lateral offsets−30/0/+30, giving150 rows. All rows
have both mask24 and mask9 floor results. Vehicle-query materials are only3/0;
all material0 results have owner0x4000. No row hits the DECHA obstacle sphere.
Six ordinary-body diagnostic rows hit `face2`: all three offsets at the first
two sites. No such contact occurs after the material0 seam. This is consistent
with crossing the entrance while attached and dismounting beyond it; it does
not establish the necessary speed, heading, steering, animation or arrival
state.

The centreline's last sampled material3 point is
[15364.2241,272.42163,15954.6328]; its next sampled point at
[15359.3922,272.42163,15972.7740] is material0. This brackets a sampled transition,
not an exact event time or exact seam boundary. A real controller must observe
attachment/material/health and confirm `fallfrnt` finishes with safe support
before treating the subsequent on-foot segment as achieved.

`zone_the_end` is enabled after initialization with disk/runtime type0 and
bounds [14962,285,16469]..[15436,556,16667]. Source0043e3b0 uses the inclusive
hero point `[x,y+64,z]`, not the foot position. Thus the flat floor at272.42
supplies a tested Y≈336.42 inside the vertical interval. Twenty sampled rows
satisfy the actual resolver; the first centreline true sample is
[15205.4177,272.42163,16476.9235]. The authored running rule queues
`vNext("Wawoz.23"):5` and disables this zone; no coin or bonus condition is
present. The rule was read/parsed but not executed by this tool.

`zone_nojump00` retains enabled=true, source type0 normalized to runtime0x20,
bounds [14162,−2077,13097]..[16612,1692,17414]. Every sampled floor base point is
inside it, and the actual vehicle action predicate rejects fire/jump there.
This is an additional reason to prepare a supported dismount approach rather
than assume an attached jump at the finish. It does not prohibit an ordinary
on-foot jump or make one necessary.

Continuous clearance between samples, future proxy animation, snowboard speed
and heading, exact floor-contact timing, dismount root motion, normal on-foot
body resolution, script dispatch and accepted campaign transition remain
unexecuted. No claim is made about reaching this region from authored entry.

## Read-only review of the authored boarding adapter

`tools/plan_level10_opening.mjs` was inspected against archived C4 `main.js`,
`player.js`, `collision.js` and `vehicle-visuals.js`, without rerunning its passing
candidate. Its ordering preserves surface effects → selected floor admission →
player floor callback/water/attached displacement → contact probe → body
resolution → returned contact candidate → player quarter/cache tail. Floor
admission can suppress the ordinary body pass after attaching; body admission
occurs after committing the collision position. Inactive vehicle animation and
proxy collision refresh precede player movement, matching the relevant
production calls. The candidate has no active pushable, so the omitted sound
owner and associated processed guard do not duplicate a push operation here.

No concrete boarding-order defect was found within that stated scope. Missing
lifecycle archive/initial suspension, audio ownership, vehicle presentation
emitters, physical input, future scene transitions and process-global histories
remain exclusions; this read-only review adds no native or browser validation.
