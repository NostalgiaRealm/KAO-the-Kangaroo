# Complete unskipped original intro reference

2026-10-25. The owned disc clone played Titus, X-Ray, Tate, all eight in-engine
intro shots, and the main menu without any key or pointer input. The recording
and read-only timeline are in
`evidence/reference/intro-complete32-20261025-b/`. This is reference evidence,
not a new claim of browser audiovisual or pixel parity.

`startup.mkv` contains the owned640×480 Wine window and only its isolated
48kHz stereo output monitor. It covers86.266seconds, including startup and a
four-second menu tail. `audio.wav` preserves the captured audio separately.
`intro-shots.png` shows the midpoint of each shot; individual frames and their
nearby sampled ticks are indexed in `analysis.json`. The encoded video has
1762frames; FFmpeg reported824dropped frames. It therefore covers the full
elapsed sequence but does not preserve every displayed frame. Memory and
presentation captures are not atomic.

Read-only film index `0x563d24` identifies all eight shots in order. The
scene-name buffer is unsuitable for that purpose: it becomes `intro-8a` while
the original preloads the collection, before shot zero begins. The observed
first loaded-film sample to the first menu sample spans56.987325seconds,
versus7112authored simulation ticks/125 =56.896seconds. The first/last sampled
local ticks per shot are1–2800,6–240,4–120,5–272,8–480,7–1720,4–800,8–680.
Sampling skips some boundary ticks; it does not change the original runtime.

The original executable initializes its data-section display globals to
640×480×16 before reading the configured mode. The first17samples cover that
0.351-second startup interval. All4101subsequent samples report640×480×32.
The retained current-launch D7VK log independently requestsX8R8G8B8 and uses
B8G8R8A8. The capture helper's original final assertion included the pre-INI
defaults, so it raised after successfully reaching the menu and recording its
tail. The raw report and exact helper used are preserved. `analysis.json`
separates initialization from configured presentation, and the helper now
checks the initialized interval. No recapture was needed for that diagnostic.

The captured original soundtrack matches the decoded supplied track80 with
whole-track normalized waveform correlation0.985439. Six two-second windows
at track seconds1/10/20/30/40/50 all resolve the same25.075250-second offset
within the audio capture, with correlations0.978–0.988. This establishes
continuous original track playback across the cuts. It does not establish
absolute screen/audio latency, browser synchronization, or bit-identical
output; the output mixer and capture clock differ from the simulation clock.
The analysis script, decoded-source rate44100Hz, captured rate48000Hz and
results are retained in `audio-analysis.json`.

## Video skip boundary

No skip input was sent in this run. The existing
`startup-ui32-20261025-c/report.json` records27Escape presses during startup;
both AVIs remained visible until their natural endings. The current original
run observes native AVI frame counts141then391, matching X-Ray then Tate.

Retained original `44c120` calls the thunk at`401492`, which jumps to`418810`.
The latter advances by multimedia time and frame count, with no Escape/click
predicate. The generic loop at`4a78f0` dispatches window messages and its
callback; its explicit key check is`0x58`, not Escape. The bounded conclusion
is that Escape does not skip these shipped startup AVIs. Closing the whole
application is a separate action. This does not claim testing every key or
mouse button. The original in-engine intro remains separately skippable.

## Preservation and cleanup

The owned game was closed after capture. Its exact pre-runCurrent save,INI
andSET were restored, no named save was introduced, all four e:/f:/e::/f::
links were restored, the unique audio sink was removed, and the desktop
default sink remained unchanged. All21protected original files still match
their saved hashes. The earned browser Level11 profile was untouched.

AttemptA remains retained as an incomplete4.3-second capture: the owned
window lost active focus and the helper stopped safely, restoring the same
files/mappings/audio environment. AttemptB kept active owned-window focus
through the complete sequence. Neither attempt changed game memory or
injected a save.

The subsequent browser comparison in`intro-audiovisual-comparison.md` uses
this timeline/audio and directPNG samples, verifies uninterrupted browser
track80, and identifies/corrects the sky UV axis and film-cut phase. That note
distinguishes the complete baseline run from the focused corrected shot4
follow-up. Complete-port and physical-device coverage limits remain as
recorded in the main project docs.
