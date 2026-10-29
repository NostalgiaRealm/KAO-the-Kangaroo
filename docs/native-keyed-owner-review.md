# Keyed owner closure and PD009 — 2026-10-26

PD009 implements the selected original renderer's cutout test and a separately registered correction for its keyed alpha-blend defect. It keeps full source RGB and the port's full-color framebuffer. It does not reproduce the original 16-bit texture color quantization. See the parent register in `post-decompilation-changes.md`.

## Evidence and actual selected renderer path

`evidence/native/keyed-alpha-audit-20261026.json` establishes inverse black-key packing, the `LESS_EQUAL 8` test, texture/diffuse alpha modulation and source upload behavior. The installed renderer SHA256 is `7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f`.

The additional menu-only capture is `evidence/reference/keyed-renderer32-20261026-a/report.json`, SHA256 `dd9014727c5af1372dbed6a0508e81f1fbfb8060432b493d741957570efa7ac0`. It used the configured original clone, only Escape through startup, no menu selection or level entry, read-only process memory and one owned-window screenshot. It confirmed:

- Logical 640×480×32 mode and a fresh D7VK 32-bit format log.
- Renderer device 0; legacy hardware-key flag 0 at selected device record+`0x2fb4`; fallback-key-format flag 0.
- Keyed mode1 format A1R5G5B5, alpha mask `0x8000`, packing widths 5/5/5/1. Mode0 selected RGB565 and mode2 selected A4R4G4B4. These texture formats are independent of framebuffer color depth.
- Three relocated original-code ranges matched the original DLL. The actual base was `0x071e0000`; no preferred-base assumption was used.
- The game exited, all cloned saves/INI/SET and four drive links were restored exactly, and all 21 protected original files remained unchanged.

Thus this reference actually selects the normal inverse-mask path, rather than the legacy hardware key or indexed32 upload exception. No claim is made that every possible original device selects it.

`tools/native/full_game/review_keyed_owners.py` retains a further four original `10005760(state5,mode)` executions with correctly popping COM stubs. Modes 0/1/2/3 select ONE/ZERO, ONE/ONE, SRCALPHA/INVSRCALPHA and ZERO/SRCCOLOR, respectively. Those calls leave the stage 0 alpha operation unchanged. The other original model/fade/upload receipts were reused without rerunning them.

The consolidated owner evidence is `evidence/native/keyed-owner-policy-review-20261026-b.json`, SHA256 `9c94c512a07e475f799a93d5e2300197dad07b769c4783ce70ef7f4654f44350`. The earlier report remains retained. Revision B adds explicit per-scene 1146 counts to correct inaccurate interim chat summaries; the saved original rows already contained all three scenes and 25 blocks.

## Shipped owners

Counts cover 65 prepared scene entries, including movie scenes; they are not a claim of 65 unique maps or an exhaustive runtime playthrough.

| Owner | Original mode/state | Scope |
| --- | --- | --- |
| World blocks | 675 mode1 blocks: 662 blend0 with strip alpha255; 13 blend1 with strip alpha128/150 | No directly authored keyed blend2/3 blocks found. Dynamic owner-alpha changes are not excluded. |
| Authored billboards | 9 blend0 and 319 blend1, all diffuse alpha255 | All 328 use keyed BMP textures. |
| Characters | Only `motyl1` and `motyl2` have `AlphaTexture=1`; all model commands alpha255 | 65 placements across 10 scenes. `43c040` selects blend2 for effective alpha1..254. |
| Pickup sprites0/1/4/6 |Mode1, draw alpha255, blend0 | The random-result popup forces alpha255 **before** selecting blending. Its sprites do not use the model fade ramp. |
| Pickup/checkpoint models |Mode0 | They are outside the keyed fix, including the shared active checkpoint texture. |
| Bomb billboard |Mode1, blend0 | Native descriptor alpha still affects the key test. Existing original samples include alpha203 and 242; the adapter formerly replaced that with255. |
| Sky |A separate latent custom cutoff exists | No shipped scene enables its keyed sky property; this shader is unchanged. |

The inventory verifies 140 referenced source BMPs against their retained PAK extraction records; all are 8-bit indexed source artwork. “8-bit indexed source” describes palette storage, not an imposed display-color limit.

