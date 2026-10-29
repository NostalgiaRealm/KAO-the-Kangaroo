# Pickup and checkpoint glow15

Confirmed against the supplied disc executable (SHA256 in the fixture), at measured x87 PC24:

- `480110` allocates one of six possible sprites, interval2 with a strict counter comparison, lifetime30 four-tick updates and global bounds±65553. `47fd20` supplies upward speed3 and acceleration0.2. `47fdc0` advances the spiral using the two original double constants, fades by each particle's age, and removes the group before update30. The initializer consumes no RNG.
- Texture global58cc30 is loaded from original `particle/starb` at492dd6. Additive billboards use the original byte colors, size20/17/14/11/8/5 and camera-axis flags. The local light is RGB400/256/168 with radius700 down to100 during updates1–7, then0.
- `4678f0` creates the normal effect at the collected item's original position using its source type. A question-mark item keeps type8 for its sound/effect even after its random inventory effect resolves. Health50 that exceeds maximum health first creates an extra silent255 group. Health25 has no such extra group. Coin-life sound from41aff0 precedes the coin glow constructor and its sound.
- `41b9a0` captures the checkpoint world before creating type254 at the hero's base and decrementing the carried count. The flag graphic separately appears120 units higher. The transient glow is absent from the native named-emitter checkpoint archive and removed/reconstructed according to normal shared-pool lifetime rules.

Implementation: `src/game/pickup-particles.js`, `src/game/pickups.js`, the shared `SceneEvents` pool and `createWeatherVisuals` renderer. Constructor-owned sounds are marked as handled so the UI/event consumer cannot play them twice. The original source assets and device output rate are retained.

Reproduce original-code evidence with `re-python tools/native/emulate_pickup_particles.py <path-to-kao.exe>`. `evidence/native/pickup-particles-emulated.json` contains14 complete constructor/update sequences and11 original pickup-producer cases. The40 focused tests match all sampled fields exactly in both coordinate systems, including silent overflow, random health while dead, extra-life sound ordering and checkpoint capture ordering. Shared-pool timing also includes ordinary/overflow/checkpoint glows across seven render schedules. Browser integration and pixel comparison are separate from these code fixtures.
