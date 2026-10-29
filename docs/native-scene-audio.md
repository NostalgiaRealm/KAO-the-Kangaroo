# Bounded scene-audio validation

The audio audit corrected three observable rules: gameplay listens from Kao's
base position plus100Y and Kao's yaw; zone falloff still multiplies the per-voice
volume outside the zone; duplicate attenuation counts all allocated copies,
including the current sound, using each buffer's previous raw volume.

The source is the preserved original `kao.exe`, SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
`tools/native/emulate_sound_spatial.py` executes original code under measured
runtime FPCW007f, with the live original sine-table dump. No Wine, audio device,
or graphical runtime is launched by these fixtures.

## Listener and coordinate boundary

Both44bd30 and44bdd0 choose the hero globals578d24/28/2c and yaw578d1e when
55b07c (`denis.enable`) is nonzero. They add the double constant100 at4c7030 to
heroY using PC24 arithmetic. Otherwise they choose camera57d768/6c/70 and
camera yaw57d776. Eighteen original-code captures cover both entry points,
nonzero enable values, height rounding and yaw boundaries.

`nativeSoundListener` accepts prepared XYZ and the original yaw, retaining the
prepared Z reflection. `nativeSpatialSound` converts the relative Z once.
Shipped `0`/`false` values select the camera; the absent property defaults to
hero enabled. Inspection without a player instance also selects the camera,
a browser inspection adaptation. Gameplay does not use the follow camera as
the listener, including when the camera is displaced or looking elsewhere.

## Attenuation, volume and duplicate copies

49f750 writes emitter+4c.49f880 multiplies this user volume **after**49f060.
Emitter+44 is a separate fade value. Point and nonpositional sounds use that
fade. A zone uses it inside the box, but its outside branch deliberately returns
only `(far+700-distance)/(far+700)`. The final+4c multiplication applies to both
branches. For a zone[-1,1], far300, listenerX501, volume.25, the original output
is.125; the previous port returned.5. This correction does not invent a fade for
zone exits.

The physical table is **32 slots**, base5ccf98, stride0x24, end5cd418. A counted
copy has allocation+8 nonzero, matching sample+18 and previous raw volume+0c
strictly greater than the double0.1. Float32(.1) is slightly greater than that
threshold and counts. Playing+4 is not the field tested. The scan includes the
current buffer and the last slot.49f060 multiplies point volume by
`1-count*.02`;49f540 admits a new emitter only below seven counted copies,
but an already assigned physical voice bypasses that admission threshold.

The browser logical mixer retains raw volume per physical slot and updates it
in emitter-slot order. Sixteen original update batches cover newly created
copies, established copies, threshold crossings and zero user volume. The
fixtures also retain85 original falloff/admission cases and54 complete
49f750+49f880 volume updates. DirectSound polling/output and the millisecond
timer are captured boundaries; attenuation, counts, admission, fade and final
multiplication execute original instructions. Source comparison tolerance is
at most1e-7 raw volume; selected batch differences stay below6e-8.

## Allocation, virtual loops and scene lifetime

`NativeSoundPool` reconstructs the300 logical emitters at5e7d38, stride0x54,
and32 physical buffers at5ccf98, stride0x24. Constructors49e620/49e790 choose
the first inactive emitter.49db40 chooses the first free physical buffer.
A full physical pool leaves an admitted sound waiting, including a one-shot;
its source duration begins when it gets a buffer. The300-emitter limit reports
a concrete error instead of overwriting a live record.

49f880 first frees completed buffers, then removes inadmissible or completed
one-shot emitters, then updates active emitters sequentially. Out-of-range
loops retain their emitter and reacquire a physical buffer when audible again.
One-shot admission uses previous raw volumes and can reject a newly created
sound entirely. A zone constructor deliberately retains the reused emitter's
old near/far fields; point/nonpositional construction overwrites them.

