# Pooled shield effect26

`NativeShieldParticles` implements the shield group created by484e80, initialized
by484b80/496610 and updated by484c10. This replaces the earlier boss-only visual:
the native group has a shared pool slot, visibility-gated simulation updates,
one mesh, one dynamic light, and an independently writable descriptor.

Both4764e0 and477a10 constructors allocate one particle and an ordinary
simulation callback (c4/c8/cc all zero). The constructor consumes no random
numbers. Its mesh begins at the origin with zero RGBA and scale1. On each
eligible batch, charge is treated as unsigned, shifted right once, and capped
at720. The two original sine color ramps, scale and light calculations use
PC24 arithmetic. This exposed and corrected two float32 scale rounding errors
that did not appear in the earlier sparse appearance examples.

The renderer uses the original `particle/shield/shield.msh` and procedural
texture362. It applies ONE+ONE additive blending with depth testing and no
depth writes or fog. Native position is reflected at the prepared-world
boundary; the source mesh carries the original orientation. There is no
second boss-owned mesh or light.

The boss4 charge routine41c4e0 allocates the shield before charge progression,
returns immediately for an invalid pooled handle, then writes current native
actor position and charge into the descriptor. Native-world restoration clears
the actor handle (+24c), while replay snapshots preserve the complete pool.
This prevents stale archive handles from being interpreted as another group.

`tools/native/emulate_shield_particles.py` executes both original constructors,
mesh initializer and updater. The fixture contains206 samples spanning ramp
boundaries, unsigned charge and saturation. Mesh position, angles, RGBA,
scale, light color/radius and unchanged RNG match exactly. Only heap and
renderer-pool allocation are hooked. Initial light storage is controlled zero;
this does not prove behavior for reused, uninitialized native light slots.
The browser leaves newborn geometry/light unshown until its first defined
update. Lifecycle tests separately cover visibility, native clearing, replay,
retirement, the stale-handle guard and renderer ownership.
