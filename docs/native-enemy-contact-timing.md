# Ordinary enemy contact before the shrinking state

The Level09 audit found a concrete port omission in `NativeEnemies.stepActor`:
the original contact prefix runs before the state switch, while the port only
called it inside the non-death branch. Original state6, produced by a completed
glove hit, remains eligible for contact while shrinking. State5, used by an
ordinary melee defeat, and state255 are excluded. This is preserved original
behavior; surprising contact after a glove hit is not evidence of an original
defect.

The prepared Level09 scene contains three Normal-enabled ESKIMOS placements,
plus penguins, a snowman and eagles. It contains no seal/foka placement. This
fixture uses `ESKIMOS0`, `ESKIMOS2` and `ESKIMOS3`, their authored initial path
positions/yaws, the shipped ESKIMOS definition and its original model bounds.
Inputs and binary/table hashes are stored in the evidence.

## Executed boundary

`tools/native/emulate_enemy_contact_timing.py` executes these original endpoints:

- `40f150` sets actor state6 and no-respawn1, as called by glove completion.
- `40b420` advances target/source frames on substep0, queries the motion count,
  tests contact, dispatches the actor state, updates animation, then decrements
  each nonzero cooldown up to twice.
- `407b50` and `466840` test player samples at Y+64 and Y+100 against the actual
  current-frame local bounds. Negative reach−16 tests deeper contact. The
  actor's shrinking scale is not applied to this bounds query.
- `463690` executes the real accepted/declined damage gates. All cases begin at
  health100 and tick1000; last-damage0 admits the20-point hit, while999 declines
  it through the normal248-tick immunity window. No damage result is injected.
- `421b70` executes its real ordinary-actor no-sound branch. Its call still
  follows the damage attempt.

For an admitted contact, the measured order is particle8 at native playerY+64,
actor contact cooldown50, actor ordinary cooldown+100, shared contact counter260,
damage attempt, contact-sound helper, and then state6 shrink/model visibility.
Both actor cooldowns have fallen to48/98 at the end of the update. A declined
damage attempt still produces the particle and sets those counters; health and
last-damage time remain unchanged. Flags stay3. A small initial scale0.125 still
uses the same unscaled frame bounds before shrinking.

An actor contact cooldown1 or2 suppresses the current contact and reaches0 at
the tail. It admits the following update, rather than admitting contact in the
same update as decay. The shared contact counter, zero attack power and clearly
outside positions independently suppress contact. Substeps1–3 retain frame0;
substep0 advances the queried frame before contact.

## Baseline and correction boundary

The original fixture contains43 cases and47 updates, including25 damage calls.
`tools/compare_enemy_contact_timing.mjs` compares the real port contact geometry,
damage routine, actor lifecycle, flags, frames, health/counters and call-order
snapshots in both native and reflected-Z conventions:94 comparison rows.

`evidence/native/enemy-contact-timing-before-fix.json` preserves the original
port result:58 exact and36 differing rows. All differences are state6. In34
rows the port omitted an actual contact, including the original declined-damage
side effects; two outside-bound rows differ only because the port skipped the
query. Ordinary state1 controls and excluded state5/255 match. The bounded
correction is to move the existing contact call after the initial frame/source
bookkeeping and before lifecycle/state dispatch. The contact predicate itself
already excludes exactly5/255 and needs no state6 exception.

After that narrow runtime correction,
`evidence/native/enemy-contact-timing-comparison.json` records **94/94 exact
rows**, with all43 cases/47 original updates retained. The three focused tests
in `tests/enemy-contact-native.test.js` pass; the captured output is
`evidence/native/enemy-contact-timing-focused-tests.log`. This confirms the
bounded contact ordering and geometry/counter behavior above, not a complete
enemy/controller or live fight match. The before-fix evidence remains intact.

The initial comparator attempt failed because its inert boss adapter omitted
`beforeState`; that setup error is retained in
`enemy-contact-timing-comparator-setup-rejected.log`. No native capture was
repeated for that JavaScript adapter repair.

## Limits and reproduction

This is an original-code component comparison, not an observed Level09 fight.
It executes the glove-defeat endpoint, not glove flight or target acquisition.
Patrol/chase movement, visibility admission, map floor, model/particle output
and the damage HUD callback are controlled leaves. Damage is nonlethal and the
player is unattached. The shared global cooldown is explicitly decremented
between the two-call cases; its outer-dispatch lifetime is not newly proved.
Both contact sample heights read the same model bounds in the original; the
port caches that box once. The comparator therefore compares sampled
motion/frame/scale/box values rather than claiming identical query counts.
No native window, browser, original save or earned progression was changed.

```sh
nice -n 10 re-python tools/native/emulate_enemy_contact_timing.py '/path/to/original/kao.exe'
node tools/compare_enemy_contact_timing.mjs evidence/native/enemy-contact-timing-comparison.json
node --test tests/enemy-contact-native.test.js
```