Texture 1146 has a separate preparation error, registered as PD010. Native animated loading `4549c0→454590→453440` selects the shipped BMP frames, while preparation preferred coexisting TGA files. All three descriptors are keyed: level21 has 19 blocks, bonus23 has 4 and level23 has 2. There are 48 scene-frame references to 16 distinct frames, and 12 opaque plus 13 additive blocks. This is separate from the key-test shader rule. Static type0 textures legitimately prefer an existing TGA; that branch is not evidence of the same defect.

## Original defect and corrected policy

Let `C` be filtered conventional coverage from the prepared keyed PNG, and `D` be the uploaded diffuse alpha normalized to 0..1. Normal original packing gives inverse texture alpha `1-C`.

For blend0 and blend3, PD009 accepts exactly the shader predicate `(1-C)*D <= 8/255`. Blend3's color equation remains ZERO/SRCCOLOR; its alpha affects rejection, not its RGB blend factors. For additive blend1, native upload forces diffuse alpha255, so the test uses `(1-C) <= 8/255`. The hook retains the sampled coverage independently, after the additive hook has replaced fragment alpha with 1. Existing byte diffuse conversion and ONE/ONE RGB addition remain intact.

The defect is deterministic for a nonkey butterfly texel, not an inference from an unusual-looking screenshot. Original packing gives texture alpha0. Original mode2 upload preserves partial diffuse alpha. Stage0 MODULATE therefore produces alpha0; the original test accepts 0, then SRCALPHA/INVSRCALPHA assigns source weight 0 and destination weight 1. Every nonkey interior texel contributes nothing while the character has partial alpha. At effective 255, `43c040` switches to blend0 and its RGB appears. The exact-zero conclusion does not depend on filtered-edge rounding. The shipped butterfly configuration, executed owner/upload/packing/state evidence and observed selected format establish the original-code defect under this path. A live butterfly fade clip was not captured and is not claimed.

The prompt's Section 8 correction is restricted to marked mode1 textures drawn with blend2: test cutout coverage independently of fading opacity using `(1-C) <= 8/255`, then use ordinary diffuse alpha `D` for blending. This keeps the cutout shape stable while the butterfly fades. It deliberately corrects the original inverse-mask/SRCALPHA conflict rather than calling the resulting fade exact original behavior. Nonkey materials and original forced-opaque popup sprites retain their existing behavior.

## Implementation and focused validation

`native-keyed-texture.js` composes with `applyNativeColorModulation`; normal model/world/reflection clones reinstall that shared hook. `configureNativeTexture` records explicit key identity, set by the original scene loader for `.keyed.png` assets. The shader reads `sampledDiffuseColor.a`, independent of later fragment-alpha replacement. Per-material uniforms follow current texture and blend state through the existing render callback. The bomb visual now retains its original descriptor alpha. There is no texture-RGB rewrite, procedural-phase change or generic `.5` replacement for unrelated material types.

Focused checks:

- 8 source tests passed: explicit key identity, texture/material clones, blend-state selection, changing map/blend uniforms, additive composition, bomb alpha, and existing sampler metadata.
- 3 directly affected additive/fog/clone composition tests passed; the unrelated exhaustive arithmetic loop was not rerun.
- 19 isolated production WebGL checks passed with zero page/console/network errors and identical before/after source hashes. They cover opaque/faded key comparisons, alpha8/9, additive alpha replacement, mode3, the explicit blend2 correction, an unmarked-material control, clones and an actual butterfly texture texel.

The accepted GPU report and contact sheet are `evidence/browser/PD009-keyed-alpha-webgl-20261026-b.json` and `.png`. The first report remains retained: all 19 pixel expectations passed, but an incidental fixture favicon 404 failed its wrapper. Only the fixture HTML favicon was changed before the clean retry. These are working-source snapshot checks, not final-build verification or original GPU pixel parity. The isolated browser/server exited after capture. No campaign traversal resumed.

`evidence/browser/PD009-keyed-alpha-implementation-20261026.json` binds the implementation, focused test sources, fixture, documentation and retained evidence. Two independent read-only source reviews closed without findings. No duplicate tests were run for those reviews. The shared `model-lighting.js` hash also includes the separately owned PD011 arithmetic correction; this report does not attribute those math changes to PD009.
