# Character shadows

The original `43c040` renders characters in two passes, then `43c400` renders
their shadows after the sea, particle and hero-shadow passes (`448d60`). Pickup
shadows remain in the earlier world pass (`41a680(1)`). The browser character
adapter is `createNativeCharacterShadows` in `src/character-shadow-visuals.js`.

## Gate and clock

During character pass zero, `43c040` multiplies the base alpha byte by the
character distance-fade factor and truncates to a byte. Removed or disabled
characters have no pass. Nonzero alpha causes a floor query at the character
origin with object mask **1** and maximum height **origin Y + 10**. A model
rejected by the original bounds test subsequently has its render pass set to
minus one. `43c400` requires a valid render pass, nonzero shadow alpha and a
successful floor query.

This happens on each rendered frame, including during checkpoint suspension.
There is no random draw, deferred floor retry or separate shadow archive. The
renderer must update after the corresponding character poses and before
`renderNativeScenePasses`.

## Geometry and coordinate boundary

`4175a0` selects the configured `EnemyShadow` type. `ShadowSize` defaults to 24;
type zero draws nothing. Types 1–3 reject planes whose normal Y is less than
float32(0.7).

| Type | Native geometry | Opacity |
| --- | --- | --- |
| 1 | Square at the vertical floor intersection, projected onto the plane with a one-unit normal offset; original `denis8b` alpha image | 255 after the visibility gate |
| 2 | Every posed world vertex projected orthogonally onto the floor plane, one-unit normal offset | trunc(character alpha × 65 / 255) |
| 3 | Posed vertices projected from the light point computed by `417df0`, including its beyond-light fallback | Same as type 2 |
| 4 | `417b50` fixed anvil quad: initial Y −345, X radius 42, Z radius 60, angles 0x1800 plus quarter-turns, then floor projection | Same as type 2 |

`499de0` is a stub returning the direction `[1,1,1]`; type 3 limits its
horizontal magnitude to its height, normalizes it, and places the point light
1024 units from the actor origin. It does not consume the dynamic-light list.
`40e5f0` forces **special type 5 (the anvil)** to shadow type 4. The final boss
has special type 7 and retains its configured type 3.

Model frame bounds are the original ten floats loaded directly by `40fb60`
into the runtime `+0x88` block. Their first six values are already local native
Y-up coordinates; they are not raw model Z-up vertices. The renderer's posed
vertices are local prepared `[rawX, rawZ, -rawY]`, while the corresponding native
posed vertices are `[rawX, rawZ, rawY]`. With `F = diag(1,1,-1,1)`, the native
model-view matrix is therefore `F * preparedModelView * F`. Bounds receive no
additional Y/Z swap. `4a5a20` tests the source frame's bounds, including while
blending to another frame.

The level01 pig fixture executes original `416440` and its pose/matrix callees
for three complete shipped poses (597 world vertices), then original `4175a0`
for both model shadow types (1194 projected vertices). It uses the actual first
pig placement and a sloping source floor plane at owner offset 67094, face 3.
All six original `4a5a20` visible/culled results agree with the adapter. The
existing JS animation/Three matrix path has a maximum world-coordinate
residual of 0.000244140625 units; the projected comparison is bounded to 0.001
units. This is an adapter tolerance, not a claim that the existing interpolated
animation renderer is bit-identical. Floor selection uses the port's existing
source-plane query and is separately identified from native kernel execution.

The boss3 cloud is another character created through `43bac0`, which initializes
shadow type and size to zero. Its creation path in `40e5f0` does not override
them. It therefore needs no shadow registration. The generic renderer
`register(id, {mesh,data,animation}, {type,size,getState})` also permits explicit
character registrations; it does not infer a shadow for extra attachment models.

## Render state

Types 2 and 3 use original model command order, culling and alpha. The model
header DWORD at offset 8 is now retained as `modelFlags`: bit 0 makes both
command batches double-sided; without bit 1 the original loader overrides
command alpha to 255. Source command alpha is multiplied by the shadow alpha
using integer truncation.

The source silhouette path enables depth writes and stencil before drawing,
then disables stencil without restoring depth writes. Later square/anvil
character shadows inherit the enabled writes. Registration order therefore
matches native character order. The initial post-particle shadow state has
depth writes disabled. Source inverse-depth `GREATER` maps to conventional
WebGL `LessDepth`.

The `rdx6f` stencil initialization (`100055b7`–`10005612`) uses reference 1,
comparison mask 1, GREATER, KEEP on stencil/depth failure and REPLACE on pass.
This suppresses repeated silhouette blending over a pixel already marked by
an earlier shadow. The WebGL context must have stencil enabled; the initial
world pass clears it to zero and later passes preserve it. Exact material
properties, ordering and teardown are covered by renderer tests. Rasterized
coverage across D3D and WebGL is not asserted by these tests.

`rdx6f` state 5 mode 2 restores cached fog when selecting ordinary alpha
blending. Character, hero and pickup shadow materials therefore have fog
enabled, while preserving their existing world/post-particle layers. The
broader fog arithmetic and color-space match is a separate investigation.

## Integration and reproduction

```js
scene.characterShadows = await createNativeCharacterShadows(scene, {signal});
// After current character poses, once per actual render:
scene.characterShadows.update();
// During scene disposal:
scene.characterShadows.dispose();
```

The scene must expose `enemyRenderers`, `enemies`, `camera`, `referenceFov` and
`collisionWorld.floorAt`. Floor results must retain the original `plane`.
Only the new geometry and materials are owned by the adapter; textures and
character meshes remain scene-owned. The adapter checks cancellation after
its awaited texture load and tears down partial allocations on registration
failure.

```sh
re-python tools/native/emulate_character_shadows.py '/path/to/original/kao.exe'
re-python tools/native/emulate_character_shadow_pose.py '/path/to/original/kao.exe'
node --test tests/character-shadow.test.js tests/character-shadow-visuals.test.js tests/shadows.test.js
```

`evidence/native/character-shadows-emulated.json` contains 60 complete shadow
geometry executions and 60 render-gate/floor sequences. The separate shipped
pose fixture is `evidence/native/character-shadow-pose-emulated.json`; both
record original input hashes and use the live-confirmed runtime x87 control
word `007f` with the original sine table initialized at higher precision.
