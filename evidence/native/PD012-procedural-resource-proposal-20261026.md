# Procedural resource activation and upload

This is the scoped PD012 proposal, recorded on 2026-10-26 before product edits.
PD007's session clock remains valid and unchanged in purpose. This follow-up
addresses each resource's activation, pending pixels and uploaded pixels.

## Original state and ordering

`494050` searches the whole resource array by case-insensitive basename. An
existing name returns its original resource index, without warming or changing
its state. A new resource initializes from its original `.pt` and base image,
executes its generator eight times at the **current** session phase, creates the
renderer texture, then retains dirty (`+8154 = 0`) and active (`+8158 = 1`).
For shipped mode1 water these eight operations are stateless and produce the same
pixels; mode0 is not covered by that optimization.

`494c00` first advances the independent phase and cadence. Every eighth cadence
it generates only active resources, leaving them active and marking them dirty.
`494cc0`, called by `448d60` before all visualization, uploads **dirty** resources,
then marks them clean and inactive. Clean resources retain their activation flag;
there is no unconditional clear at the beginning or end of a render.
`494c90` only sets active. It neither generates nor uploads pixels.

Thus a hidden resource may finish one pending generation/upload and then retain
that image indefinitely. Its first later draw still uses that retained image;
the draw activates it for a future cadence. Multiple simulation cadences between
renders replace the pending generation with the last one. Multiple renders
without simulation do not clear an already clean resource's activation.

`493ef0` and `493f10` reset the collection/cadence, not the session phase.
Pause, checkpoint rewind and film selection do not run these reset paths.
`45c740` preloads a complete film into the one native collection; `45c630` selects
shots without resetting it. A resource used by several shots is the same entry.

## Owner activation points

| Owner | Native admission and touchpoint | Port integration |
| --- | --- | --- |
| World display blocks | `4a9ce0`: difficulty, visibility and zone gate plus owner `4a5be0` AABB. `4a9820` / `4a9390` / `4a9a80` select blocks. `470a50` and deformed `46dda0` activate **before** triangle clipping. | Admit the procedural source owner using existing object state, current prepared owner bounds and `nativeParticleBoundsVisible` (`4a5be0`). Activate all admitted procedural blocks, independent of GPU triangle acceptance. |
| Authored billboard | `418a20` admits difficulty/visibility, near plane and common side clip flags before `418e17` activates. | Retain a source-admission hook at the billboard owner. Current shipped inventory contains zero procedural billboard records; do not claim a live instance was checked. |
| Procedural particle mesh | `496e50` first admits renderer-group AABB, then `497730` requires descriptor draw bit1 and calls `494c90` before model draw/triangle clipping. | Shield362 is the only prepared procedural model. Use current native group bounds and descriptor drawn state; do not add alpha, scale, occlusion or GPU-pixel gates. |
| Sea | `4a0470` requires enabled and active globals, then activates before submitting sea geometry. | Use sea enabled/active state, regardless of camera rejection of individual sea triangles. Preserve sea height's level clock. |
| Prepared film scene | The same world/sea/model paths use globally deduplicated resources. | All prepared scenes acquire from the same collection. Disposing a completed shot detaches its bindings without resetting or deleting shared resource state. |

The original active flag tracks source owner admission, not final visible pixels.
A generic GPU `onBeforeRender` callback alone cannot faithfully implement world
activation, because native texture activation precedes per-triangle clipping.
The existing native AABB helper avoids introducing a second approximation.

The prepared-data inventory has 281 procedural world parts (280 static and one
moving: Level01 `lava`, source offset204082), all with source owner bounds, and
nine distinct world `.pt` names in35 scenes. Sea uses722/926; shield uses362.
Intro `pw-6` is shared by shots1/4/5/6; outro `p-morze` by shots2/3/4.
All inventoried procedural descriptors are supported mode1.

## Proposed implementation

1. Add a collection owned by the current native resource lifetime. Its entries
   are keyed by normalized original `.pt` basename and share one generated
   DataTexture, source pixels, active/dirty state, generated phase and uploaded
   phase. Concurrent acquisition of one name shares one pending load. Validate
   consistent descriptors for duplicate names. A new entry warms at the current
   phase, even when acquired between cadence boundaries; duplicate acquisition
   never rewarmes or reactivates it.
2. Keep `NativeProceduralClock` as the session clock. Immediately after its
   existing dispatcher advance, notify the collection of cadence/phase. Only
   active entries acquire a new pending sample on the eighth cadence. Mode1
   pixel generation may be deferred until upload because it is stateless, but
   generated versus uploaded phase and activation must remain distinct.
3. At the start of the actual scene render, publish every dirty collection entry
   (including resources owned only by unused prepared film shots), mark it clean
   and inactive, then run source owner activation for this draw. Generation and
   activation never use level tick or an absolute rounded phase. One owner can
   activate a resource shared with another owner; consumers never overwrite it
   with their own sample.
4. World, sea and shield bind the shared resource. Existing standalone legacy
   generator APIs remain usable by focused fixtures, but the main runtime stops
   calling unconditional consumer `updateNativePhase`. The scene uses current
   native camera/view/planes and source owner bounds for world activation, and
   group bounds for shield activation. Preserve the established viewport aspect
   adaptation and identify it explicitly as adaptation.
5. Main load/unload creates/releases collections at its existing PD007 reset
   boundaries. All preloaded film scenes receive the same collection; film cuts
   release scene bindings only. Abort and late async completions cannot publish
   into a disposed collection. Pause retains active, dirty and uploaded state.
   Native saves/checkpoints gain no procedural fields and do not restore them.
   A read-only diagnostic may expose copied resource state for focused checks.

## Focused verification required before completion

Run a new bounded original-instruction fixture for `494050` acquisition/dedup
(with documented file/allocator/renderer interface stubs), `494c00`, `494c90`
and `494cc0`, executing the actual mode1 generator. Retain exact original hash,
source descriptor/base bytes, fixture hooks and generation/upload traces.
Exercise initial warm phase13, case-insensitive duplicate acquisition,
on-demand new resource after clock advances, visible-to-hidden-to-visible,
clean-active retention across render-only calls, multiple cadences before upload,
shared-owner activation, and untouched pause state. Include actual owner-AABB
and active/dirty readouts; existing source AABB/pixel fixtures can be reused where
unchanged rather than rerun wholesale.

Focused JS checks must compare that independent trace, include the shared film
collection and canceled-load ownership, and verify world/sea/shield admission
at their respective source boundaries. A small isolated browser lifecycle check
can follow implementation; it must not reuse a prior build's runtime result.
No campaign, Wine or full-suite rerun is needed for this scoped correction.

This proposal is supported by static audited original code. It is not yet an
implementation, a new instruction-execution result, or a campaign observation.
