# Offline audio comparison protocol

`tools/analyze_audio_parity.py` reads recordings and the exact prepared original WAVs. It never launches a runtime, touches a desktop audio route, or changes a game. `tools/prepare_audio_parity_manifest.py` adapts retained native/browser capture reports into an explicit comparison manifest. All analyses retain input hashes, the manifest hash, criteria, and a copy/hash of the executed analyzer.

## Criteria declared before judging captures

For isolated music/effects, accepted alignment requires correlation at least0.9, a competing-lag correlation margin at least0.05 outside±0.5seconds, positive fitted gain, and no capture sample at or beyond0.9999 amplitude. Candidates separated by an explicitly declared loop's complete source duration are the same phase and excluded from competing-lag ambiguity. A recording without another eligible lag reports that absence rather than inventing a second correlation. Native/browser gain comparison requires the same original source SHA-256 and accepted isolated windows on both sides. Median gain difference must be within±0.5dB.

These conditions establish a bounded scalar-gain comparison. They do not prove spectral equivalence, audible identity, absence of other voices, spatial parity, or physical speaker latency. Mixed music/effects remain diagnostics even if correlation is high; they never receive the isolated gain-pass label. A mixed residual includes effects, source decoding, resampling, DSP, drift, clipping and alignment error. Total unmatched mix RMS is never a parity criterion. Compare captured gain only after checking private sink/stream normalization or separately calibrating the output chain.

## Analysis

The tool reads mono/stereo audio without normalizing it. It finds source position using8kHz normalized correlation, then refines alignment at48kHz. The fine resampler preserves the full source's polyphase origin; a synthetic test caught and corrected an arbitrary-crop phase bias. A common stereo least-squares gain is fitted after per-channel DC removal. Separate channel gains, correlation, clipping fraction, capture/source/residual RMS and dBFS, five spectral band powers and capture/source band differences in dB remain reported. Long-source observations use short windows to limit drift. Short cues are searched within padded key windows; declared loop sources may cross their end.

Continuous-phase boundaries are trimmed before analysis because capture launch wall time is approximate. Native navigation `press()` finishes about165ms before the named phase begins; browser helper similarly delays after key input. The adapter therefore uses the actual preceding key record and searches from key-down−0.4s through+1.15s, retaining the complete source cue. Gameplay action windows span key-down−0.4s through+2.5s. Phase names alone would miss short cues. The observed menu movement cue is `engine/mnu_move`, not `charact/tick`.

Every observation explicitly states `sourceIdentityEvidence`. Scene music uses the authored `sound_track` plus reported playback identity. Explicit ambient/action source arguments must occur in retained native mixer names or browser voice URLs. This avoids identifying a sound solely by a convenient high correlation.

## Reproduction

Prepare a menu pair once both retained reports exist:

```sh
python3 tools/prepare_audio_parity_manifest.py \
  --native evidence/reference/NATIVE/report.json \
  --browser evidence/browser/BROWSER/report.json \
  --output evidence/audio-parity-analysis-20261025/menu-pair-manifest.json
python3 tools/analyze_audio_parity.py \
  evidence/audio-parity-analysis-20261025/menu-pair-manifest.json \
  evidence/audio-parity-analysis-20261025/menu-pair-analysis.json
```

For a scene, supply only effects whose identity is recorded, for example Level17:

```sh
python3 tools/prepare_audio_parity_manifest.py \
  --native evidence/reference/NATIVE/report.json \
  --browser evidence/browser/BROWSER/report.json \
  --ambient a_lunapb --jump-cue charact/jump4 --punch-cue charact/fist \
  --output evidence/audio-parity-analysis-20261025/level17-pair-manifest.json
```

Either report argument can be omitted for preliminary one-sided fits. Output creation is exclusive. Source and recording paths in a manifest are relative to that manifest. A manual observation has `id`, `capture`, `source`, `kind` (`isolated-music`, `isolated-effect`, `mixed-music`, `mixed-effect`), `startSeconds`, `endSeconds`, `loop`, and `sourceIdentityEvidence`. Optional explicit `windows:[[start,end],...]` override window selection. Optional `sourceStartSeconds` is an external playhead hint at `startSeconds`, not a fitted result; default search is the complete source. Comparisons identify `native` and `browser` observation IDs, with optional `expectedGainDifferenceDb` (default0).

Five focused synthetic tests pass in `tests/audio_parity_analysis_test.py`:22.05→48k stereo gain/alignment, transient cue inside a padded key window, mixed-source exclusion from isolated gain claims, a source-loop boundary, and exclusion of contaminated named preview phases. They run with Python/NumPy/SciPy/SoundFile; no browser or full test suite is involved.

## Preliminary native recordings

