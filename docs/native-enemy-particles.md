# Enemy hit, appearance and hurt particles

`src/game/enemy-particles.js` implements class4 (`47b040` / `47b1c0`) and
class8 (`47c800` / `47c9c0`). Both constructors appear in `4764e0` and
`477a10`. The source global bounds helper `474cf0` supplies ±65553 on all
axes. Both groups use ordinary four-tick simulation, the shared512-slot pool,
normal suspension and the prior-render visibility gate. Neither group has an
intrinsic sound; producer sounds remain separate.

Class4 starts with one of eight particles and births another after its counter
exceeds4. It integrates upward velocity5.6 and acceleration0.036, grows by two
units per update, orbits its source position using angle `age*0.157`, fades over
75updates, and consumes a random billboard roll every update. Its first
particle drives a radius128 light with the original unnormalized RGB channel
values. Class8 initializes64 particles, integrates gravity−1.2, and shrinks and
fades until the group is removed on update25. Initialization preserves the
otherwise discarded RNG draw and the rare rounded-uniform1 color fallback.

## Deliberate correction to original class4 lifetime

Both original constructors assign100 to group+84 and then call generic
allocator `4794d0`, which overwrites group+84 with0. `47b1c0` increments age and
immediately removes a group whose age is at least that zero lifetime. Thus an
unmodified class4 initializes one transparent sprite and a light, then removes
both on its first update. This is a constructor-order defect, not a guessed
visual difference.

The port retains100 after allocation, making the authored eight-particle
sequence visible and removing it on update100. Allocation order, initial
particle count, initializer RNG draws and all update arithmetic are unchanged.
The additional visible updates and births intentionally consume additional RNG
values; subsequent shared-random outcomes can therefore differ from the broken
original. This change follows the prompt's narrow original-defect correction
requirement. It is **not exact parity with the original constructor behavior**.

`enemy-particles-emulated.json` retains unmodified fixtures for both constructors
and separately labels `correctedLifetime` cases that write100 after original
allocation before running the unchanged x86 updater. The tests explicitly
assert original first-update deletion and corrected update100 deletion.

## Producer and integration contract

Construct `NativeEnemyParticles({random, coordinateZ:-1})`, register it with
`NativeParticleScheduler`, and route native104-byte-style descriptors through
`spawnEmitter(record)`. Register the manager before creating any groups. Use
`createEnemyParticleVisuals(scene)` to render its `groups`, and append
`manager.lights` to the dynamic-light inputs. The wrapper loads original
`particle/dziwna.bmp` and `particle/star.bmp`; the recovered renderer state is
ONE/ONE additive blending, depth test on, depth writes off and fog off.
`NativeEnemies`, `NativeCombat`, and `NativeBosses` accept an optional `spawnParticle(nativeDescriptor)` callback. Combat/boss defaults inherit `enemies.spawnParticle`; callback dispatch occurs synchronously at the source call site. Event particle arrays remain descriptive and must not be dispatched again. `capture()`/`restore()` preserve effect state; the shared random and scheduler
snapshots are captured separately. Native checkpoint clearing destroys groups
through the scheduler without restoring vanished transient effects.

`nativeEnemyParticleDescriptor(actor, classId, {coordinateZ})` implements
`409560`. It reads the **current source motion/frame** bounds, computes the
midpoint, rotates by `(actor.yawIndex+4096)<<3`, and adds native actor position.
Inputs use the prepared coordinate convention; output descriptor coordinates
are native. Class4 receives this center in `min`; classes7/8 receive it in
`position`. Do not feed the class4 descriptor to a generic position-only effect.
Native also stores the computed center in actor+1ec/+1f0/+1f4; the standalone
helper has no actor mutation because these fields have no current port reader.

- Enemy defeat and shield/flying boss melee producers emit4 then7 in that order. First/second/final boss melee handlers have no such particle calls. Route4 to this
  manager and7 to the existing ballistic impact manager's `spawnEmitter`.
- Enemy appearance emits8 at the transition's current actor pose.
- Ordinary/frozen contact emits8 before the damage call; chase/anvil contact emits8 after attempted damage. All these producers still emit when damage is declined by its own cooldown. They emit at **player positionY+64**, using
  `nativePlayerHurtParticleDescriptor(player)`. It is not the enemy bounds
  midpoint. The source40c6a0/41de70 producer uses this path.
- Snapshot descriptors when their source event is produced, or drain events
  before later actor-motion/frame transitions. Holding only a mutable actor
  reference until after another update can select the wrong bounds.
- Class7 may play its own impact sound; class4/8 themselves do not.

## Validation and boundaries

The harness executes original constructors, initializers, updaters, RNG and
light setters under the live-verified007f control word. Renderer allocation and
the final destructor are controlled hooks; demo recording is disabled. Four
seeds exercise each class, including the color fallback, and a second creator
covers the duplicate class4 defect. **619 snapshots and9,670 particle records
compare exactly**, including light values, colors, float32 positions, flags,
RNG state and removal order. The word "exact" here describes the scoped
fixtures; corrected lifetime cases are expressly distinguished above.

Eight original producer fixtures additionally confirm frozen-contact order for both damage return values, respawn source pose, and all five boss melee effect/no-effect paths. Focused producer tests verify synchronous callback capture, declined-damage emission, and no glove-defeat burst.

A separate original409560/466840 harness uses the dumped native sine table,
controlled source bounds and frame count, and captures48 producer descriptors.
Both native and Z-reflected caller conventions compare exactly, including
modulo frame selection. Tests also cover suspension, cached visibility input,
shared allocation, deterministic replay, real texture-path existence, additive
render setup and resource cleanup.

These are original-code component checks, not a completed native/browser
campaign comparison. The current per-effect light representation starts fresh
light slots at zero radius; original499e10 can retain stale position/radius
from a reused global light slot until the next updater writes them. Shared
light-slot reuse and a time-aligned full-scene output comparison remain outside
these fixtures.
