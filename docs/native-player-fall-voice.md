# Original falling voice

`00461220` loads `engine_fall`, which is separate from the character's
animation sound table. The port was missing its producer. The original
`0046a7b0` prefix starts the positional cue when the target animation is
configured FallAni (`fly`), health is positive, the kill2 latch is clear,
and the player is not below the active sea. Source-only `fly` does not start
it. The point emitter uses near512/far1024 and does not loop.

`src/game/player-fall-voice.js` supplies this producer through the existing
managed sound owner. The player invokes it before movement and the quarter
animation graph, and before the camera sets this tick's kill2 latch. The
producer updates an active emitter's position each tick. It reads liveness
from the sound owner's active map, whose allocator owns admission/completion;
it does not invent a playback timer. The one-attempt latch prevents repeated
playback while the target remains `fly`, including failed/disabled creation.

Leaving `fly` stops an active cue and clears the attempt. Health≤0 or kill2
skips the entire block, including stop and position updates. Player/native
archive reset clears only the attempt, retaining the handle and live emitter.
Scene/audio cleanup owns destruction. Component replay retains handle and
attempt together with sound-owner state; native player archives omit them.

Main constructs the producer with the current scene's sounds/sea and preloads
`engine/fall`. The original asset is mono22050Hz,43520 samples (1.973696s).
That describes the input file. It adds no output-rate setting or cap; WebAudio
keeps the source content and the device's output rate.

The original evidence is `camera-kill-zones-emulated.json`:13 player-prefix
voice cases and nine original outer-dispatch steps. The fixture executes
the actual emitter metadata calls with journal writes captured; it does not
render audible sound. Five focused source tests compare those branch/action
decisions and also exercise managed completion, strict sea admission, real
player-prefix/camera order and real native archive reset. All five pass in
`player-fall-voice-integration-tests.txt`. The initial three helper checks are
separately retained in `player-fall-voice-tests.txt`; they are not additional
distinct integration tests. No full sound suite or timing sweep was repeated.

Production `index-Cw89kEZO.js` passes the one selected Chromium case in7.8s
(total; case6.9s). A controlled Level2 save and spawn-only override place Kao
on the previously observed first-stump support. All geometry, scripts, enemies
and systems remain production inputs. Ordinary forward input leaves support
at observed440; releasing input reaches `fly`. At530 there is one logical
emitter, one physical allocation and one running WebAudio source with positive
left/right gains,512/1024 attenuation radii and no loop. The source buffer is
mono and decoded at the device's48000Hz, duration1.9736875s; playback rate is1.
At542 the endpoint remains exactly fixed while targetY falls234units, health100.
There are no JavaScript or network errors. Evidence: `player-fall-voice.json`,
`player-fall-voice.png` and `Cw89kEZO-level02-fall-targeted-browser.txt`.

The first Level28 backward route never left its rear wall; a separate CPU
corridor reached lava too soon for the fall graph. Those rejected routes are
preserved. The first Level2 browser run reached the cue but asserted positive
WebAudio gain immediately when the scheduled source was created. Its retained
`player-fall-voice-start-pending.json` shows the source at its start time with
initial zero gains. The test now waits within its existing bound for scheduled
playback time and positive gains; no product source changed for that retry.

These are controlled integration checks, not earned progress or a recording
of speaker output. Complete native audio-mix comparison, physical-device
playback and full scene parity remain separate. No broad suite, all-scene,
Firefox, timing or live Wine repeat was run.
