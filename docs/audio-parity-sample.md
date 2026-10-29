# Menu and six-scene audio comparison

The user requested closer audiovisual parity, specifically menu sound levels
and music/effects in four randomly selected levels and two different bosses.
This bounded audio comparison preceded the separate2026-10-26 user request to resume full campaign verification. The audio fixtures never altered earned progress.

The random selection was recorded before inspecting those scenes in
`evidence/audio-parity-sample-20261025.json`: Levels17,18,29,28 and Bosses2,3.
The corresponding music tracks are17,18,29,28,13,19. Six explicit synthetic
native-format saves select those scenes with fresh Normal inventory; both
runtimes use the same bytes. These are audio fixtures, not earned progression.

## Confirmed source corrections

- Music volume now follows original004070e0's nonlinear DirectSound curve.
  At halfway the amplitude is0.13076755, whereas the old0.5 amplitude was
  approximately11.65dB too loud. Full-volume defaults remain1. See
  `native-music-gain.md` for101 native/host instruction comparisons and9 focused
  source tests.
- Original4a8810 starts ambient sound zones with type bit0x10 automatically.
  The port registered their sounds but omitted the automatic-start flag. The
  six sampled spawn ambiences are a_lunapb,a_grecja,gorabok,a_trzcin,sea2,a_grecja.
  They now start through the existing scene activation/reset hooks.
- Animated scenery uses original4564b0's near/far sound distances360/1200.
  Its prior generic animation call inherited the hero's0/100000 distances,
  allowing remote object cues to remain audible. The dedicated proxy call
  preserves hero behavior.
- Character voices use original43bac0's256/1200 hearing ranges. Their origins
  follow original43cb50's integer source-frame bounds center and yaw transform,
  rather than actor position. Fourteen original-code fixtures agree exactly
  in both coordinate conventions. This removes the previously audible distant
  menu shark splashes. Together with the scene-start/range regressions,18
  focused sound-event checks pass.
- Animated scenery now emits from the prior cached world-bounds center, on
  the original playing quarter-tick before scripts. The cache uses native
  integer posed bounds and adjacent-frame unions, with separate replay,
  archive and reset behavior. This fixes the moving Level17 sign sound that
  remained at its static mesh origin in CUE. Four shipped motions cover354
  native posed bounds and128 original center selections; raw reset comparison
  has a0.001-world-unit tolerance. Eight focused proxy/order/event-control
  checks pass. See the source audit and `evidence/audio-parity-proxy-fix-20261025.json`.

`evidence/audio-parity-inventory-20261025.json` retains the sampled content and
source mappings. Native DSP configuration names are not evidence of missing
reverb: the inspected supplied Windows vSetDSPLevels path reaches an immediate
return. No speculative DSP processing was added.

## Recording method

Original observations use the writable clone, verified640×480×32 and validated
D7VK. Browser recordings use isolated production instances. Both capture only
their owned application's private48kHz stereo output monitor, excluding desktop
audio and microphone. Settings, source identities, active sounds, player poses,
world ticks, control events, output routing and capture times are retained.
The capture rate does not cap source data or browser device output.

Menu phases isolate music at1 and approximately0.5, and navigation/preview
effects at1 and approximately0.5. Scene phases include a stationary mixed
sample, an effects-only sample, then bounded jump/punch actions. Browser range
input fixtures configure exact levels through the normal settings handler;
native slider values retain float32 stepping residue. Recordings are compared
against source waveforms rather than treating unmatched mixed RMS as parity.

## Recorded results and build scope

The original32 menu and all six selected scenes were recorded. CUEg92ts has
seven successful matching browser recordings and two additional music-only
recordings. B9w5MWry adds only the later scenery-position/order fix; the four
ordinary levels are re-recorded on that build. Menu/credits and both sampled
bosses contain no cue-bearing scenery actors, so their CUE measurements are
retained with their actual build identity rather than repeated. Both runtime
builds and the183-file CUE/184-file final source hash sets are preserved.

The12 isolated menu comparisons all pass the criteria declared before analysis:
correlation at least0.9, no clipping, unambiguous source alignment and gain
within0.5dB of native. Measured browser-minus-native differences:

| Menu sound | Difference |
| --- | --- |
| Full music | +0.027dB |
| Half music | +0.070dB |
| Full / half effects preview | +0.023 / +0.172dB |
| Four full navigation cues | +0.027 to+0.177dB |
| Four half navigation cues | +0.062 to+0.209dB |

