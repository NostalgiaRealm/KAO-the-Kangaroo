# Native world draw order and display state

The Windows executable submits world geometry in source array order, in two passes. It does not sort world alpha geometry by camera distance. `src/world-render-order.js` separates that owner order from material state so blend0 geometry can share a Three render list with alpha geometry without changing its blend equation.

`448d60` invokes world, pickups, authored billboards, characters, hero, an empty Windows hook, and cutscene objects, first with pass0 and then pass1. `4aa3b0` traverses static, moving, pushable, and proxy objects in that order; this differs from the static/pushable/moving file layout. Sea, particle groups, hero shadow, character shadows, and the empty Windows flare hook follow both world passes.

The ordering API is `setNativeWorldRenderOrder(mesh, {pass, family, index, subdraw, command})`, followed by `compareNativeWorldRenderItems` for the world render list. The family names are exported in `NATIVE_WORLD_FAMILIES`. `index` is the original array/character-registry index. `subdraw` keeps complete model/reflection draws together; `command` is the source display-block or model-command order within that draw. The tuple has no invented fixed capacity. All annotated draws use Three's transparent list, including `NoBlending` materials. Depth, material identity and Three Group ordering do not override the source tuple. Unannotated background objects retain their explicit render order. Integration must annotate all world owners, including model views after their material synchronization.

## Map display stream

`46d8f0`, `46dda0`, and `470a50` establish these fields:

- The two counted display lists are pass0/pass1 lists. They are not a sidedness flag.
- Display-info bit0 enables double-sided drawing. Bits1–2 select blend0 opaque, blend1 ONE/ONE, blend2 SRCALPHA/INVSRCALPHA, or blend3 ZERO/SRCCOLOR. Higher bits count strips.
- The second **unsigned byte** of each strip header is its diffuse alpha. The normal Windows upload replaces vertex alpha with this byte; it does not multiply by owner alpha.
- Owner alpha255 selects the corresponding list. Any other byte skips pass0 and draws both lists, in original order, during pass1. A header blend0 then falls back to blend2. Explicit blend1/2/3 remains unchanged.
- Untextured map headers (`texture & 0x8000`) select no texture and blend0. Cached model headers use the texture identifier directly, so that high-bit rule does not apply to them.
- Expanded explosion triangles preserve strip alpha and display-list selection, and force double-sided drawing. Ordinary deformations do not automatically imply expanded triangles.

`nativeMapBlockState` implements selection/state only. `applyNativeWorldDrawState` changes the material's blend/depth/fog policy without changing opacity, vertex alpha, alpha testing, or texture color-key interpretation. Its optional `side` is supplied by the mesh owner because map index conversion and model reflection transforms have different winding conventions.

The audit of all53 distinct shipped Windows maps found14,126 display blocks:13,074 opaque single-sided;645 opaque double-sided;195 alpha single-sided;60 alpha double-sided;131 additive;21 multiplicative.1,028 blocks have a strip alpha other than255. There are2,509 strips with alpha0; treating that byte as an unconditional visibility flag is incorrect, since blend0 can still draw RGB. Texture alpha testing remains a separate renderer state.

## Owner policies

`nativeWorldModelPasses` returns owner descriptors `{pass, passMask, actorAlpha, blendMode, depthWrite, depthFunc, reflected, policy:'owner'}`. The model adapter still applies native command-alpha multiplication and the pass-mask test. These descriptors do not replace visibility tests, source model texture crossfades, or reflection geometry.

| Owner | Native submission |
| --- | --- |
| Character, effective alpha255 | Mask1 in pass0; mask2 in pass1 only when model+ac says alpha commands exist |
| Character, alpha1–254 | Mask3 in pass1, blend2 |
| Character, alpha0 | No draw |
| Ordinary cached proxy | Alpha<255 skips pass0; otherwise select mask1/pass0 and mask2/pass1. The primary geometry uses hardcoded actorAlpha255 even when the owner fades. Reflection uses ownerAlpha. |
| Activated/deformed proxy | Calls the inner map renderer with pass0 even from outer pass1. Alpha<255 consequently draws nothing. At255, outer pass1 may redundantly submit opaque geometry; strict depth rejects equal-depth fragments. |
| Pickup and thrown glove | Mask3 in pass0, alpha255, blend0 |
| Hero and idle prop | Mask3 in pass0, owner alpha; blend0 at255 and blend2 below255; depth writes remain enabled |
| Hero accessories and death angel | Mask3 in pass0, blend2, inherited pass0 depth writes |
| Hero hurt overlay | Separate pass1 red draw, alpha255−bodyAlpha, only while body alpha is nonzero/below255 and health is positive |
| Cutscene objects | Mask1/pass0, mask2/pass1. The ordinary path inherits blend0 after the preceding character/hero renderer resets it. |

Character reflections follow the complete normal draw for that character. The character registry allocator `43bac0` reuses the first free slot. Boss3's cloud is allocated in this same registry by `40e5f0`; in the normal fresh scene it follows the previously created enemy entries. Its family is character, not particle or hero.

`41a680` draws ordinary pickups in source order, each followed by its reflection, then the active checkpoint record at523618 and its reflection. During pass1 their ground shadows occupy the equivalent pickup order. Acquisition popups `41a250`/`41a410` follow both lists in both passes. The latter can reset Z writes to1; this source state leak is a boundary callers must retain or explicitly classify as a correction, rather than assuming every pass1 draw has identical inherited state.

`46bfc0` draws the thrown glove first in the hero family. `46c3b0` then draws the hero's reflection, body, accessories (with their reflections), and idle prop (with reflection). The death angel follows the body helper. Cutscene objects follow the whole hero family. `NATIVE_HERO_SUBDRAWS` supplies ordering labels for this sequence; nested reflection positions still belong to the owning adapter.

## Depth and fog

The original state2 values7 and5 map directly to D3DCMP_GREATEREQUAL and GREATER in `rdx6f.dll!10005760`; the original geometry carries reciprocal depth. With Three's standard depth buffer these become `LessEqualDepth` in pass0 and strict `LessDepth` in pass1. Pass0 starts with depth writes enabled, pass1 disabled. Owner-specific state changes, including the pickup-popup leak, are not inferred away.

Blend0/2 restore configured fog. Blend1/3 disable ordinary D3D fog. The separate additive vertex-upload helper retains the native far-fog fade and byte-alpha premultiplication for mode1; this module does not duplicate those color operations.

## Validation and limits

`tools/native/emulate_world_draw_order.py` executes original448d60,4aa3b0,470a50,46d8f0,4aa480, and43c040 under the measured gameplay x87 control word007f. It captures GPU calls and projection/model helper boundaries. The artifact `evidence/native/world-draw-order-emulated.json` contains144 map strip-state cases,10 map-list selections,72 proxy call cases,40 character/reflection cases, and the world-family traversal. The character fixture runs the real alpha multiplication/conversion with a distance factor of1; model projection and floor visibility are controlled boundaries.

`tests/world-render-order.test.js` compares the helpers with those executions and exercises the actual Three render-list implementation with shuffled owners, mixed opaque/alpha materials, groups, and camera depths. This is source control-flow/state validation, not native raster or full-scene image parity. Owner view creation, index winding, reflections, secondary textures, and stateful popup integration require their own evidence. The map audit is reproducible with `tools/native/audit_world_draw_metadata.py`; it reads original files and changes no original asset.
