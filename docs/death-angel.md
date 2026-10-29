# Native death body and angel

The separate death angel is reconstructed from the shipped executable and the
original `charact/angel/output.bin`. It is not a particle group. No replacement
art, color-depth restriction or audio output-rate restriction is introduced.

## Evidence

The executable SHA256 is
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
`tools/native/emulate_death_angel.py` executes original x86 instructions through
Unicorn with runtime FPCW `007f` and the independently confirmed main sine-table
initialization at `027f`. It writes `evidence/native/death-angel-emulated.json`:

- 1,080 ordinary/vehicle angel sequence states, including original death clock,
  activation, saved-position root displacement, opacity, render calls and audio
  calls;
- 33 hurt-opacity, death-mode, loop-seam and render-pass cases;
- 32 ordinary dead-body root cases;
- 80 angel root cases during the hero's cross-animation transition;
- four original camera-origin queries, covering active/inactive angel and abyss
  rejection.

These are bounded original execution fixtures, not a complete native level
replay. GPU and sound output calls are intercepted, original asset tables are
supplied to the model and cue functions, and unrelated hero rendering is
intercepted. The two long sequences isolate the angel from ordinary body
movement. The body/root and transition-root cases cover those omitted inputs
separately. Full floor geometry and render output are covered by separate tests
and browser validation, not by this fixture.

Relevant exports are `0046a7b0`, `004644c0`, `00414910`, `00464b90`, `004695f0`,
`0046bfc0`, `0045ada0`, `00460600`, `0046d050`, `00426eb0`, `00428650`,
`00429810`, `0045f4b0` and `00469380` under `evidence/native/pseudocode/`.

## Clock, pose and camera

`46a7b0` advances the death clock every 8 ms. At its fourth-tick boundary, ordinary
death activates the angel when that clock reaches four times the configured
DeathAni frame count. The supplied `falldie` has 41 frames; with death beginning
at tick zero, activation occurs at tick 164 with deathTicks 165. Ordinary death
starts angel frame zero. The original angel has 89 frames and loops from frame
30. Fatal vehicle detachment selects death mode 2, clears hero pitch/roll and
starts angel frame 30 on the next fourth tick. It does not itself force an
immediate unblended DeathAni transition.

The angel saves the hero's position and yaw at activation. Its root displacement
then uses the current hero yaw and moves this separate saved position. During a
hero transition the root sample inherits the hero's transition weight from
`4644c0`; the rendered angel always blends adjacent keys by the logical quarter
tick. This distinction is observable immediately after fatal vehicle detachment.

Until activation, ordinary dead-body root movement continues. DeathAni selection
sets rootScale zero for its five-frame transition; transition completion restores
one. The ordinary floor/gravity pass continues while dead, but the movement
sphere is skipped. Nonzero death modes skip that floor pass. The integration
retains `previousPosition` before either root update, including vehicle early
returns. Surface damage that kills during movement starts the death clock in
that same logical tick.

The camera's smooth angle target increases toward a half turn over 720 death
ticks. The existing 256-unit signed-angle approach still applies. Once active,
`46d050` returns the angel position plus the configured target/origin heights,
bypassing ordinary abyss and kill-zone rejection. The orbit still uses current
hero yaw. The later camera height-zone pass in `426eb0` continues to test the
hero position. Native checkpoint/player reset clears activation and death mode,
but does not restore an old active angel or erase the inactive saved pose/frame
storage.

## Rendering and sound

`4695f0` fades the ordinary body to zero over 480 death ticks. Ordinary angel
alpha is capped at 128; its hurt-opacity multiplier shares the original 70%
middle plateau. Mode 2 hides the body and gives the angel fixed alpha 128.
`46bfc0` draws the angel only in the ordinary pass, with saved yaw, original
normal lighting, unit scale and normal alpha blending. Depth writes remain
enabled, inherited from the character pass in `448d60`. Drawing the angel
suppresses the ordinary hero shadow. Look visibility uses the same native
less-than-29 threshold as the hero.

The angel observer has near/far ranges 0/100000. Original `charact/aniolek` cues
are authored at frames 6 and 16. Its nonzero interpolation duration makes
`45ada0` select the next frame, so the cues fire at current angel frames 5 and
15. Mode 2 begins beyond those cues. The original calls the hero observer first,
then the angel observer; active angel audio is observed even with zero alpha.
Player reset does not stop an already playing angel cue or erase observer
history. Full audio reset remains the world lifecycle's responsibility.

## Runtime contract and validation

`createDeathAngelVisuals(scene, player, {signal, sounds})` returns
`{controller, object, update, dispose}`. Assign its controller to
`player.deathAngel`. `NativePlayer.update` owns the before/after hooks; callers
must not invoke them again. The renderer creates a deferred sound observer:
call `player.deathAngel.scheduleSound(tick)` immediately after the ordinary
hero sound observer, then update the visuals after the hero pose. Use
`visualState.heroShadowVisible` for the hero-shadow gate. Renderer allocation,
abort cleanup, repeated disposal, hide/reveal and original animated geometry
have focused tests.

`tools/validate_timing.mjs` includes the real player and angel assets, body root
scale, saved position, alpha, camera and both observers in the first scheduling
fixture. Seven schedules (125, 30, 60, 120, 144, 240 FPS and bounded irregular
delays) compare 2,000 state samples and sound-event hashes each. This establishes
clock independence, not native audio hardware or complete gameplay parity.

Reproduce from the project directory:

```sh
re-python tools/native/emulate_death_angel.py /path/to/original/kao.exe
node --test tests/death-angel.test.js tests/death-angel-integration.test.js tests/timing.test.js
node tools/validate_timing.mjs
```