Looping zone allocation uses the process counter5e3568, initially zero:
`offsetBytes=((counter&3)*512+counter%20)*4`, then increments modulo2^32.
This is deterministic and consumes no RNG. The browser converts this byte
phase using the reference mono22050Hz/16-bit format, without changing the
original WAV or device output rate. All shipped looping WAVs are longer than
the largest phase offset. Other sounds start at byte zero.

A source quirk matters at scene boundaries:49f880 can deactivate an out-of-range
one-shot without stopping its physical buffer. That orphan continues at its
last mix.49e9d0 clears only active emitters, so it does not stop such an orphan.
The browser preserves this behavior. The ambient counter and range residue
also survive clear. Explicit disposal still stops all browser output. Scene
owner records are detached after clear, and an aborted scene disposes only
its own emitters, so process-owned audio does not retain old scene closures.

`tools/native/emulate_sound_pool.py` executes original constructors, admission,
allocator, update, stop and clear. Only DirectSound COM/device completion,
timeGetTime and diagnostics are supplied by the harness. Ten scenarios retain
86 state snapshots and compare allocation/play/byte-seek/stop/release order,
including32-slot exhaustion, delayed one-shots, seven-copy admission, zone
phase cycling, virtual loops, orphan buffers and slot reuse. Floats use the
same bounded tolerance as the spatial fixtures; all discrete fields/call order
match. No original sound was listened to during these CPU fixtures.

## Deliberate timing normalization and Web Audio delivery

The original audio cadence is **not125Hz**.44bdd0 calls49f880 once before
44aad0's physics/render batch;44c71c/44c792 install that callback in4a78f0's
outer loop. Five original callback fixtures, with0/1/4/17/0 catch-up ticks,
prove the audio-before-physics ordering.49f880 uses elapsed unpaused
millisecond time for fades.

To meet the requested rendering-rate independence, `NativeSoundRuntime`
normalizes this to one8ms logical update before each physics tick, with the
listener sampled before movement. RAF never remixes or reallocates. The
unpaused world map uses the same8ms audio clock without physics. The original
implementation contract below intended paused/loading periods not to advance
that clock; later menu integration accidentally ticked gameplay audio during
ordinary pause. The2026-10-25 native32 observation and required menu-preview
exceptions are documented in `native-pause-audio32.md`; see the current fix
record for browser verification rather than treating this older paragraph as
a verified ordinary-pause behavior. Completion follows source duration and accepted
pitch from physical allocation. Browser onended callbacks are observations,
not simulation inputs. Source WAV durations are retained rather than shortened
to the original downsampled buffer's integral sample count.

`GameAudio.presentNative()` retains timestamped start/mix/rate/stop history.
A sound which starts and completes during one catch-up batch is still presented
from its original offset. The shipped702-sample `charact/tick.wav` regression
covers this31.84ms case with five ticks in a single presentation. Web Audio gain,
balance, rate and stop automation preserve recorded intervals. Late delivery
moves the presentation time origin forward rather than discarding the cue or
seeking away its beginning; this may add audible latency. Existing voices keep
their own time origin. This adaptation does not claim latency-identical output.
Past automation is compacted to a single baseline. Scene clear and per-owner disposal cancel pending active playback histories;
orphan histories remain eligible to finish.

Decode failures are isolated per voice. Still-live failed voices retry after
250/500/1000/2000ms of logical audio time, capped at2s. Their pending automation
is collapsed to current phase/mix, so a moving loop cannot retain minutes of
history or replay stale modulation after recovery. Failed completed one-shots
are reported and retired rather than retried indefinitely. A successful slow
first decode still retains its unpresented source interval; the collapse applies
only after an actual failure. These are visible browser error-recovery policies,
not claims about original successful disk I/O. A failed cached fetch/decode is
evicted only if it is still that cache entry. Replay epochs
prevent delayed decoding or old end callbacks from resurrecting a replaced
voice. Device output uses the source asset and browser/device rates.

