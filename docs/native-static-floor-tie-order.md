# Static floor tie order — PD024

The original `00444d60`/`00444e90` floor dispatcher visits source owners and
faces in stored order, replacing its winner only for a strictly higher
floor. The browser's static grid preserves that order within a cell, but
its separate list of triangles spanning more than 500 cells precedes
ordinary entries. `floorAt` uses a single cell with radius0.

One original full-static menu query confirmed a discrepancy at prepared
`[12828.255859375,0.5442820191383362,-26657.697265625]`, above100/mask9.
Original code selected owner6088/face0. The browser selected its later
large face6. Height, owner, category and normalY matched, while the returned
plane, normal and surfaceFlags differed. The source flag difference in
this case is the quad bit64; no different damage or material effect is
claimed.

The implemented correction records an internal source insertion ordinal
only on constructor-created `nativeStaticMapFloor` items. `floorAt` uses
that ordinal to resolve equal-height hits only when both contenders have
this provenance. Higher-floor ranking is unchanged. A tie preserves its
previous first-hit behavior when either contender is unmarked. Ranking
metadata is not returned to callers. The shared grid, large list and
`nearby`/sphere/ray ordering are unchanged.

The native query used all47 authored menu static owners and1,091 source
faces, original difficulty2 reset, original bounds/spatial-mask
initialization and the authentic static callback. Geometry and source
bytes remained unchanged. The observer was installed before initialization;
this probe and its comparison passed on their first execution.

Four focused checks passed in99.123564ms: the actual complete static menu
query now returns the original public fields; marked ties and higher-floor
ranking behave as specified; both directions of a mixed marked/unmarked
tie preserve first-hit behavior; and an unmarked higher winner cannot
inherit a previous marked ordinal. The check also retains the original
large-first `nearby` order and confirms no ordinal is exposed in returned
state. No broad floor/plane suite, new native capture, browser, build or
campaign validation was run for the implementation.

The preceding bounded diagnostic inventoried65 prepared scenes and queried
1,689 centroid/edge/vertex points. The gameplay-level sample in Level22
contained813 points,77 distinct-face ties and14 cross-owner ties, with no
winner difference. Menu and three outro scenes contained32 diagnostic
differences; only the single menu point above was run through original
code. These scenes have character/shadow/reflection/particle floor
consumers, but an actual authored caller at the sampled point or a visible
effect has not been demonstrated. Other owner categories and script/zone
state were absent from the original controlled query.

Retained evidence:

- `evidence/native/PD024-static-floor-tie-proposal-20261026.json`
- `evidence/native/PD024-independent-proposal-review-20261026.json`
- `evidence/native/static-floor-tie-dispatch-original-20261026.json`
- `evidence/native/static-floor-tie-dispatch-comparison-20261026.json`
- `evidence/native/PD024-focused-tests-20261026.txt`
- `evidence/native/PD024-validation-handoff-20261026.json`

The prospective proposal, original capture and pre-edit snapshot remain
immutable. The final handoff binds the exact delta and retained results.
