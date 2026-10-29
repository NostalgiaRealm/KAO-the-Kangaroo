# Prospective PD023 — floor query maximum setup

Prepared before product edits on 2026-10-26. The demonstrated difference is
in caller maximum construction, separate from the corrected triangle/quad
floor kernels, owner admission rules and winning-face order.

Original `00444d60` receives float32 position Y and `above` arguments. At
`00444d82` it adds the two values; `00444d85` stores the result as a float32
at `0054dd64`. Its `00444e90` owner readers use this maximum for face
admission. `TriangleWorld.floorAt` currently passes the JavaScript double
sum `position.y + above` directly to the unchanged face evaluators.

The retained Level1 source face at owner4850, face10 establishes one actual
controlled query difference. Prepared query position is
`[-3631.79345703125,57.446285247802734,2676.16015625]`, with above50 and mask9.
The current maximum is `107.44628524780273`; the original maximum is
`107.4462890625`. The original selects owner4850/face10 at the latter height,
while actual production `floorAt` returns no floor. A diagnostic changing
only maximum construction selects the original owner, face and exact height.

This result executes original `00444d60`, `00444e90` and their face kernels
over **all137 Level1 static owners and2539 original source faces**, in original
order. No `nearby` override or isolated face is used in the JavaScript
comparison. Original `004a8310` produces difficulty2 runtime flags, and
`004a7e80` computes each owner box and the original XYZ face masks. Every
initialized native owner box and runtime flag matches the prepared port
input. The callback is original `004acd50`, selected for static owners by
`004ad5c0`; no callback body or result is substituted. Three owners receive
that callback in every query:4850,50924,51678. Geometry, planes and spatial
mask bytes stay unchanged during the four queries.

Four float32 Y controls bracket the boundary:

| Query Y | Original | Current port | Rounded-maximum diagnostic |
| --- | --- | --- | --- |
| 57.44628143310547 | No floor | No floor | No floor |
| 57.446285247802734 | Owner4850/face10 | No floor | Owner4850/face10 |
| 57.4462890625 | Owner4850/face10 | Owner4850 | Owner4850/face10 |
| 57.446292877197266 | Owner4850/face10 | Owner4850 | Owner4850/face10 |

For every admitted result, height is exactly107.4462890625, category0.
The actual product result does not expose a static face index; the diagnostic
selects the exact original face among all competing production candidates.

## Smallest proposed correction and validation

In `TriangleWorld.floorAt` only, compute the maximum once before iteration:

```js
const maximumY=Math.fround(Math.fround(position.y)+Math.fround(above));
```

Pass `maximumY` to the existing `nativeFloorHit`. The operand conversions
represent the original float32 call arguments; no query X/Z, position object,
selected height, minimum/below bound, face evaluator, mask, owner box,
candidate order or support metadata changes. Infinity retains its existing
meaning. Do not alter the native strict quad/inclusive triangle comparisons.

A focused production integration check should replay these four retained
queries through an ordinary static `TriangleWorld` with all source owners
and masks. Bind map/scene/probe hashes and confirm all four original
admissions, exact heights and owner/category identities. This needs no new
original capture, per-face arithmetic suite, campaign or broad test run.
Parent owns proposal registration and combined build/browser validation.

## Evidence boundaries and retained failed observation

Moving, pushable and proxy owner lists are deliberately empty on both sides.
Level scripts and zone suppression are not executed. The host materializes
loader structs from unchanged raw map vertices/planes/indices, applying the
exact `00455a60` face-flag initialization before original mask generation.
This is a controlled component query, not a complete scene, live player
contact, observed fall or campaign result.

The first attempt has identical original query results but unusable zero
callback counts: its hook was installed after initialization had translated
the shared RET. Both that output and exact helper are retained. The corrected
helper installs the observer before initialization and repeats only these
four cases. No original input/kernel changed. Use the `-b` record for callback
coverage; the correction is explicitly recorded separately.

Original owner order is static, moving, pushable, proxy. Strictly higher
floors replace the current winner, preserving the first equal-height face;
the port's height tie predicate agrees. Its browser candidate list can have
a different category/order in other configurations, but this investigation
does not demonstrate a defect there. The Level1/8 static inventory used in
the preliminary scan contains no large-triangle priority list and no
pushable owners. No ordering, moving-bound or general spatial-admission
correction is proposed from this evidence.

Files: `floor-dispatch-maximum-original-20261026-b.json`,
`floor-dispatch-maximum-comparison-20261026.json`,
`floor-dispatch-maximum-probe-design-20261026.json`, and
`floor-dispatch-maximum-probe-observation-correction-20261026.json`, all in
`evidence/native/`. Original executable SHA256 remains
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
