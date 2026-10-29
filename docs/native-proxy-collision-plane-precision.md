# Ordinary proxy collision-plane precision — prospective PD017

Prepared on 2026-10-26 before product edits. This is an arithmetic proposal
for ordinary proxy collision planes. It leaves vehicle planes, map planes,
broadphase bounds, query arithmetic, degenerate-face policy and update timing
outside the proposed change.

## Original behavior and demonstrated difference

The original model loader `004554c0` copies raw face indices A,C,B into the
native collision record at offsets `+0x10,+0x12,+0x14`. Proxy callback
`004ac6e0` updates ordinary posed world vertices and, when its second argument
is nonzero, refreshes the face planes in `004acae5..004acbf6`.

The new component probe executes those original instructions directly at
the measured PC24 control word `007f`. Its inputs are the exact native world
vertices already captured and verified under PD016; it does not rerun the
pose pipeline, a campaign, Wine or a whole-game test suite. Original code and
results are not patched or substituted. The supplied loop input registers,
face layout and saved-stack layout are recorded in the helper.

Across the retained 21 cases and 937 faces, the current production
`TriangleWorld.updateDynamicPart` uses Three's double-precision triangle
normal and dot product. Its numeric planes differ on 764 faces. Maximum
normal-component difference is `4.1673479631021415e-7`; maximum plane-distance
difference is `0.0017764342064765515`, on the shipped Level3 `tasciag1`
conveyor at frame0/quarter1. The diagnostic implementation of the original
operation order matches all 937 planes bit-for-bit, including signed zeros.

The sample includes the original 15 PD016 placements/phase samples and its
six supplemental source/controlled boundary cases. Controlled flag/reversal
inputs retain their original labels; they are not claimed as live observed
states. The active Level3 conveyor and Level8 bridge both demonstrate the
arithmetic difference without requiring a controlled flag mutation.

No sampled face is degenerate. There are zero differences in the current
enabled test, floor normal-sign threshold or body wall-normal classification.
At controlled triangle-centroid positions, running the same existing port
floor evaluator with only the plane substituted changes 119 of 260 accepted
heights, by at most `0.00241851806640625`. This isolates downstream numeric
effects; it is neither an original full floor-query comparison nor an
observed player contact, visible defect or campaign outcome.

## Arithmetic contract

Use original native-space A,C,B corners, or an exactly equivalent prepared
coordinate formulation. With native edges `u=C-A`, `v=B-A`:

1. Round each edge subtraction, cross-product multiplication and subtraction
   at PC24, storing the three cross-product components as float32.
2. Evaluate the squared length in the actual instruction order:
   `f32(f32(f32(ny*ny)+f32(nx*nx))+f32(nz*nz))`.
   Round its square root, then its reciprocal; if length is positive,
   multiply and store each normalized component separately.
3. Evaluate the plane distance in original Z,Y,X accumulation order:
   `-f32(f32(f32(nz*Az)+f32(Ay*ny))+f32(Ax*nx))`.
4. Reflect native Z for prepared output: `[nx,ny,-nz,d]`.

The ordinary branch does not normalize a zero-length cross product. Preserve
that numeric result without changing the port's existing enabled/degenerate
face policy. Vehicle flag `0x2000` takes a separate callback branch that uses
`00467480` and a different plane-dot order; this proposal does not claim that
branch is equivalent.

## Proposed implementation boundary

Add a small dedicated plane helper and use it only for ordinary nonvehicle
proxy parts explicitly marked by their `NativeProxyCollision` producer.
Derive the marker from the current pose flags when available, otherwise the
source placement flags. Do not infer eligibility from the generic default
`kind:'proxy'` on arbitrary dynamic parts.

`TriangleWorld.updateDynamicPart` should consume that marker to compute the
native normal and distance from the existing world vertices. Keep its
existing triangle, polygon, face/support identity, flags, bounds, allocation
reuse and enabled test intact. Unmarked parts, vehicle parts and every
static/moving map path retain their current behavior. Expected product scope:
one new plane helper, the producer marker in `src/proxy-collision.js`, and
the narrow conditional in `src/game/collision.js`.