`evidence/audio-parity-analysis-20261025/native-menu-analysis.json` retains12 isolated source observations under the criteria above. Full music fitted−0.028dB; half music−17.740dB, with correlations0.996–0.9997. This independently supports the source correction in `native-music-gain.md` (native half-slider request≈−17.67dB). Full effects preview/navigation fitted approximately−0.034/−0.031dB; half preview/navigation approximately−10.292/−10.176dB, correlations at least0.9836. The native half setting was0.5000004768, not exactly0.5. These are native-to-source results, not native/browser parity. The private stream's unity gain was observed; that first menu capture did not explicitly retain private sink unity, which remains a recording-chain limitation.

`native-level17-analysis.json` retains the first mixed-scene diagnostic. Music correlation0.984–0.992 with fitted gains about0.995–0.996, but each music window contains a few clipped samples, so it is not accepted under the no-clipping gain criterion. Ambient A_LUNAPB gain estimates about0.978–1.006 have lower correlations0.598–0.838 amid other sounds and cannot establish gain parity. Accepted jump/fist waveform windows support their presence, but remain mixed diagnostics. No thresholds were loosened to admit these results. Their exact executed tool copies are retained beside each analysis; later report-field improvements do not rewrite them.

## Old browser baseline compared with native

`menu-xk-before-qualified-analysis.json` compares the retained old `index-xkOLjxtO.js` menu recording with native. Full isolated music differs by+0.027dB and satisfies the declared scalar-gain tolerance. Half isolated music is+11.719dB above native, independently confirming the already-fixed linear-slider error. These are actual recording fits, not extrapolations from the new code.

The old browser still produces unrelated `charact/splash`/`splashb` voices at raw volume about0.912 during effects phases. Consequently full preview/navigation and half preview correlations fail the declared threshold; half-navigation fits are close in amplitude but are mixed diagnostics. The initial phase-name-only manifest/result (`menu-xk-before-*`) is retained. The qualified adapter now inspects actual output identities during each effects window and changes contaminated observations to `mixed-effect`; it does not lower a threshold or hide the raw result. A fifth focused test verifies that a named effects-preview phase containing an unrelated output voice cannot earn an isolated-effects classification.

`level17-xk-before-analysis.json` compares the old browser's ordinary Level17 sample with native. Browser music fits about0.997–1.011 versus native0.995–0.996, but clipping excludes an isolated gain claim. Music-subtracted residual median levels are approximately−22.45dBFS browser and−31.19dBFS native. Their+8.74dB difference is descriptive of different mixtures/windows, not a measured global effects-gain error. Browser metadata contains no A_LUNAPB voice; its baseline instead shows four `objects/szyld` voices around0.826–0.891 raw volume and `charact/strus1` around0.970. An ambient waveform fit was intentionally omitted because the sample identity is absent. A matched fist differs about+0.033dB but remains a mixed diagnostic; the jump window's0.847 correlation does not admit a gain claim. The separately coordinated attenuation/ambient-source corrections need their own corrected-build recording.

## Corrected CUE menu recording

`menu-cue-analysis.json` pairs original native32 with production `index-CUEg92ts.js` (SHA-256 `eac6963e5927899507205150aaa72258476e1a1b3c7f7f3a35db0af8a5963812`). All12 isolated comparisons satisfy the unchanged±0.5dB/correlation criteria. Browser minus native:

| Isolated comparison | Gain difference |
| --- | --- |
| Music full | +0.027dB |
| Music half | +0.070dB |
| Effects preview full / half | +0.023 / +0.172dB |
| Four navigation cues full | +0.027 to+0.177dB |
| Four navigation cues half | +0.062 to+0.209dB |

The old half-music discrepancy was+11.719dB. These corrected recordings support the nonlinear music-gain fix. Browser output metadata now has no unrelated splash samples in these effects windows; source identity and actual gain are assessed separately. `evidence/audio-parity-metadata-menu-cue-20261025.json` independently records zero stable physical menu voices and matching menu-cue identities/raw parameters. The baseline phase remains a mixed diagnostic by the original manifest policy. This is bounded menu gain evidence, not a blanket claim about every gameplay mixture or physical speaker/device.

Additional clean native Level29/Boss2 music captures are retained in `native-{level29,boss02}-isolated-music-analysis.json`. Both have exact native music/effects1/0, all six windows accepted/unclipped. Median source-referenced gains are−0.0132dB and−0.00146dB respectively. Their corrected browser counterparts are evaluated below.

## Corrected CUE gameplay recordings (bounded diagnostics)

These fixtures use the same CUE bundle as the menu. They precede the separately investigated animated-proxy sound-center correction; affected scenes need a later recording to validate that correction. The ordinary clips intentionally retain ambient sounds, idle animations and combat, so they cannot establish isolated whole-scene effects gain. Source names are independently checked against mixer/voice observations; random jump variants and attempted actions are not assumed to match.

