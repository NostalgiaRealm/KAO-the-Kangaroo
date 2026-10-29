# Anvil impact particles28

`NativeAnvilParticles` recovers the16-particle ring from original4856c0,
485400 and485540. Constructor4764e0 uses4856c0; replay477a10 duplicates its
setup. The group advances age by5 per ordinary four-tick simulation batch and
removes itself at90. The update renders the previous particle coordinates and
sizes, then rebuilds each particle using the current group age, its index,
count16 and lifetime90. This one-batch lag is retained. Gray RGB128, original
`particle/star.bmp`, ONE/ONE additive blending, no depth write and no fog come
from the source sprite and shared renderer paths. Class28 has no sound or RNG
calls; the anvil producer plays its impact sound separately.

`NativeBosses` now synchronously calls its optional `spawnParticle` callback
with class28 at the impact branch of41de70, using actor positionY+16 and native
Z. The existing event is descriptive; do not dispatch it a second time.
Construct/register `NativeAnvilParticles({coordinateZ:-1})`, route that native
descriptor to `spawnEmitter`, and render with `createAnvilParticleVisuals`.
The manager supports the shared scheduler, capture/restore and immediate
removal. Its source visibility bounds are the global±65553 box.

## Undefined initial pose and narrow correction

The native anvil caller initializes only descriptor position. Constructor
4856c0 assigns param1=100 but initializer485400 also reads param2/3/4. These
uninitialized stack values determine all16 initial particles. A zero-controlled
descriptor demonstrates division by zero and non-finite position/size. This
is not a claim that every native execution has zero-filled stack memory.
After the first update,485540 explicitly assigns all four phase fields and
rebuilds every particle; subsequent poses are defined.

The port zero-initializes the unspecified input fields and hides a sprite
only while its draw position or size is non-finite. It does not invent an
initial ring pose. The unchanged updater reconstructs the valid coordinates,
so all16 sprites become visible on the next batch. Explicit finite descriptors
remain visible on the first batch. This deterministic invalid-draw guard is a
deliberate correction to the original uninitialized-input defect, not exact
native first-batch presentation.

Four original-code fixtures cover both constructors with zero and finite
controlled fields. All76 snapshots /1,152 particle records match exactly,
including encoded NaN/Infinity, source parameter rewrites, age, RGBA, draw
flags, sizes and unchanged RNG. The renderer-only non-finite guard is tested
separately, along with suspension, removal, snapshots, asset existence and the
boss impact producer. The fixture does not reconstruct arbitrary native stack
contents or prove full-scene pixel parity.