The old half-music error was+11.719dB in the recorded comparison. Distant shark
splashes are absent from corrected menu output. All accepted isolated menu
fits have correlation at least0.9832. The first native menu capture retained
stream unity but omitted explicit private-sink unity; that recording-chain
limitation is retained, alongside source-referenced full-level fits near0dB.

| Selected scene | Music | Original main ambient |
| --- | --- | --- |
| Level17 | Track17 | A_LUNAPB |
| Level18 | Track18 | A_GRECJA |
| Level29 | Track29 | GORABOK, plus authored LAVA zones |
| Level28 | Track28 | A_TRZCIN, plus authored LAVA zones |
| Boss2 | Track13 | SEA2 |
| Boss3 | Track19 | A_GRECJA |

All six expected tracks and principal ambients are observed. The principal
interior ambient is raw gain1 throughout each stationary original/browser
baseline and effects-only sample. The original assets resolve without missing
samples. Separate clean music windows resolve the ambiguous Level29/Boss2
mixed recordings: accepted browser/native fits differ by+0.00982dB and
−0.00242dB. Two other Boss2 browser windows each contain one clipped stereo
sample and remain rejected; they are not silently counted as passes.

Overlapping gameplay recordings do not justify a universal effects-gain claim.
Individual jump/punch/ambient fits and all rejected measurements are retained
in `audio-parity-analysis.md`. Boss2/3 action mismatches coincide with different
hurt/recovery versus accepted-action animations; an attempted key is not
proof that a sound should play. The exact records are in
`evidence/audio-parity-boss-action-admission-20261025.json`. Different natural
combat and idle trajectories remain outside a pointwise timing/RNG comparison.

All four B9 recordings completed. Level17 SZYLD has exactly matching observed
center sets and raw minimum/median/maximum volume; pan extrema differ by less
than1.5e-8. The remaining Level28 discrepancy exposed a separate one-shot
ownership bug: original45ada0/49f840 detaches the previous completion link
without stopping its sound. The corrected scheduler retains old tails at their
last updated positions and lets only the newest tail follow the actor.

Final build **CcNev4b6** includes that correction. Its targeted Level28 capture
now has the original4/6 simultaneous conveyor voices, all13 observed centers
match exactly, raw minimum/median match exactly and maximum differs by only
5.96e-8. Twenty-six original-instruction steps and19 focused sound tests cover
this behavior. No further volume adjustment was made. Other recordings retain
their true CUE/B9 build identities; their complete mixtures were not re-recorded
after this general animation-tail fix. Menu/music gain and unchanged geometry
results remain separately scoped. See the final selected-comparison index and
`evidence/audio-parity-animation-overlap-fix-20261026.json`.

## Evidence and preservation

- Random selection and asset audit: `evidence/audio-parity-sample-20261025.json`,
  `audio-parity-inventory-20261025.json`, `audio-parity-source-audit-20261025.md`.
- Source fixes: `evidence/native/music-gain-validation.json`,
  `evidence/audio-parity-enemy-fix-20261025.json`,
  `evidence/audio-parity-proxy-fix-20261025.json`.
- Original capture quality: `evidence/native/audio-reference-quality-final-20261025.json`.
  Nine successful captures and187 retained file hashes were checked. Original
  installation files, cloned settings/saves/drive mappings and audio routing
  were restored; all21 protected original hashes match.
- Actual output and source-fitted comparisons: `evidence/audio-parity-analysis-20261025/`.
  Exact capture helpers, recording/source hashes, criteria and failed windows
  remain available. First Level17 native guard failure and first browser
  music-only setup failure are retained separately from successful reruns.
- Initial browser cleanup skipped null-sink removal because PipeWire's module
  JSON omitted indices. The owned empty sinks were removed with exact sink
  owner/module-argument checks; recorded audio was unaffected. Supplemental
  proofs are `browser/audio-parity-sink-cleanup-supplement-20261025.json`,
  `audio-parity-level17-cue-sink-cleanup-20261025.json` and
  `audio-parity-batch1-routing-20261025.json`. Later capture helpers verify sink
  absence directly. The desktop default output never changed.

The audio task's final observation confirmed the older D7-wt8RR campaign at23783 with all ten save hashes unchanged. After the environment restart on2026-10-26 that live session no longer runs. The resumed campaign uses a verified copy of its genuine Level10-completion profile; the recorded in-level snapshot is not injected. These synthetic audio fixtures never modified the earned profile or saves. The port retains full-color output
and the unforced browser/device audio rate. Bounded source, mixer and recorded
gain agreement here does not establish complete audiovisual parity, every
sound throughout these levels, physical-speaker latency or campaign completion.
