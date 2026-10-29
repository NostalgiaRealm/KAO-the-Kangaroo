# Ceiling and failed-collision animation break

The original player uses `565fc8` as an `ANIMBREAK` latch. The previous port
returned ceiling contacts and solver success but never supplied that condition
to the animation graph. The shipped `anim3.def` line129 changes `jmp2` to `jmp3`
when this flag is present, even while Jump remains held. Thus a held jump into
a ceiling could remain in its ascent animation until its ordinary end.

`46acdc..46ae67` establishes the gate and lifetime. Only an unattached, living
hero whose current animation permits collision reaches `423820`. Immediately
before that query, `46ad73` clears the latch. The actual contact callback
`469ed0` sets it for mode2; the caller also sets it when the solver returns0.
A later successful query without a ceiling replaces it with0. It is not a
queued contact waiting for the next animation update.

`45d6f0` maps the latch to mask`80000000`, the named `ANIMBREAK` entry at
`4dac08`, and leaves the latch intact. Sampling occurs at the independent
player-local wrap. Consequently a one-tick contact before that wrap can be
cleared by a clean intervening query. Attached vehicles, death and
`NoCollisionAnims` skip the query and retain the value. Whole`460600` reset also
retains it. Its initial PE/BSS value is0; native world archives do not contain
it. Component replay captures it separately.

A ceiling callback does **not** reset gravity velocity or the descending
latch. The old port's immediate velocity clamp has been removed. Solver
failure does clear the gravity velocity and `NoGndX` count at`46adb6/46ae21`,
and the existing collision adapter restores the previous position. Those
failure side effects now accompany the animation flag.

`src/game/player-collision-state.js` consumes the body result.
`TriangleWorld.move` reports `bodyCollisionRan` after its floor callback, so a
fatal floor hit retains the old flag rather than falsely treating skipped
collision as a clean query. `NativePlayer.sampleInputs` supplies the condition
to the existing ordered graph. `SceneEvents` saves `playerCollision` only in
component replay; native-world restore and `player.reset` retain the latch.

## Bounded original-code evidence

`tools/native/emulate_player_animation_break.py` executes the original
collision-call/gate slice, actual`469ed0` callbacks, complete`45d6f0` with
controlled key queries, complete`460600`, and complete`464b90` with the one
authored ANIMBREAK rule. Geometry is a controlled leaf here; the independent
`player-collision-emulated.json` tests still cover the original body solver.
The script uses measured gameplay x87 control word`007f` and does not launch
the original process or modify its files.

`evidence/native/player-animation-break-emulated.json` contains85 original
latch/gate/reset/phase steps and12 graph calls. All97 compare exactly in
`tests/player-animation-break.test.js`. The tests also exercise an actual
`NativePlayer` held jump against recovered `TriangleWorld` ceiling geometry in
both coordinate conventions, same-wrap versus delayed sampling, a transient
contact, failed-solver rollback, floor-damage query suppression and real
SceneEvents replay/native boundaries. The54-test focused batch also preserves
the existing native movement/jump and body-solver regressions.

The first harness run retained a translated generated callback stub after its
bytes changed. The one failing sequence is retained in
`player-animation-break-harness-cache-failure.txt`. Explicit Unicorn code-cache
invalidation fixes this harness issue; no runtime rule was changed to fit it.
The corrected focused report is `player-animation-break-tests.txt`.

This establishes the flag's original control flow and its production wiring.
It is not a live native ceiling traversal, full input-sampler comparison, or
whole-campaign validation. Separate jump admission/timeout and delayed
horizontal jump controls remain under source audit.
