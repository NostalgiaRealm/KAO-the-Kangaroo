# Cinematic and recorded-demo transition masks

This audit covers the remaining callers of the already validated Denis mask.
It executes bounded original dispatcher branches from the verified original
`kao.exe` (`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`).
There is no new native-window or browser-pixel comparison in this note.

## Shipped CMA films

`45c740` reads `world/movies/{intro,outro}/order.def`, increments `55b2d0` for
each shot, initializes current-shot index `563d24` to zero, and sets loaded
flag `563d18`. `45c630` increments that index and swaps the already loaded
camera/actors. `45d190` is exactly `currentIndex == shotCount - 1`.
`45c520` reports the loaded flag only while stopped flag `563d28` is zero.
`55b1b4` is the `cma.file` setting read by `45b770`; a zero value makes the
remaining-camera query return minus one.

Before the ordinary logical update, `44aad0:44b345..44b415` checks only ticks
divisible by four. An active film queries `429e40`, which returns
`cameraFrameCount * 8 - 8 - globalTick`. Exactly zero requests state15 (next
shot or completed film). Exactly124 calls `457b10(124,0)` only for the last
shot. This producer has no separate Mask check; the normal render consumer
still has the existing configuration gate. It is not a duration parsed from
the second column of `order.def`: that column is the projection angle.

| Sequence | Shots | Final shot | Keys | Closing start | End |
| --- | --- | --- | --- | --- | --- |
| Intro | 8 | `movies/intro/intro-8a` | 86 | tick556 | tick680 |
| Outro | 4 | `movies/outro/outro-4a` | 481 | tick3716 | tick3840 |

Ticks here are local to the final shot. Intermediate shots never close the
mask. In particular, intro-3a is only120ticks long; applying a generic
last124ticks rule to every shot would cover an entire authored shot.

The first outro has a separate opening. State16 at
`44aad0:44aea6..44af3f` waits for the scene-request countdown, loads
`movies/outro`, clears the plain fade and then calls `457ad0(125,0)` when
Mask is enabled. The captured original call order proves that the opening
uses the post-load clock. Subsequent `45c630` shot swaps do not execute
state16. The ordinary `451a30` opening deliberately skips movie-prefixed
names; there is no equivalent first-intro opening in this path.

`src/game/film-transition.js` exposes two small adapters:

- `nativeFilmTransition(tick,{frameCount,index,count,active,cameraEnabled})`
  returns `{remaining,closeMask,nextScene}`. The remaining field is null when
  the quarter-tick/active gate skips the native query. `closeMask`, when set,
  is `{duration:124,model:0}`.
- `nativeFilmOpening(kind,index,{enabled})` returns
  `{duration:125,model:0}` only for outro shot zero with Mask enabled.

`main.js` now calls the tail adapter before the film's logical update and
passes `closeMask` to the shared presentation. Its existing end-of-dispatch
sample presents that request. The first outro opens only after loading and
projection setup, using the new scene's clock. `nextScene` replaces the
previous display-frame completion check: at remaining0 it starts the async
next load before incrementing scene time or running the old shot's ordinary
update. The loader immediately pauses the accumulator, preventing further
catch-up updates. This matches the source branch at44b402, which bypasses
4485b0 at the old shot's final boundary. Browser validation for this new
integration is recorded separately below when completed.

## Production browser validation

`index-j3DdxKEk.js` passed the unskipped eight-shot intro and all four outro
shots in Chromium on Linux, with zero JavaScript or HTTP errors. The intro
recorded25 closing-mask observations beginning at the source start556, no
opening mask and no intermediate masks. Its observed duration was57.964s,
including loading. The outro recorded57 first-shot opening/terminal frames,
no masks in shots2/3, and59 final-shot closing frames beginning at3716. Its
duration was82.780s, including loading; the authored timeline is81.920s.
Every served outro JSON matched the prepared original asset's SHA-256.

The outro test uses a fresh synthetic native-format save with boss05 selected,
the required coin totals supplied and EXTRA still locked. It appends the
existing original `vNext("")` action to boss05 initialization, bypassing the
fight. The real campaign transition plays the unmodified film, preserves the
stored save through every shot and commits/selects EXTRA only afterward.
This proves the ending integration and persistence boundary, not an earned
boss victory or campaign completion. Native audio synchronization and pixel
comparisons remain open. Six production platform/campaign regressions also
pass. The exact bundle, source snapshot and25 hashed files are retained in
`evidence/browser/j3DdxKEk-validation-index.json`; later actor-phase and
return-dispatch changes are excluded from that snapshot.

## DW2 playback is a separate retained subsystem

The supplied data contains nine `DEMWALK2` version4 recordings. The decoded
`demos.win/demos.def` lists only `level.15-1.dw2`, whose header has1409ticks.
`434880` copies its52-byte header, validates magic/version and returns the
authored level name. `437c00` decodes replay chunks and returns the header's
total ticks minus the current tick. That is not the CMA camera timeline.

When recorded playback is active (`5581a8`), `44aad0` dispatches `448b80`
instead of the ordinary player loop. After replaying a tick, remaining125
closes Denis125 if Mask is enabled, on any tick phase. Remaining2 stops the
replay, optionally invokes the exit callback, clears playback and requests
state6. For the listed recording, these boundaries are ticks1284 and1407.
The fixture supplies the decoded remaining count at `437c00`; it does not
execute all replay chunks or validate recorded gameplay.

Reachability is limited in this shipped executable:

- State2 builds `demos.win/<listed-name>` and loads it. The nonrelease launch
  path also accepts a DW2 filename; debug state8 replays a recorded file.
- The automatic menu path in `458a90` requires `5581e8 != 0`, menu flag
  `55ac60 != 0`, more than3750inactive timer ticks, and unpaused map mode0.
- The mapped initial `5581e8` is zero. Its direct PE instruction references
  are reads at4591af/459f46 and a write of zero at45a471. No enabling producer
  was identified. This is not a proof against every possible indirect write.
- Traversing the two shipped main/pause menu roots and their linked tables
  visits28tables/167records and finds no Demo commands2or6. Those handlers
  remain in `449b50`, but their presence alone does not make them a normal
  release menu action.

The browser currently has no DW2 decoder or recorded-demo mode. Connecting a
125-tick mask to ordinary gameplay or CMA playback would not implement that
subsystem. The retained playback path is documented separately; this audit
does not invent an attract-mode timer or claim it is enabled in the release.

## Evidence and reproduction

`evidence/native/film-transition-emulated.json` contains228original film
boundary cases,5outro entries,84DW2 tail cases, all12authored camera counts
and hashes, all9recording headers and hashes, and the bounded menu/global
reachability inventory. Actual `45c520`, `429e40`, `45d190`, mask setters,
and branch instructions execute; loading/output leaves are controlled.

Six focused tests compare every film decision to the original, enforce
first-outro/final-shot rules, and exercise the real transition presentation
under six display schedules. The late-producer test establishes that a
second same-tick sample presents a newly accepted close without moving time.
Existing mask tests separately validate the geometry, curve and completion.

```sh
re-python tools/native/emulate_film_transition.py '/path/to/original/kao.exe'
node --test tests/film-transition.test.js tests/transition-presentation.test.js
```
