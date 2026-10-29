# Ordinary proxy world-pose precision — PD016 proposal

Recorded on 2026-10-26 before product edits. This proposal corrects the
canonical world vertices used by ordinary animated proxy collision. It does
not change projected rendering, camera arithmetic, vehicle placement, shared
local display poses, sound bounds or support-carry matrices.

## Demonstrated difference

PD015 corrected source/target key selection but retained world-coordinate
residuals of 0.00048828125 on the sampled Level3 conveyor and 0.0001220703125
on the Level8 bridge. New read-only call/return captures execute the original
`004ac6e0` → `004136d0`/`00413360` → `00411d70` chain and record its quaternion
matrix, translation, matrix composition, shape input and final `00494e60`
world output. No instruction or arithmetic result is substituted.

There are two distinct causes:

* The port's generic `poseBlendedModel` evaluates quaternion-matrix products,
  translation interpolation and vertex arithmetic in JavaScript double
  precision, storing only the final local vertex in a Float32Array. Original
  `004980a0` and `00411d70` round each ordinary operation at measured PC24.
* Original `00411d70` composes each part matrix with the model-axis exchange
  and type6 owner placement via `0042cbd0`, then applies the resulting matrix
  once via `00494e60`. The port first stores local posed vertices, then
  `NativeProxyCollision.update` applies the Three owner matrix. Rounding
  between those stages changes the result even when the local pose is exact.

The bridge at frame0/quarter0 isolates the second cause: its local vertices
already agree, but 28 world components differ by at most 0.0001220703125.
Correcting only local PC24 arithmetic does not remove the conveyor or bridge
maximum residual. A diagnostic implementation of the complete native world
path matches all 15 existing cases, 35 nonempty parts and 452 vertices exactly.
Six new bounded cases add 154 vertices from original BOX_1, ROS4 and ROS1-NEW
assets, including another motion, different shape groups, reverse selection,
interpolation disabled and a controlled source-reversal toggle. They also
match exactly. Controlled flags and the reversal-bit mutation are labeled in
the receipt; no prepared or original asset was changed.

The remaining discrepancy is small; no visible pixel, floor-contact or
campaign outcome effect has been demonstrated. The correction is justified
by exact original world-coordinate behavior, not a claimed visible defect.

## Exact arithmetic and selection contract

* Preserve PD014's quaternion conversion and `nativeSlerp` unchanged. World
  poses use three SLERPs even at zero blend: source current/next at fraction0,
  target current/next at fraction0, then the selected outer weight. This is
  deliberately different from the support path's raw key at weight0.
* `004980a0` doubles quaternion components, rounds each product, and performs
  its recorded add/subtract order. The current source key's high reversal bit
  negates the 3×3 part matrix.
* Key translation and integer-key shape blending use
  `f32(f32(f32(b-a)*weight)+a)`. `004136d0`/`00413360` clear per-part offsets.
* Compose part × model exchange × type6 owner with original `0042cbd0` order
  before applying vertices. Reuse the already verified placement/multiply
  helpers without changing their implementation.
* `00494e60` accumulates X,Y,Z for output X and Z,Y,X for outputs Y/Z, with
  product/addition rounding and translation last. Store prepared coordinates
  as `[nativeX,nativeY,-nativeZ]`.
* Retain PD015's current integer source and selected target policy. With
  interpolation disabled, `00413360` selects **target motion0/frame0**, with
  weight0; do not silently substitute the current motion for the target.

## Proposed product scope

Add a dedicated helper, provisionally
`poseNativeProxyWorld(data, sourceMotion, targetMotion, selection, ownerMatrix, output)`,
for ordinary selected integer keys. It uses the original arithmetic above and
writes canonical world vertices directly into the supplied Float32Array.
Do not change generic `poseBlendedModel`, `ModelAnimation`, animation display
buffers, mesh transforms or PD013 support functions.

In `NativeProxyCollision`, retain the caller flags and selected pose already
provided by `setSupportPose`. Use the new helper only for a valid ordinary
motion/key pair with vehicle flag0x2000 clear; choose target motion0 for the
flag-clear path. Preserve the existing `update(sourcePositions,matrix)` path
for vehicles, static/no-motion models and absent canonical pose state. Compute
collision bounds from the canonical output and do not apply Three's matrix a
second time.

Make `setSupportPose` report whether its effective collision pose changed.
`OriginalScene.updateCollisionWorld` should include that result in its dirty
condition, independently of display-buffer versions. Preserve its existing
world registration, bounds, owner identities and update ordering. The expected
product files are a new `src/proxy-world-pose.js`, `src/proxy-collision.js`, and
only this dirty-condition wiring in `src/scene.js`.

Focused validation should require exact numeric equality (zero tolerance) for
all 606 original world vertices across the 21 cases, recomputed bounds, and
production adapter output. Add guards for vehicle/static/no-pose fallback and
a pose-only dirty change with an unchanged display version. Run only affected
proxy/support integration checks. PD013's four original support cases must
remain exact. Do not rerun a campaign, Wine session or broad suite for this
arithmetic correction.

## Evidence and boundary

Primary capture:
`evidence/native/proxy-pose-arithmetic-original-20261026.json`.
Diagnostic:
`evidence/native/proxy-pose-arithmetic-comparison-20261026.json`.
Supplemental capture/comparison/input verification:
`evidence/native/proxy-pose-arithmetic-boundaries-original-20261026.json`,
`proxy-pose-arithmetic-boundaries-comparison-20261026.json`, and
`proxy-pose-arithmetic-boundaries-inputs-20261026.json`.

The first diagnostic execution exposed a tool-only indexing error: zero-vertex
objects produce no quaternion-matrix capture. The analyzer now indexes only
nonempty captured parts. It then passed all original comparisons; no product
change or original-probe arithmetic workaround was involved.

The original projected `00494f00` branch was disabled throughout these probes.
This evidence establishes canonical world/collision vertices, not camera or
GPU pixel equivalence. Sound bounds, dynamic lights, explosions and display
geometry retain their existing local/owner path unless separate original
fixtures demonstrate a necessary change. No product source has been edited
for this proposal.
