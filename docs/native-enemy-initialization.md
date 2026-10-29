# Enemy reset dispatch

The final loop of40e5f0 calls40b420(actor,index,0) once for every actor, after
all actor reset/RNG draws and the boss/model helpers41d470 and408570. It does
not call the outer dispatcher40c800. Consequently frame advancement and AI
run once before the first normal update, but actor clocks, dispatcher yaw
normalization, culling, alpha fade, character/boss afterActor producers and
previous-player history do not run.

`NativeEnemies.initialize(player,{tick:0})` performs this deferred pass. Scene
integration installs geometry, bosses and other callbacks first, then invokes
initialize before initial scripts and snapshots. The same actor kernel is
used for normal updates. initialize is idempotent and refreshes the native
full-reset snapshot; it does not add a physics tick.

`enemy-initial-dispatch-emulated.json` captures23 original reset dispatches
across zero,1,2,4 and16 actors. Model/path leaf operations and40b420 itself are
captured boundaries, so that fixture proves dispatch ordering and frozen
clock/RNG state, not arbitrary AI behavior. Separate original-code enemy
kernel fixtures cover patrol, floor and other implemented paths.

The unseeded menu comparison adds stronger runtime evidence. With original
placements, definitions, models and initial scripts, all four actors' XYZ,
frames and clocks now match the captured native sample at tick666 exactly.
The previous implementation left both birds one animation key behind and
one bird about2.42 world units away. The subsequent seeded367-tick comparison
remains separate; its explicit preceding0..2-tick read window accounts for
non-atomic process reads and retains raw residuals. This is evidence for the
captured menu, not a complete unseeded campaign proof.

The later [patrol-admission correction](enemy-patrol-admission-port.md) also
preserves reset's blocked timer2. Its two skipped patrol queries allow the
authored elevated Boss1 path origin to reach the floor before the first
collision test. The initial-dispatch fixture above deliberately controlled
the actor kernel and did not establish this additional reset field.
