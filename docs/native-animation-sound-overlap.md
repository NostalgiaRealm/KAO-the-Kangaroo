# Animation sound tails

The Level28 audio comparison exposed a scheduler defect: the port stopped a
previous non-looping animation sound whenever the same actor triggered another
cue. The original keeps the previous sound playing. This changes both the
number of overlapping sounds and the original per-copy attenuation.

## Original evidence

Original `45ada0` first updates the position of the actor's newest non-looping
sound and each active loop. When another non-looping cue fires, its call at
`45af4b` reaches `49f840(previous,0)`. That function only clears the completion
link at emitter offset `+40`. It does not stop the emitter or its DirectSound
buffer. The new sound receives the actor's completion link; the old sound
continues independently at its last updated position. Later actor movement
updates only the newest one-shot and active loops. Completing an old tail
cannot clear the newer sound's active flag.

`tools/native/emulate_animation_sound_overlap.py` executes the original
scheduler, link detachment, allocator, movement, spatial mixing, completion
and loop-stop functions. Only the existing harness's DirectSound, timer and
logging boundaries are controlled. Five cases cover26 original execution
steps: overlapping cues, movement and independent completion; several cues on
the same frame; transition/disabled behavior; loop switching; and the shipped
Level28 TASCIAG cue table. This is controlled original-instruction evidence,
separate from Wine recordings.

The port now assigns each non-looping animation cue a unique ID and relinquishes
the old cue's actor-follow link without stopping it. Existing audio-pool
completion, same-sample attenuation and loop behavior handle the retained
tails. No gain curve or range formula was changed for this correction.

## Focused checks

`tests/animation-sound-overlap-native.test.js` compares native emitter slots,
positions, physical voice counts, newest-cue linkage and raw volumes. Volume
agreement is within6×10⁻⁸. A replay case preserves the old and new tails,
continues moving only the newest sound, and allocates a subsequent unique cue.
Together with the existing sound-event tests,19 checks pass.

The retained native Level28 stationary baseline contains four conveyor voices
in305 of390 sampled rows and six in85 rows. Its effects-only phase contains
four in302 rows and six in88. The B9 browser recording has two voices in all
stable rows. Native and B9 use the same sample, near/far ranges and corresponding
world centers; suppressing the old tails accounts for the missing copies.
Exact source hashes, recording hashes and distributions are retained in
`evidence/audio-parity-animation-overlap-fix-20261026.json`.

The focused final recording uses `index-CcNev4b6.js`. Its stationary baseline
has four voices in134 rows and six in35; effects-only has four in133 rows and
six in37. All13 distinct conveyor sound centers match the original exactly in
both phases. Raw-volume minimum and median match exactly; the maximum differs
by5.96×10⁻⁸. Pan summary values differ by at most1.87×10⁻⁹. The sampling cadence
and elapsed tick windows differ, so histogram proportions are descriptive
rather than a timing assertion. `evidence/audio-parity-animation-overlap-cc-closure-20261026.json`
retains the comparisons, input hashes and actual build identity. Its producing
tool reads existing reports only. No additional Wine capture was needed.

These final-build metadata checks close the observed missing conveyor-tail
defect. Waveform results remain separately qualified in `audio-parity-analysis.md`.
Other recordings retain their actual build identity; this fix does not
retroactively convert an earlier recording into a later-build test.
