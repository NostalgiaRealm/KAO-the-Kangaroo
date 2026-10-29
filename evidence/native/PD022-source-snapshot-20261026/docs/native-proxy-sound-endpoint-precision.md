# Ordinary proxy sound endpoint precision — PD022

The registered correction changes only endpoint arithmetic in the separate
audio bounds cache. The source-backed proposal remains preserved unchanged at
`evidence/native/proxy-sound-endpoint-proposal-20261026.md`; its receipt and
independent proposal review precede product edits.

Original `004ad250` invokes the ordinary proxy callback `004ac6e0` before
bounding world vertices. The loaded interpolation flag selects the canonical
`004136d0` world path even at quarter zero. This differs from the raw-key
`00416440` path used by the older audio fixture. Both captured paths remain
under their original identities. The older fixture's rounded-box/selection
controls are retained, without treating its raw poses as callback observations.

The bounded finding is Level3 `tasciag1`, frame0: the former raw maxZ and its
float32 midpoint differed by `0.00048828125` game units from actual captured
callback vertices. The canonical world calculation matches that original
exactly. Rounded boxes already agreed; no audible, gain, pan or waveform
difference was established. Other actual-callback bridge endpoint observations
are arithmetic controls on a model without sound events.

## Implementation boundary

`SceneEvents` supplies unchanged original proxy placements to
`NativeProxySoundBounds`. The cache copies each valid ordinary owner's type6
placement into its own matrix and uses the canonical world helper for valid
integer endpoint motions. It never reads the fractional display geometry or
shares mutable collision-query cache state. Missing/invalid original placement
and unsupported motion keep the prior local-pose/display-matrix fallback.

The audio cache retains separate raw initialization/reset and rounded endpoint
states, existing adjacent union/reverse/wrap selection, midpoint arithmetic,
replay capture/restore and native archive behavior. `004aac30`'s cue still
consumes the previous box before scripts and `004aab00`'s bounds refresh. The
only scene integration change is the constructor's explicit placement option.
Rendering, sample rates, gain, pan, ranges, vehicles and collision are unchanged.

## Focused validation

Six directly affected checks passed with zero failures in
`evidence/native/PD022-audio-focused-tests-20261026.txt`:

- The sound-bearing original callback's raw initial/reset box and midpoint
  match float32 bits; rounding and replay/native restore boundaries remain.
- Changing the displayed transform or the supplied placement object afterward
  does not change the copied original endpoint calculation.
- Missing/invalid placement and unregistered-motion fallback match the exact
  preserved pre-PD022 evaluator; vehicle owners remain excluded.
- All354 historical raw-key rounded boxes and128 prior-box selections remain
  exact through the new canonical endpoint path.
- Existing raw/reset versus replay/native archive checks pass.
- Actual `SceneEvents.update` still emits a playing quarter's cue using its
  previous box before script and bounds refresh, including hidden actors.

The tests took102.951192ms. No original capture, full suite, build, browser,
Wine or campaign was run for this correction. The diagnostic investigation's
earlier missing-output-buffer error remains preserved in its own evidence;
there was no product-test failure. Root owns independent final review and the
next distinct combined build. The earlier BjW5GLyA archive remains historical.

Before/final source snapshots, exact diff, original evidence and test hashes
are bound by `evidence/native/PD022-validation-handoff-20261026.json`. These
checks establish the stated arithmetic and lifecycle boundary; they do not
establish audible or whole-game parity.
