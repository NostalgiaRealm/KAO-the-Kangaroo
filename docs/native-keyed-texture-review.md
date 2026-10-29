# Keyed texture and filtering review — 2026-10-26

This is a source/evidence review for the post-decompilation change register. No product source, prepared image, build, original file or running game was changed. It establishes an alpha-test mismatch in the ordinary renderer path, plus separate filtering differences. It does not establish screenshot parity or the texture format selected in the current Wine reference.

The source is installed `rdx6f.dll` 1.18.6, SHA-256 `7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f`. Readable functions are in `recovered-source/modules/installed-rdx6f.dll/attempt-0002/export/functions/`. Its 452-function export was verified by the separate decompilation pipeline. The focused machine-code capture is `evidence/native/keyed-alpha-audit-20261026.json`, SHA-256 `b394fd5385859536c224c403223b703af607bfd39368d24dd27a87890386ca69`; reproduce into a **new** output path with `re-python tools/native/audit_keyed_alpha.py --output <new-path>`.

## What the original renderer does

`10005760`, engine state3, binds a texture and tests its recorded mode at `10031d40 + handle*0x234`. Mode1 enables keyed handling; modes0/2 or no texture disable it. `100064e0` stores the caller's texture mode in that record.

`10005680` chooses between two device paths. The normal path calls `SetRenderState(ALPHAREF=24,8)`, `SetRenderState(ALPHAFUNC=25,4)` and `SetRenderState(ALPHATESTENABLE=15,1)` for keyed textures. Compare value4 is **LESSEQUAL**, not LESS or GREATER. Disabling the key changes the comparison to ALWAYS8 and disables alpha testing. The focused capture executes all four combinations of enabled/disabled and normal/legacy path with correctly popping COM stdcall stubs.

The recovered C for `10005680` incorrectly displays the enabled argument as constant8: it loses the stack cleanup at the preceding COM call. The instructions at `100056c0` read the real argument from `[esp+8]` after the callee has popped its three arguments. The machine-code trace, not that inferred C constant, establishes the enabled/disabled behavior.

Initialization `100054f0` sets these stage0 values:

| D3D texture-stage state | Value | Meaning |
| --- | --- | --- |
| ALPHAOP4 | 4 | MODULATE |
| ALPHAARG1=5 | 2 | TEXTURE |
| ALPHAARG2=6 | 0 | DIFFUSE |
| MAGFILTER16, MINFILTER17 | 2 | LINEAR |

Names and numeric values were checked against the local DirectX header `/home/rick/Documents/d7vk_XP/include/native/directx/d3dtypes.h`. The captured initialization calls independently establish the numbers. The alpha test is a pixel comparison against a reference, separate from the later blend equation; see Microsoft's [alpha testing description](https://learn.microsoft.com/en-us/windows/win32/direct3d9/alpha-testing-state).

Packing function `10007070` classifies RGB **before** packing: mode1 pure black receives alpha255; every other RGB receives alpha0. This is an **inverse key mask**. The existing `texture-key-emulated.json` already captured the classification; the new 36-case capture additionally executes complete packing using controlled A1R5G5B5 and A8R8G8B8 masks. Even RGB(1,0,0) is classified nonkey before any old-format color quantization.

Diffuse upload `10004f30` / `100051f0` preserves the supplied packed diffuse in modes0/2/3. Mode1 additive upload changes diffuse RGB and forces its alpha to255. The existing, source-hash-matched `additive-upload-emulated.json` supplies these executions; the new report selects and verifies its 40 relevant polygon cases without rerunning that exhaustive fixture. Thus ordinary alpha testing sees inverse texture alpha multiplied by uploaded diffuse alpha; additive testing sees inverse texture alpha multiplied by1.

## Consequence for the current port

Prepared keyed PNGs use conventional alpha: black0, nonblack255. Let `C` be the filtered conventional coverage and `D` the uploaded diffuse alpha normalized to0..1. Under the native inverse-mask path, the ideal continuous predicate is:

```text
pass when (1 - C) * D <= 8 / 255
```

