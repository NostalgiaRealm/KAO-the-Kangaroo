# Static source-map floor evaluation — prospective PD021

Prepared2026-10-26 before product edits. This follows PD019's ordinary proxy
triangle correction but concerns static map faces, which preserve their own
original polygon order and stored source plane. Moving/pushable transforms,
vehicle and ordinary proxy paths remain separate.

## Demonstrated source difference

Original floor dispatcher`00444d60` visits the source owner categories through
`00444e90`. That reader evaluates triangles with source-order edge/height
arithmetic (inline or`00444990`) and quads with`00444b50`. A quad keeps all
four original edges and requires height strictly below the maximum; triangle
height is allowed to equal it. Both use PC24 operations. The port currently
evaluates display-triangulated map faces using double precision edge tests,
rounds only the final height and uses an inclusive maximum for both shapes.

The bounded probe copies unmodified original map vertex/face bytes for six
triangles and six quads from each of Level1 and Level8. It directly verifies
selected prepared vertex coordinates, stored planes, polygon reversal and raw
source offsets. It invokes unmodified`00444990`/`00444b50` at control word007f,
with controlled centroid, edge, vertex, outside and quad-diagonal positions.
For admitted centroids it also probes maximum equal to the native height and
one float32 value below/above. All selected faces have abs(normalY)>0.05.

Across24 source faces and300 controlled queries, the original accepts223.
Current actual TriangleWorld face items, combining both display triangles of
each quad, differ on33 admissions and122 heights where both accept. Maximum
height difference is0.00290679931640625. Every admission difference in this
sample occurs at a maximum-height boundary; no geometric edge hole or live
player contact is demonstrated. A diagnostic preserving the original polygon,
operation order and shape-specific maximum matches all admission/height bits.

The installed executable SHA-256 remains
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
The fixture binds its PE, original C/assembly, map files, prepared scenes and
probe helper. It does not execute owner broadphase, source bit masks, competing
face ranking or the complete floor dispatcher. The first-best sentinel is a
controlled-1e30 to isolate face evaluation; it is not a change to gameplay.
Native loading's existing face flag0x4000 clearing remains untouched.

## Proposed product boundary

Add a source-map floor helper and select it only for static source-map items
with an explicit original polygon of three/four vertices, matching source
triangle/quad type and stored source plane. Do not infer the path from a
generic triangle or an arbitrary caller-supplied plane. Prepared map polygons
are reversed native order, unlike the ordinary proxy convention; restore
native order and Z before the original normal-sign winding selection.

Use separately rounded edge products and PC24 height arithmetic. Preserve the
strict maximum for four-corner source quads and inclusive maximum for source
triangles. Keep floor winner order, owner masks, requested slope, below range,
support metadata, collision grid, face boxes and item allocation unchanged.
Display triangulation and all rendering remain untouched. This is a port
correction, with no demonstrated original-game defect being corrected.

Unmarked synthetic/generic parts and moving/pushable, vehicle and proxy
geometry retain their existing evaluators. Require valid source metadata;
malformed/missing metadata should retain the existing fallback rather than
silently adopt an unproven polygon contract. Any generalization to moving map
coordinates needs separate original transform evidence.

## Focused validation and limits

Independent source/probe review precedes implementation. Reuse the300 original
results through the helper and actual static-map adapter. Check shape-specific
maximum boundaries, caller eligibility/normal flipping and unchanged fallback
paths. Only directly affected floor integration checks are needed; do not
repeat unrelated plane, audio, resource, campaign or whole-suite checks.
The next combined production build can cover ordinary Level1 entry and the
already planned affected bridge check without starting a campaign traversal.

This limited sample is not every static face, a full native floor query or
visible scene parity. Numeric and admission differences are established only
under the stated controlled inputs. Source/transform ranges, query spatial
admission and complete gameplay remain separate comparisons.

Evidence:

- `evidence/native/map-floor-queries-original-20261026.json`
- `evidence/native/map-floor-queries-comparison-20261026.json`
- `tools/native/review_map_floor_queries.py`
- `tools/compare_map_floor_queries.mjs`

No product change was made by this investigation. Root records the proposal in
the separate change document before implementation.

## Implemented correction and focused validation

After registration and the independent probe review, PD021 adds
`src/map-floor-query.js` and a narrow constructor/dispatch integration in
`src/game/collision.js`. Static-map eligibility requires a source offset,
explicit face mapping, a matching three/four-corner polygon and type, a finite
stored plane and vertices, and display-triangle membership in that polygon.
Owners with a motion ID and all other kinds retain their previous evaluator.
The floor helper restores original corner order and Z, rounds each source
operation, and retains the shape-specific maximum predicate. PD019 proxy
dispatch stays first; geometry, grid, owner bounds, ranking and support identity
are unchanged.

The shared collision edit began only after PD020's final independent review
was sealed. Its stable consumer hash was
`fcb0a761fb0b8c20fa09fa28d2cdb87382f0f4be683c986010a52a9abec78852`;
the exact before-file and release receipts are preserved in
`evidence/native/PD021-before-integration-20261026/`. Root's earlier proposal
consumer snapshot happens to have those same bytes but was captured while
PD020 was in progress, so it is not relabeled as a validated baseline. The
original diagnostic comparison remains bound to the earlier PD019 consumer
`c484dbdf2e4570735dacc760c9bf5f36d3c5405d2a7066ca39dedb312e790694`.
The pre-edit proposal text is retained unchanged at
`evidence/native/PD021-proposal-before-20261026.md`.

Nine unique focused tests passed with no failures:

- Two helper/metadata checks, including all300 original queries and223
  accepted height bit patterns: `PD021-helper-tests-20261026.txt`.
- Four integration/control checks, including all300 queries through actual
  static-map items and production `floorAt`, incomplete/other-owner fallback,
  caller gates and ranking: `PD021-integration-tests-20261026.txt`.
- The existing marked proxy adapter's2,216-query check:
  `PD021-proxy-isolation-tests-20261026.txt`.
- Two existing moving-floor/plane fallback checks:
  `PD021-floor-fallback-tests-20261026.txt`.

These logs are under `evidence/native/`. The new adapter check replaces only
`nearby` with the previously admitted source face, matching the original
per-face capture; it does not test native broadphase or competing-face ranking.
Separate synthetic controls exercise caller policy. All24 retained map faces
have upward normals; the downward two-sided control is explicitly synthetic,
not an additional original observation. Inputs and maximums in the original
capture are float32; production query construction is unchanged.

No native capture, full test suite, build, browser, Wine or campaign was rerun
for this implementation. Root owns the independent final review and subsequent
combined build/runtime validation. Final hashes and snapshots are recorded in
`evidence/native/PD021-validation-handoff-20261026.json`.
