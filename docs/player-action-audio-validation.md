# Push and impact audio integration

Production `index-BJtlFwMf.js` (184 modules) adds the original `engine/push`
and `engine/impact` producers. Their timing comes from `0046a7b0`, separately
from the model animation sound table. See [native evidence](native-player-action-audio.md).

Push tests run after floor/water/displacement and before obstacles/body
acquisition. The loop uses the restored precommit box center, waits for a
finished animation blend, moves while the emitter lives, and stops when the
owner disappears or the probe blocks. Death and vehicle paths retain this
common producer. Player reset stops the live loop and retains its handle
value; component replay saves that handle, while native world archives omit it.

Impact compares the target NoGndX attribute after controls and after the
animation/ledge branch. It includes jmp4-to-fly and death transitions as well
as landing. Volume uses the original float32 counter multiplier and cap.
Source WAV rates remain22050Hz; they do not constrain device output.

The integration also corrects a pre-existing push commit order. Body return
restores temporary owner flags immediately, but final translation now follows
quarter input, graph changes and portal interpolation on all three player
paths. A release on that quarter therefore prevents an extra box movement.

## Source and controlled CPU evidence

The original executable fixture executes64 controlled dispatch cases covering
66 calls, plus12 reset/archive endpoints. Movement/input/graph and unrelated
leaves are controlled; this is not a native full-game input replay. The real
push rollback/commit and sound metadata routines execute with FPCW007f.

All132 compared dispatcher updates (both Z conventions) and16 loaded
reset/archive comparisons are exact. Four unloaded-model endpoints remain
explicitly native-only because NativePlayer construction requires a model.
Four focused native tests pass. Final integration/contact checks pass9/9;
three existing push-overlap and three vehicle-floor checks also pass. This
is19 distinct relevant checks across the recorded batches, not a broad suite.

`level23-action-audio-fixture-integration.json` records one controlled source
spawn beside cube350040, unchanged geometry/scripts/enemies, ordinary input,
100health and fall0 through501. Push is produced at361 and impact at488.
The final box offset is-33.33892059326172 on X. This is fixture preparation,
not earned Level23 progression or device playback.

Preserved intermediate evidence:

- `level23-action-audio-fixture-preparation.*`: initial Cw movement-only
  fixture, with its exact tool SHA recovered and verified.
- `level23-action-audio-fixture-released-during-blend.*`: the initial sound
  fixture released before blend completion and correctly produced no push cue.
- `level23-action-audio-fixture-before-tail.*`: both cues passed before the
  subsequent commit-order correction; superseded for current source validation.
- `player-action-audio-integration-initial*`: two tests passed and a vehicle
  observer incorrectly demanded live sound on the second, released tick.
  Its corrected selected check passed, followed by the final9-check batch.

## Browser observation scope

The selected Chromium case uses only a controlled Level23 native save and
spawn.position/spawn.rotationRaw[1] response override. Other scene fields are
asserted identical. Ordinary UI and keys perform the actions; closure/CDP
access reads scene and audio state without changing live gameplay.

The first attempt produced the push cue logically at378 and played its
48kHz-decoded loop at actual WebAudio time3.9573s (scheduled3.9547s). The
original obstruction had already stopped its logical emitter at392. Requiring
simultaneous logical liveness and delayed presentation was an invalid test
condition. `player-action-audio-simultaneous-clocks.*` and the matching
BJtlFwMf result/log preserve that failure. The corrected case records logical
production separately and requires actual playback time and positive gains.
This is WebAudio graph/metadata evidence, not a speaker recording or matched
native audible comparison. Final selected-case result is recorded in the
validation ledger and build archive index.

The corrected single Chromium case passes1/1 in8.3seconds (case7.4s), without
product changes or a rebuild. Logical push is observed378, audible scheduled
loop428, complete release457, jump descent513, logical impact553 and audible
impact603. Both source buffers decode at device48000Hz, mono, rate1 and
left/right gains1/1. The loop is true for push and false for impact. Health
remains100 through paused609; no script/network errors. The original cube
hits its authored obstruction during the longer playback wait, so the browser
proves blocked-stop followed by ordinary release; release-on-quarter semantics
are established by the native and focused integration fixtures above.

Evidence: `BJtlFwMf-action-audio-{browser.txt,results.json}`,
`player-action-audio.{json,png}` and `BJtlFwMf-validation-index.json`.
The pause screenshot was inspected. No other Chromium case, Firefox, timing
sweep, Wine session or broad suite was rerun.
