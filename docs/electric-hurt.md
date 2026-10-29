# Electrical contact crosses (class24)

`src/game/electric-hurt.js` implements the original visual group created after electrical contact. `src/electric-hurt-visuals.js` renders the shipped `particle/cross/cross.msh` with the original `particle/cross/ring2` texture. This effect does not apply damage itself.

The evidence is the supplied executable (SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`), its saved pseudocode, and `evidence/native/electric-hurt-emulated.json`. The standalone harness executes both the generic477a10 constructor and named484330 constructor, common4794d0 allocation, initializer483f00, updater484040, real496610 model-instance initialization,496710 transform copy, matrix helpers, original RNG, and CRT conversion. Only heap/render-pool storage, audio submission, and completed-group destruction are replaced with boundary hooks. It does not launch the original game.

Reproduce with:

```sh
re-python tools/native/emulate_electric_hurt.py '/path/to/original/kao.exe'
node --test tests/electric-hurt.test.js
```

Five cases cover yaw0,4660,16384,32768,65535; five RNG seeds; blue/red/other flags; both constructor paths; moving hero coordinates; initial state, intermediate ages, final visible age45 and destruction at46. Every sampled initial offset, RNG state, pitch/yaw, first15 matrix entries, diffuse color, draw flag and lifetime matches exactly. The matrix descriptor's unused16th float contains stack residue and is deliberately excluded; the browser's homogeneous matrix supplies1 there. The test suite additionally checks shared scheduling, replay, selective suspension, visibility restoration, original assets, and disposal after removal or cancellation.

## Native behavior

The group initializes `param1` meshes immediately. All c4/c8/cc scheduling fields are zero: simulation phase, every fourth logical tick, no selective-suspension exception. Bounds are the engine's global±65553 box.

Initializer483f00 consumes six shared random values per mesh. Its first three generated coordinates are overwritten but still advance the RNG. The retained offset depends on the current player yaw, including the original approximate degree-to-radian constant. Original FSIN/FCOS and stored values are reproduced with24-bit arithmetic; matrix sine-table initialization uses the independently verified53-bit initialization precision.

Each update increments age, then follows the current hero base position plus the fixed offset. Three further random values select the orientation. The native scale0.2/0.3/0.2, X rotation, Y rotation, eight-unit angle quantization, and translation produce a full transform. The prepared renderer applies the world/model Z reflection to both sides of that matrix, without an additional model rotation.

`flags==1` selects RGB0x4040ff; every other flag selects0xff4040. The native alpha is truncated from255−age×(17/3). The original model draw uses additive mode1 (`ONE+ONE`), depth test, no depth write and no normal lighting. The recorded alpha is preserved; no extra alpha-to-RGB multiplication is invented. Before the first update, native496610 leaves the simple model transform at position0, angles0, scale1 and diffuse0x80969f9f, which the renderer also preserves.

The group disappears at age46, before consuming more random values. Creation plays the nonpositional one-shot `engine/porazeni` through49e620; group deletion does not stop that one-shot. Native checkpoint group clearing removes/recreates named groups through the shared scheduler, while ordinary replay snapshots preserve complete group state without replaying creation audio.

## Producer and integration boundaries

`NativeElectricHurt({random,coordinateZ:-1,getPlayer,sounds,getTick})` exposes `groups`, `spawnEmitter(record)`, `stepGroup(id,tick,player)`, `remove`, `capture`, and `restore`. Register it with `NativeParticleScheduler` before initial named construction. The renderer is `await createElectricHurtVisuals(scene,{signal})`; call `update(manager)` and `dispose()` with the other scene visuals. The source effect needs a current hero only when created or updated.

Electricity47dcc0 creates class24 with `param1=16, flags=1` after a non-mode1 beam contacts the player and contact cooldown is zero. Damage20 and cooldown260 belong to that producer. It creates the effect even if the damage helper declines the hit.

Laser48b200 creates the same sixteen-mesh group with `flags=0`, selecting red. Both producers are now connected synchronously to the shared pool, including construction before contact cooldown assignment. Their integration regression checks the flags, count, rejected-damage path, sound and update phase. Scene rendering, disposal and replay/native-archive handling are connected. The shield producer is also connected at its source call point, with the color residual below retained.

Boss actor40b420's type4 shield contact also creates class24 with `param1=16`, after its own damage call and before resetting the boss state. That caller does not initialize the descriptor's flags field; choosing red/default0 without a captured caller descriptor must remain an explicit residual, not a claim that the caller writes zero.

Water-entry class25 is separate (4689f0). The death angel is also separate: `charact/angel/output.bin`, its own saved pose, frame progression and loop start, camera behavior, and sound events. Class24 does not replace or approximate those systems.
