# Boss1 browser/native audiovisual stages,24 October2026

One isolated Chromium run on immutable `index-C4EJp4cE.js` reached the first
accepted Boss1 punch at observed tick814 with100health,2lives and no fall or
death. Ordinary Pause settled at822. This is a focused integration/capture case,
not a new earned campaign completion or full native audiovisual parity.

`tools/capture_browser_boss01_av.mjs` imported the exact earned Level6 storage
into a new empty ephemeral context, then used ordinary Continue, map entry and
keyboard input. Current/Slot6 were checked against native-save SHA256
`322bd96c2e869062b1d8f46ead134e384f61bdacb61261dbcf71621cd120e47b`.
The successful native Python radial controller ran unchanged through a JSON
bridge; CDP inspected scene state without changing it. No scene, player, actor,
clock, hit count, checkpoint or audio hooks were injected.

The first launch,attempt a, stopped during scene loading because the capture
script accessed a temporarily null player state. It produced no captured
gameplay/AV and cleaned up its owned browser and sink. Its tool copy and failure
remain. Adding the existing nullable-state guard allowed attempt b to proceed;
no product code changed for either launch.

## Captured scope

The independent browser used640×480,DPR1 and SwiftShader. Its actual WebAudio
context and private stereo Pulse output were48000Hz; the game received no
sample-rate override. FFmpeg recorded only the explicitly owned sink monitor,
after checking that every routed output belonged to the new browser process
tree. The capture contains29.9893125seconds of PCM16/48000Hz stereo and338
lossless PNG frames spanning5.981734seconds. Median frame gap is16.678ms;
the maximum380.890ms includes the paused lead-in. It is not physical-display
or high-refresh validation.

The308 gameplay observations have a maximum five-tick gap, with no browser or
network errors. The browser/FFmpeg closed, owned temporary sink was removed and
desktop default output remained `debian_speakers`. The live Level09 page was
separately paused and lifecycle-frozen during capture, then thawed at exactly
the same8133 state. It retained its original BJ build and genuine profile.

| First observed stage | Native32 tick | Browser C4 tick |
|---|---:|---:|
| Settled starting observation |145|125|
| Chase |478|283|
| Anvil armed |633|452|
| Boss stunned |812|618|
| First accepted punch |1024|814|

The same controller strategy does not produce synchronized inputs: observation
cadence, start tick, keyboard delivery, boss patrol phase and subsequent camera
path differ. These are corresponding stages, not matched poses. No timing,
pixel-error or waveform tolerance was adjusted to fit the recordings.

## Comparison and concrete finding

`tools/analyze_boss01_stage_av.py` reads only retained artifacts. Its contact
sheet selects native frames using recorded wall time minus the FFmpeg video
input epoch, and browser frames nearest each observed stage. Capture and
presentation latency are unmeasured, so the selected image can precede a state
change. Both views retain source scenery, characters, snow and the ordinary
inventory, but pose/camera differences prevent attributing every visible
shape, shadow or framing difference to the renderer.

One omission is independent of those trajectories: native Boss1 draws three
bear-head HUD icons, decreasing to two after the punch. C4 draws none.
`src/hud.js` did not load the prepared `misc/bosses` textures or receive the
boss hit count. The separate original HUD routine is being used to establish
the correction; the C4 recording remains the unmodified before evidence.

Audio contains nonzero stereo output. Full-recording RMS is−15.49/−14.99dBFS
native and−20.77/−19.58dBFS browser; each contains some full-scale PCM samples.
Different playing/paused durations make those overall levels incomparable as
mix measurements. The report also retains short stage-window levels, but
music phase, listener/emitter positions and output paths still differ. These
numbers establish capture presence, not audible/native mix equivalence. The
earlier native−13.100880dB figure used its separate11–20second window and
FFmpeg's PCM scaling; it is not the full-recording statistic here.

## Evidence

- `evidence/browser/boss01-browser-radial-C4-20261024-a/`: retained preflight failure.
- `evidence/browser/boss01-browser-radial-C4-20261024-b/capture.json`: route,
  owned audio routing, cleanup, frame timestamps and tool copies.
- Its `frames/` and `audio.wav`: raw capture; `stage-comparison/comparison.json`
  hashes all338 frames and the native/browser source evidence.
- `stage-comparison/stages.png`: inspected four-stage contact sheet.
- `stage-comparison/browser-av.mkv`: FFV1/PCM viewing copy with recorded VFR
  intervals and audio trimmed by the recorded52ms epoch offset. That alignment
  does not measure or correct physical output latency. The derived-media
  manifest and probe record the exact command, dimensions and hashes.
- `docs/native-boss01-radial32-av.md`: preserved native32 reference and limits.

Only this new focused browser case and offline artifact analysis ran. No full
source suite, full browser suite, new Wine session or product rebuild ran for
this capture.
