# Original transition masks and retry presentation

The original transition is an opaque model silhouette, not a uniform black
opacity fade. `457b10(duration,model)` begins a closing mask; `457ad0` begins
an opening mask. `4578e0` transforms and draws it. `55a0c8` is the `Mask`
configuration field (literal at `4d3528`). The shipped configuration loader
unconditionally writes1 to it at `44dbc6`, after parsing. `448d60` draws the
mask only when the main screen state `6473cc` is0 and this setting is enabled.

The separate plain-color fade is `453f70/453fb0`, drawn by `453dd0`. Both
systems use start clock `557d3c`, measured in **8ms logical ticks**.125 means
one second;500 means four seconds. Earlier port notes and the lifecycle event
incorrectly called these arguments milliseconds.

## Geometry and arithmetic

`457860` loads the existing original assets:

| Model | Source | Source SHA256 | Topology |
| --- | --- | --- | --- |
|0|`misc/mask-denis/output.bin`|`13f32d4b5b3db9468154d3550030fad42967285397b4615f8f18c1c482bd1a2e`|124 source vertices,120 triangles|
|1|`misc/mask-gameover/output.bin`|`5358ab4103f65b1d4b08f6eba1eb9cec2ca25a440547710e4dd8720dec7802e0`|327 source vertices,337 triangles|

All commands in both shipped models are opaque255, untextured and front-facing.
The prepared indexed geometry retains their aperture topology. The transform
starts with the source Y/Z swap, applies the model-specific translation
Z−45.95 or Z−.62, scales X/Y and scales Z to zero, then translates Z to32.
The earlier Z offset therefore has no effect on the final projected points.
Prepared model XY already equals native raw X/Z, so no additional axis guess
or model animation is used.

The scaling input is elapsed/duration for opening and
(duration−elapsed)/duration for closing. After duration, it clamps to1 or0.
The scale is `.004 + 4.996 * input^power`, with power5 for Denis and20 for
game-over; Denis additionally multiplies by the source float
`.41046690940856934`. Runtime arithmetic is PC24. The original CRT power
routine `4b4ac0` uses `FYL2X`, integer/fraction splitting, `F2XM1`, `FADD` and
`FSCALE`. Rounding a JavaScript `Math.pow` result to float32 does **not** match
all source values. `nativeMaskPower` retains the observed fractional rounding
order and matches every captured frame without a fitted lookup table.

`494f00` projects at view depth32 using the current projection focal lengths
and center. It does not select its own FOV. The fixed source reference is
640×480; the default focal lengths are320/300. The helper also verifies an
explicit400/400 projection. The native draw sets blend0, depth-write0 and
depth-function8(always), fills every vertex `ff000000`, then submits model
pass mask3 with actor alpha255.

Both mask directions clear their active state only when elapsed is **greater
than** duration. That clearing call still draws a terminal frame. The next
call draws nothing. Plain fades instead clear at elapsed **greater than or
equal to** duration; a completed closing fade keeps its final opaque color
until explicitly cleared. Plain fade alpha is integer elapsed×255/duration,
not a continuous CSS fraction. Native `453dd0` is before `4578e0` in the
renderer, so the mask is above the plain fade and native HUD.

## Integration and clock policy

`NativeTransitionPresentation` owns independent mask and plain-fade state.
`open(tick)` clears the plain fade and begins the125-tick Denis opening.
`close(tick,{duration,model})` closes the selected mask.
`fadeTo(color,durationTicks,tick)` begins the independent plain fade.
`advance(tick)` samples after the logical dispatcher; repeated calls for the
same tick are idempotent. Rendering only reads `frame`. Component capture and
restore are for deterministic replay; native checkpoint/bonus restoration
starts a new opening on the restored clock instead of restoring an old fade.

