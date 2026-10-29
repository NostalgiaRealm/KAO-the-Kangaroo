# Boss 3 ordered crossing geometry

The shipped `boss.03` scene contains the type3 flying boss. Its reset position is
the first authored path point, native XYZ
`[-25.398000717163086, 293, 474.55560302734375]`. The model placement's authored
angle is -108 degrees. These are scene data, not evidence of a completed fight.

## Original execution and correction

`tools/native/emulate_boss3_crossing.py` executes the complete original
`0041ea20` routine, including `00407a60`, `00466840` and the original integer
conversion. The executable SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
Runtime x87 control is `007f`, independently measured in the original game.
The harness loads the independently captured startup sine table from
`evidence/reference/native-sine-table.bin`; it does not regenerate that table
under runtime precision. The floor query and particle constructor are controlled
leaves. Predicate entry/local-coordinate hooks observe execution without
replacing the predicate.

The 632 cases cover two origins (including the authored initial path point),
six yaw indices, all four crossing stages, both sides of X/Y bounds, Z bounds,
and timer values -1/0/1/70. They record 1,254 executed predicates and 192 floor
queries. Inputs deliberately surround nominal local boundaries; the executable
decides which rounded world points are inside.

The source uses four ordered volumes at local Z offsets -96, 0, 72 and 96.
Each has X/Z extent48 and Y extent1024. Independent stage checks permit multiple
advances in one call. The final volume is tested twice by the executable; the
port evaluates this pure predicate once, with the same result. Completing it
changes to motion slot2/state0x27, clears the crossing stage, sets attack power0,
and queries floor mask1/above0 before the class46 impact producer. A floor miss
retains the input Y and still starts the fall at that Y+8.

The audit found one false acceptance in the previous port:
`origin1/yaw5734/stage0/local[-48, 0, 0]`. Native local X is
`-48.000003814697266`, just outside the inclusive -48 bound. The previous port
accepted it and started the 70-tick crossing timer. The retained pre-correction
comparison is `evidence/native/boss3-crossing-port-audit.json`.

`nativeFlyingCrossingGeometry` in `src/game/boss-flying.js` now preserves these
observed operations:

1. `41ea20` rotates the offset using the 8192-entry startup sine lookup table,
   with cosine read at the quarter-turn offset. It adds the actor position and
   **stores the float origin before subtraction**.
2. The model yaw conversion stores degrees as float32. `407a87` multiplies
   those degrees by float65535 and double1/360 under PC24, then truncates and
   masks the result. This differs from using continuous radians directly.
3. `407a6b` subtracts the stored origin from the player, storing each component.
   `466840` rounds each rotated product and each final sum/difference at PC24.
4. `407ab3` then applies inclusive bounds to those stored local components.

The canonical sine helper reproduces the retained table, including patched
quadrant values and the copied quarter-turn extension. Direct `Math.cos`
would differ from that table at some samples. This correction is confined to
crossing geometry; it does not change dive, takeoff or recovery arithmetic.
It adds no mutable state, RNG calls, clocks, archive fields or renderer work.

`tests/boss3-crossing.test.js` compares all632 controller calls and all1,254
intermediate geometries in both native and prepared Z conventions. All numeric
components and callback/control fields match exactly; signed zero is normalized
only for comparisons. A separate regression retains the formerly accepted
boundary and proves the old expression's acceptance.

Reproduce without launching the game:

```sh
re-python tools/native/emulate_boss3_crossing.py '/path/to/original/kao.exe'
node --test tests/boss3-crossing.test.js tests/bosses.test.js tests/flying-boss-floor.test.js tests/boss-effect-emitters.test.js tests/boss-particles.test.js
```

## Existing coverage and remaining scope

| Behavior | Evidence | Scope |
| --- | --- | --- |
| Ordered crossing geometry and knockdown | This original632-call fixture | Actual predicate and controller; floor/effect leaves controlled |
| Fall-floor misses and beam endpoints | `emulate_flying_boss_floor.py`, `flying-boss-floor.test.js` | Nine original crossing/floor calls with predicate forced true;96 original beam-tail cases |
| Shared-RNG debris producer | `emulate_boss_particle_producers.py`, `boss-particles.test.js` |96 original41f1f0 producer calls; contact/cloud/crossing leaves disabled |
| Debris47 kernel and rendering contract | `native-boss-particles.md` | Original particle kernels with controlled world/damage leaves; shared fixture also covers52 |
| Rain/impact producer wiring | `native-boss-effect-emitters.md` | Controlled original constructor/update boundaries and source-derived adapter tests |
| Falling, ground recovery, melee and dive phases | `tests/bosses.test.js`, existing pseudocode | Source-derived synthetic tests; no complete original trajectory fixture |
| Scene loading | `tests/browser/bosses.spec.js` | Controlled save-entry smoke test, not an earned encounter |

The dive's complete movement/turning trajectory, all recovery arithmetic, a
full native Boss3 fight, and native pixel parity remain outside this bounded
audit. No GPU, browser or Wine session was used for this correction.
