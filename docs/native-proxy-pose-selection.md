# Ordinary proxy pose selection — PD015 proposal

This proposal was recorded on 2026-10-26 before product edits. It concerns the
source and target frame selected for ordinary animated map models. It does not
change the remaining model matrix arithmetic or infer an original defect.

`4ad5c0` installs `4ac6e0` as the proxy pose/collision callback. Ordinary
animated owners call `4136d0`, which supplies current and selected-next integer
frames to `411d70`, with the quarter tick as the blend weight. The next frame
is the previous frame when reverse is enabled. At either endpoint, flag
`0x200000` chooses wrapping; otherwise the selected endpoint is retained.
Flag `0x100000` admits interpolation. Paused owners retain weight zero; a
flag-clear owner calls `413360`, whose target is frame zero with weight zero.
Vehicle owners have their own earlier branch and are outside this proposal.

The port's `SceneEvents.render` instead calls
`actor.animation.interpolated(actor.frame + quarter / 4)` whenever playing.
This always chooses the following frame. Subtracting the quarter would still
be incorrect: it changes which key supplies the source reversal/group policy.
The correction must retain the current integer frame as source and explicitly
select its target, then use `poseBlendedModel` with those two frames and the
original weight.

The shipped Bonus16 initialization script sets `a_kolo1`, `a_kolo3`,
`a_kolo5` and `a_kolo7` to reverse. All four are enabled on Normal, use motion
zero, and have the interpolation flag. The original script and all sampled
model groups/motion keys match their extracted original bytes. The new bounded
fixture executes actual `4ac6e0`, `4136d0` and `411d70`, including their original
quaternion, matrix and vertex operations. Projected rendering and plane
refresh are disabled to isolate posed world vertices; no arithmetic or frame
selection instruction is substituted.

For all four wheels at frame4, the current pose differs from the original by
approximately3.331 world units at quarter1 and9.992 at quarter3. Merely using
the original explicit source/target selection reduces the residual to
0.00006103515625. The original reverse frame0 endpoint is clamped for these
shipped flags. A stopped reverse wheel and a forward control retain only the
small residual. Twelve separate original callback cases cover both endpoints,
both directions, loop/clamp flags, disabled interpolation and pause. The flag
variations are controlled cases, not claimed Bonus16 configurations.

The Level3 conveyor and Level8 bridge were also sampled through the actual
render callback. Their residuals remain0.00048828125 and0.0001220703125. Thus
those residuals exist independently of the older support-matrix comparison,
but their remaining causes are outside PD015. No visible pixel or gameplay
effect is assigned to those small differences.

Proposed implementation:

1. Add a small shared selector returning current integer source, selected
   integer target and weight, preserving reverse, interpolation, pause and
   endpoint flags. Keep source-key reversal semantics intact.
2. Add a `ModelAnimation` entry point for an explicit frame pair, using the
   existing `poseBlendedModel` and display-vertex update. Use it only in the
   ordinary map-proxy render loop. Preserve separate vehicle and film/hero
   interpolation entry points.
3. Use the same selector in the new PD013 proxy support adapter. Preserve the
   support path's raw key at weight zero and single SLERP at nonzero weight;
   support and rendered poses intentionally have different native paths.
4. Check the15 original posed cases with the retained matrix residual bound,
   exact selection in the12 callback boundary cases, source-key reversal,
   and directly affected support cases. No campaign or broad suite rerun is
   needed for this selection correction.

Evidence: `evidence/native/proxy-render-pose-original-20261026.json`,
`proxy-render-pose-comparison-20261026.json`,
`proxy-render-pose-inputs-20261026.json`, and
`proxy-pose-selection-original-20261026.json` in the same directory. These are
controlled original-instruction checks, not a native live session, floor
traversal or browser screenshot comparison. Product source is unchanged by
this investigation.
