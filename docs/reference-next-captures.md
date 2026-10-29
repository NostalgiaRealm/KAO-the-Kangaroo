# Next original-game captures

Current scope after the campaign stop: reuse the complete native32 and CRP browser Boss1 captures (`native-boss01-complete32.md`, `boss01-complete-browser-native-av.md`). All three hits, recovery/death/celebration, map return and byte-identical completion saves are already recorded. The first-hit preparation narrative below is historical; it must not schedule another full fight as missing work. Matched-input timing/pixels/mix remain separate limits. See `representative-native-verification-audit.md` for the current bounded comparison priorities.

Prepared after the earned Normal Boss1 completion and clean restart. The jump
subset was subsequently executed after the parent released the GPU; see
`native-jump-controls32.md` and `evidence/reference/jump32-observations.json`.
The edge/ceiling cases remain planned. One32bpp Boss1 audiovisual attempt was
subsequently captured and stopped by its damage guard before any stun or hit;
see `native-boss01-capture-session32.md`. A later single radial attempt now reaches the first accepted hit at1024
with100health; see `native-boss01-radial-session32.md` and
`native-boss01-radial32-av.md`. At that first-hit milestone, full fight, subsequent recovery and browser audiovisual observations were unverified; the later complete captures above supersede those particular gaps.

## What is still missing

| Subject | Existing evidence | Missing observation |
| --- | --- | --- |
| Vertical jump | Current32bpp `jump32-tap4.json`, `jump32-held50-c.json` and `jump32-held216.json` record admission, source/target motion, local phase, delayed counters and collision latch | Every-tick apex/landing timing remains unmeasured; the4–5tick asynchronous observations are bounded samples |
| Forward/backward during jump | Current32bpp release/repress and reversal captures;275 exact cached-forward comparisons plus283 original-instruction counter/displacement cases | Direct motion-flag/camera-bypass operands, a stable nonzero reversal plateau and a complete native XYZ replay remain unmeasured |
| Jump admission/timeout | `player-jump-input-emulated.json`: sampler/reset and floor-producer cases | A naturally reached edge/landing with held/released Jump; actual admission/rejection and160-tick timeout, if the geometry permits remaining airborne long enough |
| Ceiling interruption | Original-instruction `player-animation-break-emulated.json` plus controlled triangle-world tests | A live native ceiling contact with `565fc8` and the graph transition recorded; a ceiling location must first be demonstrated, not manufactured by moving the player |
| Boss1 components | Historical `boss1-lure-anvil.json` and119-observation replay cover one stun/punch/recovery. The first32bpp attempt stopped on damage. The later `boss01-radial32-20261024` reaches stun and first accepted punch at1024 with100health;30seconds of actor/shadow/HUD/video and isolated48kHz audio are retained | The historical first-hit capture stops there; later full32 and CRP captures cover subsequent cycles/recovery and corresponding visual stages. Matched-input pixel/mix timing remains unverified |
| Complete Boss1 | Earned browser run `earned-boss01-course1` has three accepted hits, no damage, normal exit and durable save | Complete native32 and isolated CRP browser fights are retained with equal completion saves. Reuse them; independent input trajectories do not establish matched-input AV parity |

The older `jump-tap-4.json`, `jump-held-50.json` and Boss1 captures predate the
launcher32bpp switch. They remain valid bounded numeric observations, but are
historical16bpp images. The five `jump32-*` cases use the current32bpp mode.
The current visual baseline is documented in `reference-environment.md` and
`evidence/reference/32bit-runtime-mode.json`. No pixel parity claim follows from
a matching controller trace.

## Runtime and preservation

Use only `.local/reference/prefix`, the original-disc clone, with the verified
Wine11.15 runner and D7VK wrapper. The launcher-selected `BPP=32` must remain;
width/height stay640×480. The existing wrapper's internal2560×1440 rendering
override is part of the reference configuration. The port remains full color
and its audio device rate remains unrestricted.

Before each run, hash and back up the clone's `current.sav`, `kao.ini` and any
named save that will be replaced. Run `python3 tools/reference_runtime.py verify`
to check all21 protected original files. Record whether an absent clone save was
absent rather than creating a fictitious backup. Never write the original
installation/prefix, genuine browser profile or its durable save records.

The prepared Boss1 input fixture is the **unchanged actually earned Level6
current/Slot6 bytes**:1244bytes, SHA256
`322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b`.
It is exported to `evidence/reference/boss01-earned-slot6-current.sav`, with
provenance in `next-capture-plan.json`. Only after runtime handoff may it replace
the clone's backed-up current save. Continue→world map→Boss1 remains ordinary
native UI. This is a reference fixture using browser-earned progress, not
native-earned campaign completion. The newer genuine browser current/Slot7
SHA256`fb91ee320ff81b191eec7b1f967e38398afd6df7d013144614fea040be538413`
must remain untouched.

