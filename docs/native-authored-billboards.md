# Authored world billboards

The `bb2d` map section was already extracted but had no runtime renderer. There are **328 authored billboards in 14 scenes**. Nine in `boss.01` use keyed static texture 768 and blend mode 0; the other 319 use the existing keyed animated texture 966 and additive blend mode 1. The inventory is `evidence/native/authored-billboards-inventory.json`. No replacement artwork or invented particles are used.

`src/authored-billboards.js` implements the original `455200` loader interpretation and `418a20` render decisions. Evidence comes from the supplied executable, SHA-256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`.

| Prepared field | Native meaning |
| --- | --- |
| `unknown[0] & 255` | Vertex count, exactly 3 or 4 |
| `unknown[0] >>> 8` | Orientation: zero is camera-plane, nonzero is upright |
| `unknown[1] & 255` | Blend mode |
| `unknown[1] >>> 8` | Diffuse alpha |
| `unknown[3] \| unknown[4] << 16` | Diffuse color DWORD |
| `unknown[5]` signed | Linked moving-object index, -1 for no attachment |
| `uvRaw` | Unsigned texture coordinates divided by 256 |

The remaining fields are preserved; this renderer does not invent meaning for them. The disk record is 124 bytes and native runtime stride is 140 bytes. The loader initializes visibility to true. All shipped records are four-vertex upright sprites with no moving-object link; linked positioning is additionally checked with a controlled original-kernel fixture.

For the upright mode, the engine adds each corner's Y to the world position, transforms it to camera coordinates, then adds corner X in camera space. This preserves world vertical under camera pitch and differs from a normal screen-facing quad. The zero orientation transforms the center once, then adds X and Y in camera space. If any required vertex is nearer than 16 units, the entire sprite is omitted. Prepared Z reflection is applied once at the native geometry boundary.

Texture IDs with bit 15 set instead encode a solid RGB555 color. The source expands that *asset color* to eight-bit RGB and draws without a texture in pass 0. None of the shipped billboard records use this path. This is not a framebuffer color-depth restriction.

The source chooses pass 0 for blend mode 0; pass 1 for mode 1; and for modes 2/3, pass 0 at alpha 255 or pass 1 otherwise. Color/alpha remain original byte values. The adapter selects matching blend factors and preserves pass-0 depth writes / pass-1 no writes, with the standard-depth counterparts of native reciprocal-depth comparisons. Native fog remains enabled for modes 0/2; mode 1 is processed by the shared source additive-upload adapter. PD009 now applies the selected original renderer's inverse-mask comparison to explicitly keyed textures, preserving the additive upload rule. All 328 shipped authored billboards use blend0 or blend1 with diffuse alpha255. See `native-keyed-owner-review.md` for the owner inventory, current policy and separate GPU validation; the earlier CPU fixture did not exercise texture rasterization.

`448d60` calls `418a20(pass)` after pickups and before characters in each world pass. The normal command-list pickup renderer finishes with cull state 1: `414840` resets it before the second list even when that list is empty; the static `415d70` path does likewise. World traversal also ends at state 1. The authored renderer therefore uses double-sided geometry for this established normal path. Alternate face-list/debug rendering modes are not reproduced here.

## Integration

Create the visual before the scene's common texture animation and procedural preparation:

```js
this.authoredBillboards = await createAuthoredBillboardVisuals(this, {
  maps, bindings, difficulty: this.difficulty, signal,
});
```

Its materials join the supplied mutable `bindings[textureIndex]` arrays; texture 966 therefore uses the exact existing `.at` schedule, without a second timer. The helper calls `scene.worldOwner(mesh, {kind:'billboard', sourceIndex:index, pass, blendMode})` if available. Each mesh also retains `userData.nativeAuthoredBillboard`.

Call `.update()` after the camera's final transform and before world ordering, fog/additive preparation and rendering. It restores `mesh.visible` on every update, including after near-plane or difficulty rejection. `.dispose()` removes its objects, geometry, materials, and bindings; shared scene textures remain owned by the scene. Partial-load cancellation cleans up completed entries.

The source visibility accessors `43f7f0`/`43f820` are registered for `g_.bVisible` and `g_.vVisible` by the verified script table. `.resolve(command)` provides these handlers. No shipped scene script currently invokes a `g_` method. `.capture()`/`.restore()` provide deterministic replay state. **Native checkpoint/world archives do not serialize this visibility array**: `4ac1d0` serializes the other world arrays, and no billboard pointer is passed to its archive chain. Native retry initialization calls `4a8780`, which makes all billboards visible again; use `.reset()` at that full reset boundary rather than restoring a checkpoint's billboard visibility.

If a future source record has a link, pass `getLink(index)` returning `{initial:[x,y,z], current:[x,y,z]}` in native coordinates. The source adjusts position by `current - initial`; it does not apply the owner's full rotation or scale. All current records have index -1, so no moving-link callback is necessary for this corpus.

## Reproduction and limits

```sh
re-python tools/native/emulate_authored_billboards.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/authored-billboards.test.js tests/texture-animation.test.js
```

The fixture executes all 328 original record loads and 56 original renderer calls, covering every blend mode, alpha 0/127/255, both passes, both orientations, pitched camera, near crossing, behind-camera rejection, difficulty rejection, linked motion and packed color. Two mixed-product matrix cases verify the PC24 addition order: `494e60` adds X+Y then Z for outputX, but Z+Y then X for outputY/Z; `42e7f0` uses Z+Y then X for all components. Loader output and preprojection geometry match exactly under the measured gameplay FPCW `007f`. File/allocation, final projection, texture binding and draw backends are controlled hooks. GPU rasterization, frustum-edge clipping and texture filtering are not covered by these CPU fixtures. The browser uses its existing projection/aspect adaptation and shared depth buffer; no native application or browser capture was launched for this work.
