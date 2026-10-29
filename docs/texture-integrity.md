# Shared model textures and prepared image integrity

The placed checkpoint was missing its texture because preparation assumed every model owns an adjacent image. The original loader explicitly shares the available checkpoint's texture with the active model. The Windows hero's cosmos and bottle accessories use the same ownership pattern.

| Model | Texture owner | Native evidence |
| --- | --- | --- |
| `bonus/3-active/output.bin` | `bonus/3-avail/output.bin` | `00419260` loads the available texture and passes the same handle to both models through `00415af0`; pseudocode lines 45–46 and 81–82. |
| `charact/denis.win/cosmos/output.bin` | `charact/denis.win/output.bin` | `00461220` Windows branch; child load at `4613d1`, hero texture getter at `4613db`, setter at `4613e6`. |
| `charact/denis.win/bottle/output.bin` | `charact/denis.win/output.bin` | Same branch; child load at `4613f9`, getter at `461403`, setter at `46140e`. |

The getter `00415b30` and setter `00415af0` access model offset `0x28`. The Dreamcast accessories explicitly load their own images and are not aliased. The source excerpts are preserved in `evidence/native/pseudocode/00419260.c` and `00461220.c`.

`tools/prepare_assets.py` now records these three exact relationships in `SHARED_MODEL_TEXTURES`. Preparation resolves the owner's existing image and rejects an absent owner/image. Each prepared child and manifest model entry includes `textureAlias` provenance. Only these three prepared model JSON files and their manifest entries/output hashes were regenerated; geometry and image pixels were unchanged. Original installation files were not modified.

## Focused integrity audit

`python3 tools/audit_texture_assets.py` writes `evidence/assets-texture-integrity.json`. The current audit covers:

- 303 model mappings and 65 scenes with 15,258 mesh groups: UV counts, finite UV values, vertex indices, texture references and referenced-image decoding.
- 771 unique referenced images, including procedural base images and animation frames reached through scene metadata.
- 1,279 hashed source image copies and exact decoded RGBA equality for their lossless PNG conversions; 135 color-keyed outputs are compared against the source with only pure-black alpha removal.
- All 12 original hashed `scene.cut` lists, compared with the prepared actor/model/texture-name lists.

The audit passes with zero integrity errors. Repeating/outside-unit UV coordinates occur in 12,617 groups and are valid. There are 711 native untextured map commands: bit `0x8000` selects no texture, rather than a texture-array index (`46d8f0`/`470a50`, documented in `native-world-draw-order.md`). The audit permits these while rejecting invalid textured indices. The 79 image-dimension notes are authored film texture headers declaring 1×1; prepared sampling uses the decoded image and original UV coordinates.

The 122 remaining null model defaults have explicit contexts: 114 film models receive texture overrides from their scene; three debug meshes and two transition masks are not ordinary textured model consumers; three authored film extras are absent from all original actor lists (`world/movies/intro/output.bin`, `intro-1a/obj-25.bin`, `intro-1a/obj-26.bin`). In particular, the original intro-1a actor list ends at `obj-24`.

Five uniform or transparent image findings are retained as notes, not repaired: the source green `bonus/8-avail` image; the source black film image; the white RGB shadow image carrying variable alpha; and the pure-black `802-3` and `906-14` keyed images. The latter are entirely transparent after the verified original black-key transform. None establishes a missing source texture.

`python3 tests/test_texture_assets.py` passes five focused shared-texture checks, including owner/image failure behavior and the three actual prepared mappings. This audit establishes mapping/data/conversion integrity; it does not prove native filtering, draw-state interpretation, visibility or whole-game visual parity. Browser checkpoint rendering is verified separately by the main task.


## Rendered checkpoint verification (2026-10-25)

`tools/validate_checkpoint_presentation.mjs` loads both checkpoint models through production `OriginalScene.model`, their original image, native command views and `nativeBonusModelFrame`. It renders every tick of the 30-frame available and 31-frame active cycles, including wrap. Both retain the original blue flag/red glove colors, change geometry across poses, hold pixels unchanged within each four-tick step, and wrap to the first rendered pose. The contact sheet is `evidence/browser/checkpoint-model-presentation.png`; the per-tick hashes are in the adjacent JSON. These isolated unlit close views establish mapping and animation presentation, not native scene lighting or camera parity. The initial color assertion incorrectly expected a gold area in every pose; inspection showed the original brown pole, blue flag and red glove. The corrected assertion checks the actually visible blue/red artwork and passes.

Production `index-D7-wt8RR.js` passes the ordinary placement test in 30.5 seconds. A fresh Normal game follows natural startup, skips only the in-engine intro, and places the checkpoint with Enter. Eight read-only samples show the original shared 128×64 image loaded and frames 19,22,24,27,29,2,4,6 advancing across the loop. All 170 loaded Level1 model draw owners have decoded images. Ordinary pause holds tick436 and the flag pose unchanged. There are zero page errors or missing assets. Evidence: `checkpoint-texture-integration.json`, `checkpoint-placed-gameplay.png` and `checkpoint-texture-test-results.json` in `evidence/browser/`.

The renderer now rejects an ordinary model with no original texture mapping instead of silently drawing it white; explicit film texture substitutions remain supported. Two focused loader tests pass. Intentional untextured world commands and dedicated mask geometry use separate paths and remain unchanged.


A separate focused `boss.04` entry check passes on the same build in 27.1 seconds. It uses an explicitly seeded isolated current-save fixture, then ordinary Continue/Start and at least125 simulated ticks. Both Windows accessories are visible, share the hero texture, and retain finite attachment matrices. The screenshot shows the helmet and back-mounted bottle textured. Evidence: `gameplay-entry-boss.04.json`, `boss04-helmet-entry.png`, and `texture-accessories-test-results.json`. This is rendering/startup coverage, not an earned Boss4 unlock or fight. Accessories previously assigned the hero map after loading; the new preparation aliases make their ownership explicit and allow the missing-mapping guard without changing their intended appearance.

No full regression suite, whole-scene browser sweep, Wine rerun or campaign migration was performed for this correction. The real Level11 campaign remains paused at4226 on its original immutable CRP runtime. `index-D7-wt8RR.js` contains these texture corrections.
