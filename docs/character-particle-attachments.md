# Original character particle attachments

The shipped character definitions request one attachment class:17 SWIETLIK.
The three definitions are `swietlik`, `rekin` and `rekin-m`; the prepared scene
inventory contains34 such placements in10 scenes, including the menu. The
firefly uses motion0, light enabled, interval2 and RGB255/128/64. Both sharks
use motion1, light disabled, interval1 and color9489663. `Particle Anim = all`
is the native wildcard−2; numeric0 is the actual motion index0.

`NativeCharacterParticleAttachments` implements the separate character
producer layer in43cac0/43ca30/43cb50. The class17 simulation, random draws,
light and original texture are already implemented by NativeBallisticHazards.
Enemy40c800 enables an attachment when its current motion matches the configured
motion (or−2), state is not5/6/255 and both low runtime flags are set. This
toggle occurs after animation/alpha, outside the near-distance gate. Frozen
and zone-suppressed characters skip that whole source path. Source40ec10 and
40ece0 additionally toggle it immediately for script activation/visibility.

Enabling marks an attachment pending.43cb50 runs after all enemy updates,
but creates or updates particle descriptors only on each fourth logical tick.
It samples the first model emitter triangle using416440 and computes its
centroid in native world coordinates. During animation blending this uses
the integer source pose, not the blended renderer result. Its addition order
is `(vertex2 + vertex1 + vertex0) * float32(1/3)` with PC24 rounding. Original
configured min/max offsets are added to that centroid. The first update calls
4764e0; later updates copy the descriptor through477190 without rebuilding the
trail's initial visibility bounds. Disabling a still-pending attachment merely
cancels it; disabling a live one calls479300 with immediate0, allowing class17
to drain. No replacement graphics are generated.

The new `nativeActorEmitterVertices` export reuses the existing source model
pose/transform implementation without changing nativeActorAnchors results.
Original43cb50 execution fixtures control416440's vertex output to isolate
and exactly verify the producer arithmetic, call order and lifecycle. Shipped
models are also tested through the actual parser/pose helper and class17
manager. The existing actor-anchor tests cover emitter partition/posing
separately; these are not claimed as a complete native screenshot comparison.

Checkpoint43d260 archives active state and the descriptor. Loading sets
pending=active and handle−1, so an active attachment is recreated when updates
resume after checkpoint suspension. Full reset443340 first clears character
attachments with43d1a0, then40e5f0 re-enables every configured attachment before
initial scripts. These two operations are combined by resetNative(); its
`{resetActors:false}` option exposes the isolated43d1a0 behavior for fixtures.

Integration:

- Construct `new NativeCharacterParticleAttachments(enemies,{spawn,update,
  remove,coordinateZ:-1})`, then assign `enemies.characterParticles`.
- `spawn(record)` routes to class17; `update(handle,record)` copies the native
  descriptor into the existing group's record; `remove(handle,false)` invokes
  delayed class17 removal. This controller is not a shared-pool group.
- Call `.update(tick)` immediately after all enemy updates in the same
  nonsuspended block. The native order is camera, enemy AI/animation, character
  attachment producers, then the ordinary pickup four-tick routine.
- Always include `.capture()` in world archives. Restore with
  `{nativeWorld:true}` after pool restoration; explicit replay uses the default
  to retain handles. Full retries call `.resetNative()` after the pool is
  cleared and before initial scripts.

Reproduce evidence with `re-python tools/native/emulate_character_particles.py
'/path/to/kao.exe'`, then run `node --test
tests/character-particle-attachments.test.js tests/actor-anchors.test.js
tests/enemies.test.js`.