For jump observations, use an ordinary New Game→Normal first-level start and
verify the actual starting floor/pose before each case. A restart is preferable
to silently reusing a displaced or airborne state. No pose or process-memory
writes are part of the plan.

After the parent releases the GPU, launch the contained host-display desktop:

```bash
DXVK_CONFIG='dxvk.maxFrameRate = 30' python3 tools/reference_runtime.py launch --desktop 640x480 --label jump-controls32
```

Do not use `--contained`/Xvfb (presentation failed on this host), filesystem
tracing, a debugger, or SIGSTOP during timed movement/audio. Verify the owned
window is640×480 and active before sending keys. Read display globals
`4d344c/4d3450/4d3454` as640/480/32 and retain the D7VK requestedX8R8G8B8 and
actualB8G8R8A8 log. All keys must be released on focus loss, death, scene change,
clock rewind, excessive observation gap or timeout.

## Player trace fields and cases

The machine-readable field map is in `next-capture-plan.json`. Source references
are `docs/native-player-phase.md`, `docs/native-player-direction-delay.md`,
`docs/native-player-animation-break.md` and
`tools/native/emulate_player_jump_input.py`.

Capture the following together: world tick; live/draw local phase; sampled
mask; effective forward/backward/turn/strafe/Jump inputs; delayed forward and
backward counters; source/target animation and frame; XYZ/yaw; prior-quarter
XYZ; ground flag/normal/material/face pointer; admitted/previous Jump and start
tick; air/ground/gravity counters; stationary/grace flags; forced ground;
ANIMBREAK; health/lives; camera and display mode. Preserve raw integers,
including signed jump-start−1; do not convert flags to speculative labels.

`tools/native/capture_player_controls.py` now implements the bounded stationary
cases with54 fields (the49 planned fields plus cached speeds/displacements and
yaw step), scheduled XTest transitions, active owned-window and process guards,
current D7VK format proof, retained crossed-tick samples and unconditional key
release. It waits without input for ordinary idle gestures to return to stop.
`tools/measure_reference_input.py` remains the historical one-hold sampler; its
older minimal trace is not equivalent to the new field coverage.

1. Settled stationary baseline, Space held4ticks, release; observe through
   landing. Repeat with Space held50ticks. These refresh the prior vertical
   baselines with the new fields.
2. Space held; add Up after takeoff for16ticks, release Up for16ticks, repress
   for16ticks, release all and observe landing. Record actual effective input
   changes, not merely requested XTest timestamps. This targets direction
   decay/repress, including the native possible17 counter value.
3. Repeat with a short Up→Down reversal and with turn-only input. Keep the
   travelled distance within the observed clear floor. A stationary jump does
   not prove the release/reversal behavior.
4. At a separately documented ordinary reachable edge, test a late Space
   press and held Space through landing. The exact admissible window follows
   observed `airFrames`, walkable grace and local sample phase. Do not label a
   requested wall-clock delay as a native admission boundary.
5. Only if a safe authored ceiling is identified, hold Space into it and
   capture latch565fc8, source/target animation and velocity through release.
   If no such location is reached, retain this as unmeasured rather than
   injecting a ceiling or moving the player.

The sampler should read tick before and after each record and retain/reject
cross-tick rows explicitly. This reduces torn observations but does not make
separate `/proc/PID/mem` reads atomic. Retain all input event times and tick
gaps; do not interpolate away missed ticks. The native8ms logic runs several
times per30fps presentation. FPCW007f gameplay and027f main-trig initialization
remain the measured arithmetic baseline.

## Boss1 view and audio sequence

Begin with a fixed entry view around native tick500, recording player/actors,
camera/projection/fog/display mode and HUD. Use
`tools/native/capture_reference_view.py --scene boss.01` for a still; its brief
owned-process stop is allowed only outside the timed audio/control interval.
Its screenshot is the last presented frame, potentially up to one presentation
interval older than the stopped logical state. Keep that distinction in every
comparison.

For the first cycle, adapt the already successful external observed controller
in `tools/observed_boss01_controller.mjs` to native XTest input and read-only
actor records, using the original-native coordinate reflection explicitly.
The prepared adapter is now `tools/native/capture_boss01_first_cycle.py`; its
offline guards,162-observation controller comparison and runtime invocation
are in `native-boss01-capture-tool.md`. Its first Wine attempt is retained in
`native-boss01-capture-session32.md`: damage guard at722, no stun or hit. It
does not install the clone save or launch it.
The browser driver itself cannot operate Wine. The older
`control_reference_target.py --lure-anvil` waits too long beneath the anvil and
lost health; it is historical evidence, not the recommended full-fight route.
Record ordinary lure→arm→dodge→stun→punch→recovery. Stop after the first accepted
hit for inspection. `measure_reference_enemies.py` already records the needed
boss/anvil record fields, shared hit/lock state and camera basis; its1000sample
limit requires a separate bounded sample segment for a longer cycle.