`NativeLifecycle` receives this object through its optional `presentation`
constructor argument and exposes it as `.presentation`. Its `update({tick})`
first checks the previous presentation state, then advances once in `finally`,
including blocked and healthy ticks. On retry it clears the old fade, opens
the Denis mask and samples on the restored player tick itself. The event is
`death-fade {color,durationTicks,startTick,mask}`. These durations remain native
ticks. Main may call `advance(tick)` again at the end of the logical dispatch:
it is idempotent when no new producer ran, while a late `close`, `open` or
`fadeTo` resets the sample key and makes the new request visible that same
tick. This resampling must not increment a timer or run another gameplay
update. Rendering continues to read the sampled `frame` without advancing it.

The original clears transition flags during rendering, so retry admission
depends slightly on render cadence. The port deliberately normalizes that
boundary to one sample per125Hz logical tick, after the dispatcher decisions.
This preserves source ordering and makes retry independent of display rate.
It does not alter the separate125-tick scene-request countdown.

With the controlled source counter equal to global tick+1, original dispatcher
`4485b0` produces these boundaries:

| Case | Start tick | Duration | Gated by | Dispatch tick with1/4/8-tick renders |
| --- | --- | --- | --- | --- |
|Ordinary death, lives remain|350|500|plain fade inactive|851 /853 /857|
|Ordinary death, zero lives|350|500|game-over mask inactive|852 /853 /857|
|Falling, lives remain|125|125|plain fade inactive and counter>500|500 /500 /500|
|Falling, zero lives|125|500|game-over mask inactive and counter>500|627 /629 /633|

The port chooses the first column's normalized1-tick-render behavior. Thus an
ordinary retry in the continuously sampled fixture occurs at death counter852,
not501. A zero-life ordinary death occurs at counter853. This is a state gate,
not an additional guessed delay. The fixture executes the complete dispatcher
up to its profiling tail; unrelated subsystem bodies are controlled inert
leaves while actual mask/fade getters, starters and consumers execute.

Confirmed producer callsites include:

- `451a30`: initializes both models and opens125 for non-`movie` scene names,
  including the menu; movie-prefixed loads skip that opening.
- `44cd20`: accepted regular/bonus-return/ending requests close Denis125,
  alongside the separate player-leave and transition countdown.
- `44aad0`: ordinary retry, bonus return, fresh scene and quickload branches
  clear the plain fade and open Denis125 after restoring/loading the clock.
- `4485b0`: ordinary death351..359 uses a white500-tick fade; falling126..134
  uses black125 with lives, white500 with zero lives. Zero lives additionally
  starts game-over model1 closing500. State7 is gated by the appropriate
  active state after counter500; there is no separate5581b0 gate for state7.
- The final movie shot closes124 at `44aad0`, gated by `45d190`; state16
  explicitly opens125 on the first outro shot. The separate DW2 playback
  tail (`448b80`) closes125. Their original branch fixtures, authored scope,
  runtime hooks and bounded reachability findings are documented in
  [native-cinematic-transitions.md](native-cinematic-transitions.md).

## Overlay and responsive adaptation

`createNativeTransitionMaskOverlay({container,signal})` loads the two prepared
models, with no new image asset or WebGL context. `update(presentation.frame,
{projection:nativeProjection(scene.referenceFov)})` writes a single opaque
black SVG path formed from the original indexed triangles. It is above the
HUD and plain fade. `resize(canvasRect)` aligns it to the actual canvas; its
640×480 viewBox expands horizontally on wide displays and vertically on tall
displays, preserving native framing at4:3. Disposal removes its DOM owner and
releases model references. Aborted/failed loading attaches no partial overlay.

Both models terminate at rectangular outer boundaries (Denis source
indices120..123; game-over75..78). These cover the native4:3 viewport even at
the minimum scale, but do not cover every expanded portrait/ultrawide viewport.
The adapter appends opaque bands only outside those verified source rectangles
where needed. It preserves every authored aperture vertex and adds nothing at
native4:3. A paused resize recomputes coverage immediately. This is an explicit
responsive framing adaptation. SVG edge antialiasing is also a browser
presentation adaptation; it is not claimed byte-identical to D3D rasterization.