| Scene | Matched source diagnostics, browser minus native | Limits |
| --- | --- | --- |
| Level17 | jump4 +0.013dB; fist +0.0002dB | A_LUNAPB is present, but overlapping ambience gives insufficient correlation. Music estimates remain around unity with correlations .985–.995; small clipped fractions exclude a gain pass. |
| Level18 | A_GRECJA −0.055dB; jump4 −0.011dB; fist +0.143dB | Accepted effects fits remain mixed diagnostics. Music windows contain clipping. The actual jump4 cue is present alongside idle jump2 tails. |
| Level29 | No accepted ordinary mixed comparison | GORABOK, LAVA and other sounds overlap. Both music and effects fail correlation criteria; the separate isolated-music pair is required. |
| Level28 | A_TRZCIN +0.032dB; fist −0.033dB | Jump correlation .789/.821 is insufficient; music windows contain clipping. |
| Boss2 | No accepted ordinary mixed comparison | SEA2 overlaps boss actions/combat; jump also has insufficient correlation. No browser fist identity was recorded, so a punch comparison is omitted. The separate isolated-music pair is required. |
| Boss3 | No accepted ordinary mixed comparison | Music fits remain near unity but native windows clip; A_GRECJA overlaps combat. Native emitted jump4 but not fist; browser emitted fist but not jump4. Unmatched attempts are omitted from scalar comparisons. |

Results and exact executed analyzer snapshots are retained as `{level17,level18,level29,level28,boss02,boss03}-cue-analysis.json` and adjacent `.tool.py` files. Level17's selected browser music-subtracted residual windows are now−29.5 to−34.1dBFS, versus roughly−22.45dBFS median in the old contaminated browser recording. This is a description of bounded mixtures, not proof of effects gain or identical playback scheduling.

`level17-cue-ambient-overlap.json` joins exact ambient fit windows to observed outputs. A_LUNAPB remains raw1/pan0/rate1 on both sides; it is a mono source. The same windows contain SZYLD (native raw .966–1, CUE .920–.939), ostrich voices, and near-unity player idle/landing sounds. Thus low single-source correlation has a direct overlap explanation. The source-center fix is assessed through independent native/source evidence rather than using these residuals to infer a new attenuation rule.

## Isolated scene music and boss action qualification

`level29-cue-isolated-music-analysis.json` and `boss02-cue-isolated-music-analysis.json` compare the additional native/browser captures with music1/effects0. Level29 differs by+0.00982dB and Boss2 by−0.00242dB, both within the unchanged±0.5dB tolerance. Level29 accepts all three windows on each side (correlation≥.9983). Boss2 accepts all native windows and one browser window (correlation.999679); its other two browser windows each contain one clipped sample among192000 channel samples and remain rejected. The accepted result is not presented as all-window success. Allocated effects voices can remain in metadata while the effects gain is exactly zero.

The first browser Level29 isolated attempt (`audio-parity-browser-level29-music-cue-a`) failed before recording/scene entry because the new helper branch had not waited for the frontend transition. Its failed raw report is preserved; the corrected guard's successful `...-cue-b` is the analyzed recording. This was a capture-tool issue, not a product sound discrepancy.

`evidence/audio-parity-boss-action-admission-20261025.json` independently explains the unmatched cues using retained action states: Boss2 browser punch was attempted during `fallback`, while native accepted `fire1m`; Boss3 browser jump was attempted during `fallback`, while native accepted `jmp3`/jump4; Boss3 native punch was attempted during `fallback`, while browser accepted `fire1m`/fist. These are not counted as missing audio. Exact grounded/stun counters were not captured, so no stronger admission explanation is asserted.

## B9 affected-level recordings

Only the four affected normal levels were recorded again after the reviewed proxy-center fix, using `index-B9w5MWry.js` (SHA-256 `eb3e1f551bca303e5fed1bd44aa2bc0aa3c8184caec63b30e09a21833032c2f5`). CUE menu, boss and isolated music observations retain their actual CUE build identity. The gain code is unchanged; no new B9 recording is implied for those retained comparisons. Native/source and metadata evidence establish the proxy-center behavior; mixed waveform RMS is not used to derive a replacement spatial rule.

| Normal-level recording | Accepted mixed source diagnostics, browser minus native | Limits |
| --- | --- | --- |
| Level17 B9 | jump4 +0.013dB; fist +0.072dB | A_LUNAPB correlation .662–.826 remains below the threshold amid other sounds. Native music clipping prevents a scalar music comparison. |
| Level18 B9 | A_GRECJA +0.017dB; jump4 −0.101dB; fist −0.002dB | Music clipping and the remaining overlapping windows are retained as inconclusive. |
| Level29 B9 | No accepted ordinary mixed comparison | LAVA/GORABOK and transient overlap remain too strong for a gain claim; the independently isolated CUE music comparison remains +0.00982dB. |
| Level28 B9 | A_TRZCIN +0.051dB; fist +0.027dB | All three browser ambient windows correlate .996–.999, but the clips remain mixed diagnostics. Jump is below the correlation threshold; music windows clip. |

