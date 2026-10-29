# Original glove trail and running smoke

`NativeGloveSmokeParticles` implements class49 and class51 from the supplied
executable. `emulate_glove_smoke.py` executes the original constructor,
initializer and updater instructions under the measured gameplay x87 control
word `007f`; five sequences cover both smoke seeds, trail growth to128 slots,
reinitialization, target completion and early obstacle completion. Every
captured particle float, integer, RNG state, sound, light and lifetime decision
matches exactly in `tests/glove-smoke.test.js`. The fixture also executes29
original477610 producer cases and four original466300 glove finish/flight
branches. Heap, renderer, sound, dynamic light and downstream class30 calls are
captured at their boundaries; child30 itself has its existing separate fixture.

Class49 (`4903a0`, `48fd70`, `48fe60`) starts with one particle and grows by
three per four-tick simulation update after the first update, up to128. The
original quake bitmap is an additive red billboard; the glove character model
remains a separate existing renderer. Particle velocity, gravity, lifetime,
size and rotation follow the source with single precision rounding. Trail
position lags the last flight sample by one particle update because the group
descriptor is refreshed at the end of48fe60. The group adds a radius512 light
with native color intensities `[510,64,64]`.

`465cb0` launches class49 before466300 writes the new glove position. Its first
origin therefore uses the previous global glove XYZ, initially BSS zero. Hit
completion sets descriptor flags1; obstacle and lost-target completion set2.
Neither destroys the group immediately. The next updater emits one class30
flash within a40-unit box centered32 units below the last glove position,
plays `engine/glove` at that center with ranges512/1024, marks flags`ffffffff`,
and lets existing particles drain while reducing light radius by the remaining
live fraction. Launch plays `engine/rekawica` without a positional source.
The native recorder/journal fourth argument of4764e0 is outside live gameplay;
it does not add a named emitter or checkpoint record.

Class51 (`490f50`, `490c40`, `490d50`) produces one rising `smoke1` billboard at
heroY+8. `477610` creates it after the normal simulation pool traversal when
the source animation equals configured `RunAni`, the global tick is divisible
by8, and a global counter is below6. The counter resets only at literal source
animation index2. Neither blend target, grounded state nor health is an
additional gate. The producer remains outside the selective checkpoint
suspension gate. A newborn particle is first updated in the next batch.

Both groups use the source global bounds ±65553 and ordinary simulation
phase. The renderer obeys native visibility results, uses ONE+ONE blending
without a depth write, and disposes per-group geometry/materials. Original
alpha values remain present even where that additive state ignores alpha.
No color-depth or output sample-rate restriction is introduced.

Integration:

- Construct with `{random,coordinateZ:-1,getPlayer,sounds,getTick,spawn,sharedState}` and
  register the manager in the shared pool before spawning.
- Route classes49/51 to `spawnEmitter`. The `spawn` callback receives native
  descriptors, including the derived class30 box.
- Pass `{gloveParticles: manager}` to `NativeCombat`; its launch, flight and
  completion hooks preserve original order and native coordinates.
- Call `afterSimulationBatch(tick,player)` immediately after pool simulation.
  Any477610 class45/46 producer runs before this class51 producer.
- Render through `createGloveSmokeVisuals` and include `.lights` in world
  dynamic lighting. Preload `engine/rekawica` and `engine/glove`.
- Explicit replay uses `capture/restore`. Native pool clearing removes groups
  but preserves `runSmokeCount` and `glovePosition`: executable reference
  inspection shows no reset writes to either global in475b10/475bd0/460600.
  Pass one process-owned `sharedState` object across scene managers. Scene
  unload/load does not restore BSS: glove XYZ and the run counter survive scene
  changes as well. The default empty object initializes them only for a fresh
  standalone runtime. Manager reconstruction creates an empty group pool while
  retaining these values. Explicit replay restoration updates that same shared
  object; native checkpoint restoration must not rewind it.

The lifetime audit checks direct executable references and the scene paths
451940/451a30, character unload/load460b50/461220, particle initialization475a20,
particle clear475b10, named reconstruction475bd0 and reset460600. Glove XYZ has
only the flight stores466669/46666f/466674; the three address-taking sites feed
read-only matrix/query input positions. Run count5ab2cc has only the477610
increment477918 and animation2 reset477927. Original reset-entry execution
with nonzero sentinels is retained in`glove-global-lifetime-emulated.json`.
The separate enemy RNG differs:40e5f0 explicitly resets4cd5b8 to8c016377 before
its per-actor reset draws, so it must reseed on full retry/new scene.

Reproduce the fixture with:

```sh
re-python tools/native/emulate_glove_smoke.py '/path/to/original/kao.exe'
re-python tools/native/emulate_glove_global_lifetime.py '/path/to/original/kao.exe'
node --test tests/glove-smoke.test.js tests/combat.test.js
```
