# Second boss: bounded original-code validation

`tools/native/emulate_boss2.py` executes the unchanged supplied executable in Unicorn at the measured gameplay FPCW007f. The verified live startup sine table is supplied unchanged. The boss2 model and its per-frame bounds come from the extracted original `charact/boss2/output.bin`; no synthetic attack box replaces them. The resulting evidence is `evidence/native/boss2-emulated.json`.

This is a bounded component proof. It does not launch Wine, replay a full native fight, simulate the map collision geometry, compare rendered frames, or establish a normal campaign route through this boss.

## Verified rules

The definition's boss type is1. Its animation slots are walk/attack→`walk` (41frames), secondary attack→`attack1` (35), missed result→`attack2b` (100), successful result→`attack2a` (25), player hit→`fallback` (170), death→`death` (90). The missing random slot remains−1.

- `41d470` sets required hits to2/3/4 for difficulty masks1/2/4. Other masks retain the previous required-hit global; they are not simplified to a new difficulty rule. Contact attack power is20/20/25 respectively, otherwise100.
- At the end of `attack1`, `41c010` tests whether shared player contact cooldown `00566998` is exactly zero. Zero selects `attack2b`, attack power0 and collision height130. Nonzero selects `attack2a`, normal attack power and height80. Both restart frame0, state32 and cooldown0. The port represents that native countdown with an absolute expiration tick.
- `41c1b0`, called by `40cca0`, accepts a melee hit only in state32, animation slot2 and frame<62. It also runs the original80-unit reach query, heading range, and12-unit close-contact override. A hit selects `fallback`, increments shared hit count and sets the shared hit lock. Equality with the required hit count queues death slot7; a missing death motion instead requests the source single-space exit destination immediately.
- `41c0e0` ends a recovery at `frame >= frameCount-1`, clears the hit lock, restores walk, normal attack power and collision height80. Hit recovery uses cooldown300; other result recovery uses the configured secondary cooldown, which is0 in the shipped definition.
- `421900` clears attack power during death, requests the player celebration once from frame49, and exits at frame88 (`90-2`) after setting state8. This is a source transition request, not proof of the surrounding campaign/archive behavior.

The two420-step `40b420` sequences start at the last `attack1` frame and hold the shared contact result fixed. The missed path returns to walk at step396; the successful path at step96. Animation frames, source frames, slots, blend state/speed, cooldowns and shared phase flags match exactly. Movement leaves are captured in these sequences, so they isolate the actor control/animation order rather than pretending to run the whole encounter.

## Recovered missing contact sound

The phase/controller comparison required no boss2 state correction. It did expose an omitted producer: `421b70` plays `charact/capatack` for boss types1 and6. The normal `40b420` path calls it after the damage function, following particle8; both `409dc0` contact paths call it after damage and before particle8. The call is unconditional after the damage request, including when the player's separate hurt timer declines the damage. Frozen contact `40c6a0` has no such sound call.

`NativeBosses.contactSound()` now represents that producer separately from `afterContact()`, which retains only the first-boss state transition `41e9a0`. `NativeEnemies` calls it at the corresponding normal/chase points. The event includes `soundPosition:null`: the native sound property constructor receives a null position pointer, so the main audio router must preserve this explicit nonpositional request. Other events without that property retain their previous position policy. The two source producers do not emit a second inventory/particle action or alter damage acceptance.

## Test scope and reproduction

The evidence includes187 phase cases:4 initialization,12 result selection,36 recovery,87 melee and48 death/progression calls. It also includes66 direct `409dc0` approach/attack-entry calls,8 normal/frozen contact calls,7 original sound-type dispatches and840 consecutive actor control steps. Direct approach cases execute original arithmetic, geometry and heading tests; world obstruction/visibility is controlled as clear. Model-information queries return the original model's frame counts/bounds. Audio, draw, damage application, path-return and transition leaves are captured and explicitly listed in the harness.

The comparison requires exact integer/state/animation/yaw outcomes. Direct approach positions have a declared absolute tolerance of1e−6 world units for oblique sine arithmetic; the axial cases match exactly. This tolerance is separate from the source phase/control proof and does not hide a measured full-route drift. Contact tests additionally check sound membership, nonpositional metadata, particle/sound ordering, declined-damage behavior and frozen omission.

```sh
re-python tools/native/emulate_boss2.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/boss2-native.test.js tests/bosses.test.js tests/enemies.test.js tests/combat.test.js
```

The supplied executable SHA256 is `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`. The harness reads it and never modifies or launches it.