The source-center result is supported independently by `evidence/audio-parity-szyld-b9-centers-20261025.json`: all 46 distinct browser baseline centers and all 43 effects-only centers occur exactly in the corresponding native observed sets. SZYLD raw-volume minimum/median/maximum match native exactly, and pan extrema differ by less than1.5×10⁻⁸. This supplies the spatial check that an unmatched aggregate waveform cannot.

The retained selection is `evidence/audio-parity-analysis-20261025/b9-comparison-index.json`: four B9 normal-level mixtures plus CUE menu, both bosses, and isolated music. It verifies the actual recording, source, manifest, analyzer and metadata-report hashes before indexing them. Each recording retains its own bundle identity and accepted/rejected windows. The older `audio-parity-metadata-index-20261025.json` remains a historical CUE selection; the B9 index points directly to the four B9 metadata reports instead of silently rewriting that older evidence.

Across these selected records, 14 isolated comparisons meet gain tolerance, eight mixed comparisons provide accepted source fits, and 14 comparisons remain inconclusive. These are individual source-comparison counts, not scene passes. B9 Level28 predates the newly investigated one-shot overlap correction at original0045ada0. Its waveform and metadata results remain available as pre-correction evidence; targeted validation of that correction is still pending. No broad audio-parity or final-build claim follows from the B9/CUE selection.

`tools/index_audio_parity_selection.py` creates an exclusive index from an explicit selection file. It verifies existing evidence only, without replaying a game or recomputing waveform fits. `b9-comparison-selection.json` records the exact retained selection and its open follow-up so later validation cannot accidentally relabel CUE or B9 captures as measurements of a newer build.

## Targeted one-shot overlap correction and final selection, 2026-10-26

Original0045ada0 detaches the previous one-shot's completion link through0049f840; it does not stop the old sound. An older tail keeps playing at its last center while the newest voice follows the actor. The port had stopped that tail when scheduling the next cue. `evidence/audio-parity-animation-overlap-fix-20261026.json` records the recovered rule, 26 original-instruction steps and19 focused checks. The existing same-sample attenuation formula is unchanged; retaining the missing overlapping voices supplies its correct copy count.

Only Level28 was recorded again for this correction, on `index-CcNev4b6.js` (SHA-256 `bb9d2a3ecde853afeef37c5c11336e1654d8160c845f8225580e13b6b56abf3a`). The capture completed without page or HTTP errors and restored its owned audio routing. `level28-cc-analysis.json` uses the same original reference, source assets and declared criteria. A_TRZCIN differs by+0.05113dB and fist by−0.07332dB in accepted source fits; both remain mixed diagnostics. All three browser ambient windows pass alignment (correlation0.934–0.998), but only two of three native ambient windows do. The jump remains below the correlation threshold, and both music recordings contain clipped samples. Those results remain inconclusive rather than receiving a relaxed tolerance.

The separate metadata report `evidence/audio-parity-metadata-level28-cc-20261026.json` observes the restored sound tails and156 exercised character/proxy range groups without a range mismatch. `evidence/audio-parity-animation-overlap-cc-closure-20261026.json` records four or six simultaneous TASMOCIA voices in both runtimes; B9 had retained only two. All13 distinct source centers agree exactly in both stationary phases. TASMOCIA raw-volume minimum/median/maximum agree with the original within6×10⁻⁸, and pan extrema within2×10⁻⁹. Different sampling cadence makes histogram proportions descriptive only. These sampled metadata comparisons establish the restored scheduling/spatial behavior within the recorded windows; they do not synchronize the complete sound mixture or gameplay trajectory. See `native-animation-sound-overlap.md` for the original-call sequence and lifetime qualifications.

`evidence/audio-parity-analysis-20261025/final-comparison-index.json` selects Cc Level28, B9 Levels17/18/29, and CUE menu/Boss2/Boss3 plus the two isolated music pairs. Every entry retains its actual build identity. Other scene mixtures were not recorded again after the one-shot change, and this index does not certify every mixture on Cc. The selected source-comparison totals remain14 isolated gain passes, eight accepted mixed diagnostics and14 inconclusive comparisons. The12 menu gain comparisons and two isolated scene-music comparisons retain their bounded evidence; no whole-game audiovisual parity or earned campaign completion is inferred.

The final index is built from `final-comparison-selection.json` after checking every referenced input hash. Earlier CUE/B9 selections and failures stay intact. The B9 index's document hash describes the earlier text retained exactly in `b9-analysis-document-snapshot.md`; the final text is preserved separately in `final-analysis-document-snapshot.md`. This avoids confusing a historical document hash with the subsequently updated working document.
