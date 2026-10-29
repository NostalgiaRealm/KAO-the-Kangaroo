# Pickup result and extra-life displays

The source has two singleton world-space displays, separate from pooled pickup particle class15. `41aff0` records an extra-life display when the new unsigned coin count is divisible by50. `41b080` records the result of a random pickup and remaps result8 to display12 (`bonus/8-hurt/output.bin`). A new display replaces the previous record of the same kind. Both producers copy the **collected pickup position**, not the player's position. `4678f0` calls the life producer after adding coins and before the inventory life increment; random-result display starts immediately after selecting the result, before applying it.

`NativePickupPopups` implements these records without duplicating the existing inventory mutation, sound or particle producers. Its inputs are prepared world coordinates. `awardLife(newCoinTotal, pickup.position, tick)` and `revealRandom(result, pickup.position, tick)` are the integration points. `update(tick)` uses the125Hz simulation clock; clearing expired flags on this clock instead of only on draw removes render-rate dependence. `stateAt()` is a pure presentation query.

The life display is submitted through age125 inclusive; the random display through age250 inclusive. Their Y displacement is `0.3*age + 0.002*age*age`, with the original PC24 operation order. Life alpha is calculated with31-tick ramps and random alpha with62-tick ramps. The original life code `41a250` **does not pass its calculated alpha to the model**: it changes blend mode and draws with255. Billboard random results also force255. These behaviors are retained. Model random results receive the calculated alpha; result12 additionally enables the original stencil state while partially transparent. This is a description of source behavior, not an inferred fade correction.

`41a680` submits both popup records at the end of each world pass, life first and random second, after ordinary pickups and the active checkpoint. The life display inherits pass depth-write. The random display explicitly enables depth-write at alpha255 and disables it otherwise, then restores depth-write1. `createPickupPopupVisuals` assigns the corresponding world-order tuple directly, after ordinary world ordering. The broader inherited state after these draws is documented in `native-world-draw-order.md`.

Models and texture sheets are the original pickup assets. Sizes/scales come from `419260`: models generally0.5, speed models9/10 and hurt12 at0.25; billboard0/4 are32×32 and1/6 are64×64. All nine shipped bonus models, including `3-active`, have one30- or31-frame motion and use `419de0 → 4136d0 → 415580` normal shading. The static constant-color model branch is unused by this corpus. Popup instances share source animation positions but have separate model color buffers/materials, shaded after setting the current pose and position. Their views retain original command opacity and sidedness.

`419de0` computes global frame `tick >> 2`; its quarter-frame weight is converted to an integer before being passed to the animation routine, yielding zero for all four tick phases. `nativeBonusModelFrame(tick, frameCount)` returns `{sourceFrame,targetFrame,weight:0}` and wraps at the supplied positive motion length. This same source helper serves ordinary pickups and the active checkpoint; the checkpoint animation is not relative to its placement time.

The sprite helper uses the original upright projection: transform world-Y top/bottom points into native view space, expand width horizontally there, reject the entire quad if any vertex is nearer than16. Its shared authored-billboard transform was corrected to the source PC24 addition order: `494e60` adds X+Y then Z for outputX, Z+Y then X for outputY/Z; `42e7f0` adds Z+Y then X for all components. Mixed-product original fixtures cover this distinction.

`41be00`, reached by a full scene/reset path, clears the two active flags only. Native checkpoint `41b0f0` does not archive these globals. Accordingly, `restore(snapshot,{mode:'native-world'})` retains current popup records; `{reset:true}` clears flags; component replay restores all record fields. A normal scene creates a fresh manager, which is inactive as after native reset. Renderer construction/disposal does not change inventory or source record state.

Integration order is `visuals.update(manager.tick)`, ordinary model draw-view synchronization, ordinary world ordering, `visuals.prepareRender()`, then fog/additive preparation and render. No additional `scene.lightModel` call is needed: the popup renderer owns and updates its instance lighting after pose. It owns/disposes model geometry shells, materials and draw views; shared scene texture cache ownership remains with the scene.

## Validation scope

`tools/native/emulate_pickup_popups.py` executes unchanged original code with gameplay FPCW007f. Its captured backend leaves replace only GPU draw, texture lookup, model draw entry, animation-information queries and sound playback; it does not rasterize or launch Wine. `evidence/native/pickup-popups-emulated.json` records:

- 883 original popup samples covering all lifetime boundaries and model/billboard/hurt paths, with exact position, alpha, blend, depth and stencil comparisons.
- 8 life and11 random producer calls, including replacement data and the result8→12 mapping.
- 64 original `419de0` animation calls, all with zero interpolation weight.
- 12 original `4441e0` sprite calls with mixed matrices and near-plane rejection.

The companion authored-billboard fixture now has328 original loader records and56 draw calls, including both mixed-product transform variants. Focused tests also cover simultaneous records, checkpoint/full-reset/component replay boundaries, source frame wrapping, per-pass renderer order, independent color buffers, shared animation attributes, disposal and canceled loading. Native/browser pixel comparison of these popups remains unperformed; passing arithmetic and renderer-contract tests does not establish pixel parity or full campaign completion.


## Production integration and browser checks

`SceneEvents.pickupPopups` updates at the125Hz clock. `NativePickups` calls
its two producers only at original collection points. Component replay
archives both records; native world checkpoint capture excludes them; a full
reset clears their active flags. Actual geometry draws run after ordinary
model/world preparation and before fog/additive preparation.

Ordinary model pickups also now own their lit RGB buffers while sharing
animated positions. Their source-global four-tick frame clock and the active
checkpoint use zero quarter-frame interpolation, confirmed by419de0. The
checkpoint uses global time, not time since placement. Ordinary sprites now
use the same exact4441e0 upright-corner transform and16-unit whole-quad
rejection as popups, including camera roll.

Production `index-DeaomcWs.js` passed780 source tests and four browser
regressions (58.8seconds): all65 scenes plus five returns, both campaign
save/disposal checks, and Level4 active entry. Separately,
`tools/validate_pickup_presentation.mjs` exercised all11 random outcomes and
the life award at five ages (60 real-asset WebGL cases). Every active case at
age100 produced visible pixels, all expired draws disappeared, there were no
WebGL/browser errors, and GPU counters returned from42geometries/23textures
to0/0 after disposal. This is an isolated renderer fixture, not earned
collection or a native pixel-match claim. Evidence:
`evidence/browser/pickup-presentation.json`, `.png`,
`pickup-presentation-integration-tests.txt`.
