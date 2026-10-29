# Ordinary proxy display world positions

PD025 follows the original ordinary display producer, without replacing GPU
projection. `004a9f30` / `004aa480` call the proxy callback, then project its
rounded world vertices at `owner+0x38` through `00494f00`. Their ordinary branch
requires negative explosion activation at `+0x6c` and flags `+0x34` bit0x10
clear. The separate vehicle callback is outside this change.

The source review verifies eight functions, 1,992 instructions and 6,253 bytes
against the original executable. Existing PD016 captures supply four selected
Level3 conveyor and Level8 bridge poses, totaling232 source vertices. Current
local-plus-owner CPU materialization differs by at most0.00048828125 and
0.0001220703125 respectively. These numbers are **not measured GPU output or a
visible defect**: Three composes model-view before its GPU vertex multiply.
The canonical helper already matches the retained original world vertices.

`NativeProxyDisplay` owns a separate deindexed `kaoProxyWorldPosition`
attribute. It calls the unchanged `poseNativeProxyWorld` with immutable authored
placement and the existing selected integer keys. `OriginalScene` registers
only its original proxies, prepares the adapters after ordinary draw/pass
synchronization, and disposes their registrations with the scene. Display
preparation uses `events.poseTick` and current actor state independently of
collision refresh, including menu/film scenes and restored poses.

The original `position` attribute, animation vertices, mesh transforms, draw
topology, colors and CPU consumers remain unchanged. Dynamic lights, local
bounds, zones, attacks, hazards, procedural activation and explosion inputs
retain their existing paths. This change does not certify their arithmetic.

Each actual registered command draw selects an ordinary Basic-material shader
variant before Three chooses the GPU program. It uses the canonical world
position with the existing `viewMatrix` and `projectionMatrix`. The
`project_vertex` include is retained so additive/fog/clipping consumers see
the selected `mvPosition` at their existing points. Existing RGB, alpha,
texture, depth, culling, camera and aspect policies are preserved.

Eligibility is checked against the actual draw object and current owner,
not copied material metadata or the presence of an attribute. Vehicle/deform
source or current flags, activation/explosion, invalid poses, generic owners,
changed source placement/topology, nonidentity command transforms and
unsupported material features fall back. Borrowing an eligible material or
copying its attribute does not confer registration. Repeated views are
explicitly registered only through their original draw adapter; current
ordinary proxy source passes do not repeat an accepted command.

Material callbacks can be replaced during synchronization. Preparation
restores the owned guard around the actual predecessor without mutable closure
recursion. Compile hooks remain installed once, and the per-draw define changes
invalidate the program selection before `setProgram`; this avoids relying on
custom uniforms uploading every draw on a shared standard material.

The cache follows motion identity, source/target key, weight and geometry.
Quarter/pause/direction/restored-pose changes derive the next buffer; repeated
poses avoid another upload. A replacement geometry must retain the source
topology. Disposal unregisters the draw objects and drops adapter references.
The extra attribute remains attached through the geometry owner's normal
dispose event, allowing Three to free its GPU buffer. The adapter never disposes
borrowed geometry or strips an attribute before that GPU cleanup.

Evidence begins with
`evidence/native/PD025-proxy-display-proposal-20261026.json`, its immutable
before-source copies, and the independent prospective review. The first focused
component run passed all eight checks in88.51066ms, with no failed cases; its
source hashes stayed unchanged across the run. It used the separately registered
PD026 callback-copy correction in `model-draw.js`; PD025 itself changes only
this adapter and the five scene lifecycle insertions. The retained log is
`evidence/native/PD025-focused-tests-20261026-a.txt`, and the final source,
snapshots, delta and checked dependencies are bound by
`evidence/native/PD025-validation-handoff-20261026.json`.

The checks cover the232 retained source vertices, current pose/cache changes,
positive draw identity, shared materials and explicit callback replacement,
live eligibility changes, topology replacement, unsupported features, shader
token/cache composition and geometry-owned buffer disposal. Repeated-view and
borrowed-object cases are controlled fixtures. These are component checks;
GPU integration and the built-scene observation are separate pending receipts.
No
original `00494f00` screen-coordinate, clipping, pixel-equivalence or campaign
claim follows from this producer correction.
