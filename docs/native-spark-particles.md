# Boss shield sparks (class16)

`NativeSparkParticles` implements constructor4809e0, initializer4805b0, and
update4806e0. It consumes native-coordinate descriptors and exposes
`spawnEmitter`, `updateEmitter`, `remove`, `stepGroup`, `capture`, and `restore`.
Register it with the shared particle scheduler as `sparkParticles`; no fast or
render-only flag applies. The renderer uses the original
`particle/spawara1.bmp`, ONE/ONE additive blending, no depth write, and no fog.

The persistent group starts with one of16 particles and births another when
its counter exceeds2. Particle0 is a128-unit glow following the descriptor;
other particles integrate velocity and gravity, restart after their individual
lifetimes, and consume the original random rotation draw. Flagged initializers
copy the current player position withY+32. The constructor starts `engine/iskry`
at the caller's original position, near128/far512. Descriptor updates do not
move that voice:49e620 copies the position, and477190 performs no sound update.
In the boss4 producer this means the voice remains at the initial zero point.

`NativeShieldBoss` accepts optional `sparkParticles` and `particleLive(name)`.
Original41c930 requires all four named electricity groups to exist. After
updating beam anchors, it creates class16 once at zero with flags0, then updates
its descriptor to emitter anchor0. Disconnection removes the group immediately
and clears the actor handle. The callback checks actual live handles, not only
authored activation state.

Original40ef50 clears boss4 actor+24c/+250 when reading a native world archive.
The port's `NativeEnemies.restore(snapshot,{mode:'native-world'})` therefore
clears `shieldSparkHandle`; the next eligible producer reacquires it. Ordinary
`restore(snapshot)` retains the handle for deterministic replay alongside the
particle-pool snapshot. Native world restoration clears unnamed particle groups
separately. Other actor types and shared boss charge state are unchanged.

`emulate_spark_particles.py` executes both original creator routes and the
initializer/update under the measured007f runtime FPU control word. Four
controlled cases cover player-follow flags and descriptor movement over100
updates. `spark-particles-comparison.json` reports404 snapshots and4964 particle
records with no arithmetic, RNG, or constructor audio mismatch. Renderer and
sound backends are captured leaves, not native GPU/audio comparisons.
`emulate_spark_producer.py` adds10 original41c930 live-beam/handle cases and six
40ef50 archive mode/type cases. Focused tests also cover scheduler suspension,
replay, removal, texture existence, and the disconnect producer.