## Timing and scope boundaries

Original ordinary `004ac6e0` caches motion, integer frame and effective
quarter; it refreshes vertices when that tuple changes and planes only when
the caller requests them. `004ad250` uses the no-plane path while precomputing
integer-key bounds. Runtime rendering, floor/collision queries and retained
support calls request planes. The port refreshes its dynamic part after
model/pose updates and before player collision queries, and PD016 now
includes effective pose changes in its dirty condition. No demonstrated
stale-plane gameplay case is established here; no cadence change is proposed.

Original broadphase endpoint bounds and the port's current exact-vertex
bounds are a separate correspondence question. Original degenerate faces
also remain present in some query paths, whereas the port disables them;
there are no such faces in these 937 samples. Neither policy should be
silently folded into an arithmetic change.

## Focused validation proposed

Require exact native plane bit patterns for all 937 retained faces through
both the helper and actual producer/world adapter. Check an unchanged-pose
cache reuse and a changed pose refresh through the existing PD016 integration
fixture, without broadening update semantics. Add source-proven zero-cross
and axis-aligned controls if needed for the helper's branch coverage. Assert
that unmarked parts and vehicle parts keep their prior plane behavior and
that static source map planes stay unchanged. Do not rerun campaign traversal,
Wine or the full suite.

## Retained evidence

* `evidence/native/proxy-collision-planes-original-20261026.json`
* `evidence/native/proxy-collision-planes-comparison-20261026.json`
* `tools/native/review_proxy_collision_planes.py`
* `tools/compare_proxy_collision_planes.mjs`

The original receipt binds the PE, exact callback C/disassembly, model files
and the retained PD016 captures. The comparison binds the pre-correction
production plane consumer and the diagnostic helper. The prospective version
of this document is preserved at
`evidence/native/PD017-proxy-plane-proposal-before-20261026.md` and matches
the pre-edit proposal receipt.

## Implementation and focused verification

After the parent registered PD017, `src/proxy-collision-plane.js` implemented
the exact ordinary arithmetic. `NativeProxyCollision.update` marks its own
parts from current pose flags, falling back to placement flags; vehicle bit
`0x2000` clears the marker. `TriangleWorld.updateDynamicPart` uses the helper
only for marked parts. Static model proxies participate in this callback;
static map source planes and unmarked dynamic parts retain their previous
paths. Bounds, query arithmetic, cadence, support identity and the existing
degenerate enabled test are unchanged.

Five initial focused tests passed (87.587433ms), including all937 original
planes through both the helper and actual producer/world adapter, vehicle
and unmarked controls, original zero-cross/axis controls, and static map
planes. The existing PD016 changed-pose/unchanged-display cache check passed
separately (103.368846ms). No complete test suite or campaign was run.

The zero-cross control test was then extended with explicit static-proxy
producer coverage. Its first run failed only for the synthetic signed-zero
input: the unchanged fallback matrix path converts a vertex's `-0` to `+0`,
so that producer output no longer has the original control's identical
inputs. The failed log is retained. The direct helper/world signed-zero
test remains bit-exact; the added static-proxy assertion now verifies that
existing vertex conversion and compares the five equal-input controls.
Only this affected test was rerun, passing in65.958926ms. No product code
changed in response to that fixture correction.

The pre-implementation diagnostic tool also initially had a missing closing
parenthesis in its squared-length expression. It produced no result file;
the expression was split into a named intermediate before the successful
comparison. These are tool/fixture corrections, not original-game defects.

Retained logs:
`PD017-focused-tests-initial-20261026.txt`,
`PD017-pose-cache-check-20261026.txt`,
`PD017-static-proxy-control-check-20261026.txt` (failed), and
`PD017-static-proxy-control-final-20261026.txt`, all under `evidence/native`.
The final source/test snapshot and validation handoff preserve the exact
scope if later independently registered work changes shared source files.