For opaque diffuse `D=1`, that becomes `C >= 247/255`, approximately96.86%. The current standard Three alpha test instead accepts `C*D >=0.5`. For example, half-covered opaque edges pass the current material and fail the native test. With `C=.9,D=.1`, the native predicate passes and the current material fails. These are algebraic examples, not rasterized pixel measurements. The exact equality boundary still depends on the driver's alpha precision/rounding and interpolation.

Replacing `.5` with `8/255` would be the wrong comparison. Replacing it with `247/255` is equivalent only for opaque diffuse and the same filter footprint. A faithful helper must retain the filtered coverage separately, reconstruct inverse alpha, apply the **uploaded** diffuse alpha, and test that result. This must occur before an additive material hook replaces its fragment alpha. Nonkey materials must continue to have no alpha test.

The same native texture-stage result also feeds blending. Under source blend2, inverse texture alpha is used by SRCALPHA/INVSRCALPHA. A product correction must not quietly retain conventional coverage for blending while claiming the whole native pipeline is reproduced. In particular, a fully nonkey texel has inverse alpha0: unusual fade behavior for a keyed texture can be original behavior. The ordinary opaque case is well established; the owner/blend combinations should receive their own focused fixtures before expanding a correction to every keyed consumer.

Direct affected paths are `src/scene.js:128` (world material) and `src/scene.js:309` (mode1 model material). The same approximation exists in `src/authored-billboards.js`, `src/bonus-visuals.js`, `src/pickup-popup-visuals.js` and the bomb branch of `src/ballistic-hazard-visuals.js`. Each is a candidate only where its loader/owner is verified mode1. `src/model-draw.js` copies/clones material state and must preserve any added shader policy. `src/world-rendering.js` and `src/reflection-visuals.js` also clone materials. `src/model-lighting.js` and `src/native-additive.js` own composable shader hooks that the correction must respect. Do not change nonkey portal ring textures; their loader mode is0 and their transparency comes from additive RGB.

## Device and texture-format boundaries

The legacy branch uses render state41 COLORKEYENABLE. `100021a0` clears the device-record flag at `+0x2fb4`; specific ATI Rage Pro IDs, 3dfx Voodoo1, and NVidia Riva128 branches set it. The selected-device address is `10028dd4 + deviceIndex*0x2fc4`. This is a vendor workaround flag, not a general runtime capability test. The normal modern-vendor branch retains0. No current Wine memory was read, so the actual selected flag is not claimed.

At `10006d3d`, hardware-key setup supplies source-key flag8 and low value0. The high value is0 for indexed8 or0xffffff otherwise. The COLORSPACE flag is absent, so this should not be read as a requested inclusive full-RGB range. Microsoft's [SetColorKey contract](https://learn.microsoft.com/en-us/windows/win32/api/ddraw/nf-ddraw-idirectdrawsurface7-setcolorkey) distinguishes a single key from a flagged color-space range. The new audit captures the supplied values; it does not emulate the hardware driver's key/filter policy. NVIDIA's contemporary [Color Key in Direct3D](https://developer.download.nvidia.com/assets/gamedev/docs/ColorKey.pdf) explains that key/filter behavior can be implemented through alpha and vary with texture format. It is contextual documentation, not proof of this game's current driver output.

Texture enumeration `10005d50` tries mode0 at32/16/8 bits, mode1 at32/16 and mode2 at32/16. A later successful selection overwrites an earlier one. Callback `10005f50` rejects 16-bit mode1 formats whose red mask has4 bits; it accepts the standard A1R5G5B5 form and routes the standard A4R4G4B4 form to mode2. Therefore a device offering the usual formats can use A1R5G5B5 keyed textures while rendering to a32-bit framebuffer. **Framebuffer color depth does not select the texture format.**

There is an additional original edge case: the indexed32 upload in `100069b0` copies palette RGB with alpha0 and bypasses `10007070`. The new focused fixture confirms that for black and white. Thus the inverse-mask claim is conditioned on a packing path that actually applies it, as the normal selected16-bit keyed path does. A device offering only32-bit keyed formats could behave differently. The report does not pretend to have captured current format enumeration.