## Evidence and limits

`tools/native/emulate_transition_mask.py` reads the unchanged executable with
SHA256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.
It executes original mask starters/consumer, CRT power, matrix helpers,
`494f00`, vertex color fill, plain-fade consumer and dispatcher branches under
measured x87 control `007f`. Only final model/sprite submissions and device
state output are intercepted for the visual fixtures. The source model loader
is not rerun; original vertex arrays come from the hash-preserved prepared
asset parser, and the output records their hashes.

`evidence/native/transition-mask-emulated.json` contains3,042 mask frames,
1,258 plain-fade frames,5,412 projected original vertices and12 dispatcher
sequences. `tests/transition-presentation.test.js` compares all of them exactly
and verifies DOM ownership, pause/replay, loading failure, and viewport bands.
Real `NativeLifecycle` tests cover all four normalized outcomes across seven
rendering schedules. The focused25-test log is
`evidence/native/transition-presentation-focused-tests.txt`.

```sh
re-python tools/native/emulate_transition_mask.py '/path/to/original/kao.exe'
node --test tests/transition-presentation.test.js tests/lifecycle.test.js tests/fall-recovery.test.js tests/player-archive.test.js tests/checkpoint-world.test.js tests/checkpoint-suspension.test.js
```

This is bounded CPU/source validation. It does not establish native rendered
pixel parity or a live earned death/ending sequence. Production browser and
native-session evidence, when collected, must be reported separately.

## Browser integration, Chvqe3gB

The production build passes905 source tests, eight Chromium regressions and23
Firefox158 trusted actions. The Chromium regression includes all65 scenes,
portal fixture entry/return, persistence/disposal and platform controls.
`tools/validate_transition_presentation.mjs` additionally passes60 real-asset
SVG cases: both masks, both directions,4:3/wide/portrait coverage, source
apertures over original HUD art, frozen resize, input pass-through and disposal.
Both representative PNGs were visually inspected. The first sampling attempt
misclassified pixels adjacent to antialiased edges; its evidence is retained,
and the corrected probes exclude both sides of those edges. No product change
was needed for that test correction.

`checkpoint-Chvqe3gB.json` is a fresh keyboard-only ordinary death/retry, with
no state injection: checkpoint128,16coins, lives3→2, health restored to100,
197 exact fade-alpha samples and125-tick opening on the restored clock.
The player was observed still dead at counter849 before retry. All991 samples
have zero browser/HTTP errors. This validates production timing/integration;
whole-scene native pixel/audio equality and a completed ending remain separate.
See `Chvqe3gB-validation-index.json` for the37-file hashed build/evidence archive.

## Bounded browser SVG validation

`tools/validate_transition_presentation.mjs` exercised the actual original Denis
and Game Over mask assets through `NativeTransitionPresentation` and
`createNativeTransitionMaskOverlay` in an isolated Chromium page. It used a
canvas background, original inventory HUD imagery, and an input button beneath
the overlay. The report is `evidence/browser/transition-presentation.json`.

All60 opening/closing snapshots passed across640×480,960×540 and480×960 at five
elapsed-time boundaries. There were85,070 strict triangle-interior pixel probes,
50,013 aperture probes, no mismatches, and no uncovered outer edges. Probe
classification excludes a symmetric1.5-physical-pixel antialias boundary. A first
probe attempt excluded only the inner edge and falsely failed on legitimate
outer-edge antialias pixels; its report/log are retained as
`transition-presentation-probe-attempt1.*`. No product change was made for that
probe correction.

Both source apertures remain visible at their native minimum closed scale;
opaque regions are fully black. Frozen-frame resizing immediately updates the
responsive outer bands. Canvas/button input passes through, disposal removes the
SVG/model references, and no page/asset errors were recorded. This validates the
SVG integration and documented responsive framing adaptation, not native pixel
identity or a complete gameplay transition. The tool closed its browser/server
before releasing the shared GPU window.
