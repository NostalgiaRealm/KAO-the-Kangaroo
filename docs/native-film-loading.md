# Film collection loading and configuration

This is bounded static inspection of the supplied disc executable, SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
It supplements the retained timing audit in `native-cinematic-transitions.md`.
It is not a new native audiovisual comparison.

## Original sequence

`45c740` loads every authored shot before the first shot begins. The branch at
`45c8e7` tests whether the destination is the first record (`55b2d8`). Only
that record calls the full scene loader `451a30`. The full loader calls
`45b0b0`, which calls the scene settings reader `45b770` at `45b12c`.
Subsequent records call only map `4549c0`, camera `428ac0` and named-particle
`475260` loaders before their cutscene models. Their `misc.def` settings are
not read. Each shot retains its own camera, cutscene actors, named-particle
records and the FOV from `order.def`.

`45c630` increments the shot index, selects its cached record, replaces the
projection, copies its named-particle/camera-related tables and selects its
camera data. It has no scene-file load, settings reader or music replacement.
State15 in `44aad0` then calls `443340` for an intermediate cut, resets the
shot clock and adjusts the timer by the accumulated authored durations. This
reset clears active particle groups/sound emitters and recreates the shot's
initial emitters; it does not recreate the process-owned sound pool or replace
the soundtrack. The final shot takes the film-completed branch instead.

This exposes a visible configuration error in the previous browser path:
intro shots2–8 independently read fog RGB255/255/200, min6000/max7500. The
original retains the first shot's RGB50/243/200, min2500/max10000. Its first
sky/sun configuration also persists. The later outro `sound_track=11` values
are unused; track81 remains selected, as track80 does throughout the intro.

`evidence/native/film-loading-static.json` records all supplied per-shot
configuration differences, asset hashes, and instruction-file hashes.
The retained instructions resolve direct import thunks for readability.
Reproduce with:

```sh
re-python tools/native/export_film_loading.py '/path/to/original/kao.exe'
```

## Browser loading boundary

`OriginalScene.load` accepts `deferActivation:true` and `filmConfig`. Deferred
loading builds local rendering/particle state without attaching to the live
sound pool, running initial enemy/script dispatch, or starting named autoplay.
Constructor particle cues remain in that scene's local sound queue. The
synchronous `activate()` migrates those cues to the existing process runtime,
runs initialization once, and starts autoplay. Prepared sounds include these
constructor cues. Ordinary scene loading retains its existing automatic
activation and deferred-player-initialization behavior.

`PreparedFilmCollection` stages the full sequence with the first shot's
configuration, then transfers ownership of each selected scene with `take`.
It never activates scenes itself. The caller resets active scene sounds,
disposes the previous shot, activates the new one and resets only the local
shot clock. It must preserve the soundtrack, process audio runtime and shared
enemy/glove history across cuts. Leaving the film disposes all unused shots;
failed or aborted loading disposes every partially prepared scene.

Six focused source checks in `tests/film-collection.test.js` pass: settings
inheritance/ownership, failure cleanup, cancellation cleanup, real native
audio-pool isolation until idempotent activation, and two post-cancellation
allocation cleanup cases (one using actual `OriginalScene.own/dispose`). A
cancelled non-abortable image decode can allocate after immediate disposal;
the in-flight scene is disposed again once its loading operation settles.
These checks do not establish
browser memory/performance, GPU compilation, audio synchronization or native
pixel parity. Integration and its browser evidence are recorded separately.

## Cut bootstrap timing

The old shot's tail check at `44b402` requests state15 and skips its ordinary
update. It does not dispatch the new shot inside that same outer invocation.
On the next outer invocation, state15 selects the cached shot, resets its
clock and changes the timer origin to the previous film origin plus the
completed authored duration. Execution then falls through `44b247` to
`44b263`: the new shot's tick0 is dispatched and rendered immediately, before
the timer-wait loop at `44b2b1`. An additional8ms wait after selecting the shot
would therefore add an unauthored delay at every cut.

`tools/native/emulate_film_cut_bootstrap.py` executes the original state15,
`45c630`, clock reset `448490` and timer routines. It replaces the remainder
of the full `443340` reset with its clock-reset subsequence and records the
logical/render callees without executing their bodies. All four cases (timer
overshoot0/1/5/20ticks) preserve the accumulated origin, dispatch tick0 and
render before any next-tick wait. `evidence/native/film-cut-bootstrap.json`
retains the traces. This establishes the control-flow/timer boundary, not
complete native rendering or the full reset implementation.