The user's requirement remains explicit: keep full-color port output and source RGB. Do not introduce A1R5G5B5, RGB565, a16-bit framebuffer, or near-black RGB quantization into the port. The binary key classification and native state comparison can be reproduced using full-precision RGB and a separate mask. That preserves the requested color improvement while making the transparency rule explicit.

## Filtering and mipmaps are separate corrections

`100054f0` initializes linear minification/magnification. `10005760` state0 sets both to LINEAR2 for source0 and POINT1 for a nonzero source value. Its state cache skips identical repeated values; the five-transition capture proves two API calls for changes and zero for repeats. State7 controls FOGENABLE28 and does not reset the filter. World/portal draws inherit the currently selected filter. Main executable `00406130` toggles state0 using `004e4828`; only its ILT thunk references it in the current export. This does not prove a user-visible filter toggle or a current live setting.

The original texture constructor `10006be0` calls `10002030` with descriptor flags0x101007, caps0x1000 TEXTURE, caps2=0x14, and no mipmap count. The captured first CreateSurface descriptor has no MIPMAP or COMPLEX caps and no DDSD_MIPMAPCOUNT flag. Upload `100069b0` copies that one image; `100065f0` updates that same level directly or through a temporary system-memory surface. This inspected loader/update path does not create or populate a mip chain. The initialization/state wrapper does not request D3DTSS_MIPFILTER. Wrapper-forced filtering remains a separate current-runtime question.

`OriginalScene.texture()` currently uses SRGBColorSpace, LinearFilter magnification and LinearMipmapLinearFilter minification with generated mipmaps enabled by Three's normal texture default. `src/procedural-texture.js` inherits those settings into generated DataTextures. Consequently, even the same UV and alpha rule can sample a different footprint from the original single-level texture path.

There is also the already documented color-space mismatch: GPU sampling of an sRGB texture filters decoded RGB, while the original untagged legacy texture bytes are filtered as stored component values. The current `applyNativeColorModulation` re-encodes **after sampling**, which cannot undo a different bilinear mixture. A proposed raw-byte texture path must update the shader hook coherently; merely setting NoColorSpace would make that hook encode the already encoded sample a second time. Custom sea/sky/particle shaders also need review before changing a shared loader.

Suggested separate register entries are: (1) keyed inverse-alpha comparison/owner blending, (2) single-level minification and explicit filter inheritance, and (3) encoded-byte RGB filtering. Keeping them separate makes a focused GPU fixture able to attribute a changed edge to its actual cause. Test opaque and faded diffuse, point/linear edges, mode1 additive alpha, ordinary mode0 textures, and material cloning. Then compare a matched32-bit original/browser view. No such product changes or new GPU comparisons were performed in this review.

## Subsequent implementation status

PD004/PD005 have since corrected single-level sampling and stored-component RGB
interpolation, with focused GPU evidence in
`evidence/browser/PD004-PD005-texture-webgl-final-20261026.json` and the separate
change register. The earlier “current port” descriptions above are the retained
pre-correction review. At that stage, keyed-alpha policy remained unchanged
pending the owner and actual selected-device investigation. No 16-bit RGB
quantization was added.

PD009 subsequently completed that investigation and implementation; see
`native-keyed-owner-review.md`. A bounded menu-only original reference capture
confirmed a logical 32-bit framebuffer, the normal inverse-key path and the
selected keyed texture format. The corrected standard-material hook now uses
the source inverse-mask comparison and uploaded diffuse alpha. Keyed blend2
has an explicit Section 8 original-defect correction so nonkey butterfly texels
remain visible while fading. This distinction is documented rather than
presented as exact original fade behavior. The accepted isolated GPU report is
`evidence/browser/PD009-keyed-alpha-webgl-20261026-b.json`: 19 checks passed,
with no page, console or network errors and stable source hashes. It is not a
native butterfly raster comparison or final-build validation. The separate
animated BMP/TGA preparation mismatch is registered as PD010.