Capture the boss body/texture/shadow, anvil height and impact, player punch and
damage overlay if one naturally occurs, hit HUD and recovery. Source
`world/boss.01/misc.def` selects music track7. `charact/boss1/sound.def` lists
`misk`, `kapstep`, `mishands` at original animation cues. These establish what
to listen for; they do not prove audible timing, mixing, panning or waveform
equality. Match a browser capture on its exact tested bundle and ordinary
entry/controls, accounting for current native-state observations rather than
forcing identical wall-clock input timings.

The host's2026-10-24 read-only audio preflight reports PulseAudio on
PipeWire1.6.9, a stereo48,000Hz default output, and available output monitors.
FFmpeg's installed Pulse demuxer supports explicit `sample_rate`, `channels`
and wall-clock initial timestamps. No Wine/audio recording was started by
that preflight. The default source is a hardware capture input, so it must not
be used implicitly for game capture.

The later Boss1 attempt verified this isolation method: create a temporary,
uniquely named game-only null sink before Wine launch and pass its name through
`PULSE_SINK`. The exact cloned game PID's stereo48kHz stream attached to that
sink; desktop defaults stayed unchanged. Its explicit monitor supplied the
30-second recording. After normal Wine exit, only the created module was
removed and its sink/monitor disappearance verified. Provenance is in
`evidence/reference/boss01-av32-audio-routing.json`. Repeat the ownership and
stream checks for any future run rather than reusing the removed sink name.

The installed FFmpeg supports both the X11 window-ID and Pulse input options
below. At capture time inspect `pactl list short sources` and select the actual
Wine output monitor, excluding microphone input. A monitor may include other
applications; retain that limitation or use an identified game-only route.
The following remains a future bounded command template; use a fresh output
name. The exact executed30-second command and timestamps are retained separately
in `boss01-first-cycle32-av-recording.json`, indexed by
`boss01-first-cycle32-av-verification.json`. The actual Pulse demuxer delivered
16-bit samples, converted to float storage; that conversion adds no precision.

```bash
ffmpeg -hide_banner -n -f x11grab -window_id "$KAO_WINDOW_ID" -video_size 640x480 -framerate 30 -draw_mouse 0 -i "$DISPLAY" -f pulse -i "$KAO_MONITOR_SOURCE" -t 20 -c:v ffv1 -level 3 -c:a pcm_s16le "$KAO_UNIQUE_CAPTURE_PATH"
```

Retain raw capture timestamps, actual audio sample rate/channels, video frame
rate, encoder command, native field trace and a same-clock event marker. Audio
capture can add load and monitor latency; inspect tick gaps and make no exact
audio/video synchronization claim without a measured clock alignment. Do not
cap browser audio to the native22050 mixer configuration.

If the first cycle is stable, a separate bounded full native fight may use the
repeat controller and ordinary UI. It needs all three hits, death/celebration,
normal exit and resulting map recorded to claim native fight completion. A
single accepted punch remains a component observation.

## Finish and evidence boundary

Release every owned key, exit the original normally and verify only owned
clone processes are gone. Restore the exact prior clone save/INI bytes (or
prior absence), retain BPP32, refresh the21-file preservation report and record
before/after hashes. Hash new images/video/traces and preserve failures as well
as successes. Keep the earned browser profile unchanged; a safely UI-paused
owned page may remain lifecycle-frozen, as in the16502 Boss1 AV handoff.

At this capture plan's preparation the next earned stage was level.08,index7.
That stage has since completed on frozen0u. Durable Continue/Slot8 migration
toBJtlFwMf and ordinary Level09 entry are now verified separately in
`level09-playthrough.md`. Native fixtures and offline planning do not advance
that earned campaign.


An independent C4 browser first-hit AV capture now exists (338lossless frames,
actual isolated48000Hz output). It follows the same controller strategy from
the same earned Level6 save, but reaches its stages at different ticks and
poses. Use it for corresponding-stage inspection, not synchronized pixel or
waveform scoring. The clear missing boss-head HUD triggered a separate source
correction. Full native fight/recovery and matched-input AV remain pending;
see `boss01-browser-native-stage-av.md`. Do not rerun the successful native
first-hit capture merely to regenerate these existing artifacts.