Managed `NativeSoundEvents` submits commands immediately, before any physical
update, rather than expiring voices from cue creation. Component replay captures
the logical pool, physical playheads, emitter histories and phase counter;
restoring recreates physical state once at the saved offsets. Presentation
queues are derived state, excluded from that snapshot. Native world checkpoints
do not rewind these sound pools; full native world reset clears active emitters
through the existing reset path. Six controlled presentation schedules over
1000 ticks produce identical logical metadata and allocation command counts.

Historical integration contract (ordinary-pause/menu exceptions refined by
`native-pause-audio32.md`): attach `audio.attachSounds(scene.sounds)` immediately
after sound-manager construction; call `tickNative(listener,8)` before physics,
`tickIdle(elapsedMs)` only on an unpaused map, and `presentNative()` for output.
`sceneReset()` implements active-emitter clear; `stopEffects()` is a hard output
stop. `NativeSoundEvents.dispose()` removes only its owning scene. No old RAF
`dispatch`/`spatial` path should run alongside this managed path.

Resource checks distinguish immediate scene disposal from asynchronous output
settlement. The map becomes visible before `AudioContext.resume()` completes.
A completed short cue can still have a WebAudio source awaiting `onended`
while the context is suspended, even with zero native physical buffers,
emitters and owners. The CPU reproduction using the shipped31.84ms tick cue is
`evidence/native/audio-scene-disposal-reproduction.json`. This is presentation
history, distinct from a still-live native orphan buffer; neither should be
truncated just to satisfy an immediate output-node count. The repeated-entry
browser test retains the immediate snapshot and still requires zero graphics,
emitters and owners there, then allows at most3 seconds for a running context
and zero voices/physical buffers. It saves the settled snapshot even on
failure. The original failing immediate snapshots remain in
`gameplay-load-resources-before-settlement.json`; successful resumed settlement
must be established by the separate browser rerun, not inferred from this CPU
audit. No audio runtime behavior was changed for this test correction.

## Pan, frequency, gain and output rate

Existing60 original pan fixtures cover nonpositional, zone and point sources,
manual offsets, dead zone and DirectSound one-sided channel attenuation.
Existing27 frequency fixtures preserve49de80's integer pitch arithmetic. The
reference22050Hz is used only in that pitch conversion. Original source WAV
rates remain intact and `AudioContext()` receives no sample-rate constraint;
the browser/device chooses its output. A mocked96000Hz device regression checks
that no22050Hz output cap is requested. The real Chromium OfflineAudioContext
fixture also renders the shipped31.84ms tick cue at48000 and96000Hz. Per-tick
and five-tick-batch delivery both reproduce the complete decoded PCM exactly
(maximum source/channel/schedule residual0, no trailing audio). These are
offline rendering rates; the actual tested device context separately uses48000Hz.

Forty-eight finite49fe20/49df90 cases match the existing nonlinear slider and
integer DirectSound hundredth-dB outputs exactly. Unity gain exposes a Unicorn
x87 exceptional-case limitation: the inline `log(0)` sequence returns a64-bit
integer indefinite value on host x87, whose low32 bits passed to SetVolume are0;
Unicorn instead reports-10000. `verify_sound_gain_x87.c` executes the copied
original arithmetic instructions with007f and preserves this boundary evidence
in `sound-gain-host-x87.json`. No game behavior was changed to fit that emulator
artifact. Host sequence evidence is distinct from running the full game.

These results establish bounded source behavior. They do not establish audible
native/browser mix, native/browser device latency or audiovisual sync.

Reproduce:

```sh
re-python tools/native/emulate_sound_spatial.py
re-python tools/native/emulate_sound_pool.py
cc -O2 tools/native/verify_sound_gain_x87.c -o /tmp/kao-audio-x87
/tmp/kao-audio-x87 > evidence/native/sound-gain-host-x87.json
node tools/validate_audio_presentation.mjs
node --test tests/sound-listener.test.js tests/sound-spatial-native.test.js tests/sound-events.test.js tests/audio-cancellation.test.js tests/sound-pool-native.test.js tests/sound-runtime.test.js
```
