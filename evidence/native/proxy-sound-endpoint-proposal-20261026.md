# Prospective audio endpoint precision correction

Prepared 2026-10-26 before any product edit. This read-only comparison concerns
`NativeProxySoundBounds` endpoint values, not playback cadence, audio mixing or
the newly corrected collision-query cache. No audible defect is demonstrated.

## Source caller boundary

The original `004ad250` prepares each integer endpoint by invoking the owner's
callback and then `004a7cf0` over its world vertices. Ordinary proxies use
`004ac6e0`; their loaded flag `0x100000` selects `004136d0`, including its
three quaternion interpolations at quarter zero. The world path composes the
part and type6 owner matrices before applying vertices. `004aa890` selects
outward-rounded endpoint boxes, optionally their adjacent union. Initialization
and native reset retain the separate raw bounds produced through `004a7e80`.

`004aac30` reads owner bounds and computes their float32 midpoint when emitting
the new integer frame's cue. Dispatcher `004485b0` invokes that operation
before scripts and `004aab00`; the latter refreshes bounds. The port already
preserves this previous-box timing in `SceneEvents.update`. It must remain
unchanged, with audio owning its own capture/restore and reset state.

The older `proxy-sound-center-emulated.json` executes `00416440` for its pose
values. That is an original raw-key vertex path, distinct from the actual
`004ad250` callback. Its later `004aa890` selection and `004aac30` midpoint
observations remain valid for the supplied boxes. Do not relabel its raw pose
results as execution of the loader callback or replace the immutable evidence.

## Retained comparison

`proxy-sound-endpoints-comparison-20261026.json` compares the current audio
cache with retained original instructions, without another native run:

- All354 historical raw-key frames still give identical outward-rounded boxes.
  All128 retained previous-box selections still match. The canonical world
  diagnostic also gives the same rounded boxes for these frames.
- Four actual-callback observations cover three distinct integer endpoint
  states: Level3 `tasciag1` frame0, Level8 `kladka_1` frame0 observed in two
  independent retained captures, and that bridge's frame1. Only the Level3
  sample has model sound events; bridge samples are arithmetic controls.
- For `tasciag1`, current prepared maxZ is `-7942.587890625`, while original
  callback vertices give `-7942.58740234375`: a difference of `0.00048828125`.
  Current raw midpoint Z is `-8045.1650390625`, versus the source-order midpoint
  `-8045.16455078125`. Float32 addition and halving retain that same difference.
- The current bridge raw boxes differ by at most `0.0001220703125`. All four
  observations retain identical rounded bounds. The canonical PD016 world
  arithmetic matches every raw bound exactly in these observations.

The Level3 model has a cue at frame1 and authored `vPlay(0,0)` text. This makes
the raw initial-box path relevant to a sound-bearing owner, but does not prove
which initial/restart scheduling path reaches that cue in a live session.
No gain, pan, waveform, audible result or campaign outcome was measured. There
is no demonstrated rounded steady-state sound-position mismatch in this
sample, and no all-owner precision claim.

## Smallest proposed product scope

If separately registered, correct endpoint construction inside the audio cache
using the already established canonical ordinary world-pose arithmetic and
immutable original placement, supplied explicitly from scene proxy metadata.
Do not read the current fractional display buffer or share mutable collision
cache state. At an integer key use the loader's enabled interpolation policy
and canonical quarter-zero pose, then compute raw extrema and the existing
outward-rounded form. Unsupported/missing placement or pose inputs should
retain the existing fallback contract.

Leave `refresh`, union/reversal/wrap selection, cue order, midpoint arithmetic,
capture/restore, initial-versus-rounded state and reset timing unchanged.
Do not modify generic `poseModel`, rendering, gain/pan/ranges, sample rates,
vehicles, collision, scripts or asset bytes. Expected scope is the audio
endpoint implementation plus explicit original-placement wiring at its scene
constructor, with focused original-result and lifecycle tests only.

Validation should use the retained actual sound-bearing callback frame for
exact raw initial/reset bounds and preserve its rounded result; retain the
354 rounded-box/128 selection controls under their historical label; exercise
previous-box cue-before-refresh and replay/native-reset behavior. These checks
would validate the stated arithmetic/lifecycle boundary, not audible parity.

## Investigation limits and retained failure

The new diagnostic first omitted the required output buffer when calling the
existing canonical helper and failed before writing any report. Its initial
source and failure note are preserved separately. Only the diagnostic call
was fixed; product source was unchanged. The successful comparison is a
read-only source calculation against retained native observations, not a test
suite, new capture or gameplay run.
