# Boss1 radial32 audiovisual reference

One bounded native attempt reaches the first accepted punch at tick1024 with
100health and2lives throughout. This is a successful first-hit reference,
not a complete fight, later recovery or matched browser audiovisual comparison.
The earlier direct-route damage abort and its recording remain unchanged.

The actual Windows executable ran in the owned workspace clone at launcher
640×480×32 using D7VK XP. Its separate2560×1440 wrapper override does not
change that4:3 logical view. Ordinary Continue and map selection used the
unchanged browser-earned Level6 save fixture; this is not native-earned
campaign progression. Session, restoration and tool provenance are in
`native-boss01-radial-session32.md`.

## Observed cycle

These are the first stable sampled observations, not exact instruction times.
Coordinates in the raw trace remain native XYZ. Separate memory reads are
non-atomic even when their before/after world ticks agree.

| Event | Tick | Native boss state / animation slot | Health / accepted hits |
|---|---:|---|---|
| Settled admission |145|Walking|100 /0|
| Chase observed |478|2 /0|100 /0|
| Anvil armed |633|2 /1|100 /0|
| Boss stunned |812|65 /3|100 /0|
| Punch accepted; controller stops |1024|65 /4|100 /1|

The trace retains1511 raw rows:1504 tick-stable rows over212 distinct ticks
and7 crossed-tick rows that never steered. Maximum stable tick gap is5.
The external controller issued44 key-set changes, all owned keys were
released, and ordinary Escape immediately paused the game. No damage, fall
or death occurred. The successful radial route orders chase before arming;
the earlier failed direct approach armed the anvil while the boss was still
walking. This is evidence about the external approach, not a changed game rule.

## Actual capture and limits

`boss01-radial32-av.mkv` contains30seconds of the640×480 window in lossless
FFV1/bgr0 and stereo48kHz PCM16. The Wine output stream alone fed an explicitly
named temporary monitor; no microphone or other application stream was captured.
The desktop output default stayed unchanged. PCM16 is the actual capture
precision;48kHz is the output/capture rate, not a claim about the bandwidth of
the original samples or configured mixer.

There are892 decoded video frames. The nominal30fps field does not imply900
captured frames; FFmpeg's retained log reports drops. The four-panel contact
sheet uses actual frame indices360/420/480/555 at timestamps
12.267/14.267/16.267/18.767seconds. Inspection shows the arena, player,
boss/anvil, shadows and HUD; the last panel has two remaining boss icons and
a full heart. It does not establish rasterization parity with the port.

The requested11–20second audio analysis retained436752 samples per channel,
with overall RMS−13.100880dB and peak0.000265dB under FFmpeg's PCM16 scaling.
This verifies recorded audio presence only. No cue-by-cue waveform, gain,
panning or synchronization equality with browser output has been measured.
Unix/monotonic launch and observation times provide approximate alignment;
input, presentation and monitor latency remain unmeasured.

The recorder's first preflight stopped before FFmpeg or input because this
host's `pactl` JSON names the monitor link `monitor_source`. The corrected
preflight verified that exact sink name, module, owned game PID and32bpp
window before the single recording. This setup error is retained separately;
it was not a failed gameplay attempt or an additional run.

## Evidence

All paths below are under `evidence/reference/`:

- `boss01-radial32-av-verification.json`: bounded findings, milestones,
  actual frame timestamps, audio measurements and file hashes.
- `boss01-radial32-av-recording.json`, `-probe.json`, `-ffmpeg.txt`,
  `-audio-stats.txt`, `-contact-sheet.png`, `-contact-sheet-run.txt`:
  command, actual stream data, diagnostics and selected frames.
- `boss01-radial32-av-tool.py`: exact executed recorder, matching its
  recorded hash; `-preflight-note.json` describes the setup correction.
- `boss01-radial32-audio-routing.json`: verified owned stream, module
  removal and unchanged desktop output default.
- `boss01-radial32-20261024.json`, `.samples.jsonl`, `.d7vk.log` and
  `-wrapper.json`: raw native observations and ordinary UI/input requests.
- `boss01-radial32-cleanup.json`: normal exit, no remaining owned Wine
  processes, exact restoration of clone INI/controls/save and21 unchanged
  protected original files.

The genuine Level09 browser remained frozen at paused365 during capture and
was verified at the identical state after thaw. This work ran one new native
attempt and one AV recording. It did not rebuild the port or rerun any product
test suite.
