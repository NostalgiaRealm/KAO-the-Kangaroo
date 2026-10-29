# Native model display commands

`src/model-draw.js` is an isolated draw adapter. It does not change the prepared model files or the scene's owner ordering. Source evidence is the supplied `kao.exe`, SHA-256 `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754`, functions `0040fb60`, `004142f0`, `00414840`, and `00414bd0`. The inventory and executable fixture can be regenerated:

```sh
python3 tools/audit_model_draw.py
re-python tools/native/emulate_model_draw.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
node --test tests/model-draw.test.js tests/native-fog.test.js tests/model-lighting.test.js
```

The executable fixture captures 120 original `414840` calls with controlled already-projected vertices: header flags 0–3, reflection 0/1, actor alpha 0/1/127/254/255, and command masks 1/2/3. Original renderer state and fan/strip submissions establish command alpha truncation and list selection. It does not execute the graphics driver, clipping, or owner traversal.

## Corpus and loader rules

All 303 prepared models have verified display-command triangle ranges. Header flags occur as 0 (77 models), 2 (224), and 3 (2). 259 models contain single-sided commands; 73 mix single- and double-sided commands. The only header-bit-0 models, forcing both lists double-sided, are `charact/orzel/output.bin` and `charact/orzel-m/output.bin`.

The loader keeps authored command alpha only when header bit 1 is set and at least one original face has a nonzero low alpha byte. Otherwise it overwrites command alpha with 255. Seven models retain other values:

| Model | Effective command alpha |
| --- | --- |
| `charact/boss4/output.bin` | 255, 76 |
| `charact/chmurka/output.bin` | 165 |
| `charact/pchla.4x/output.bin` | 255, 127 |
| `charact/denis.win/clock/output.bin` | 255, 0 |
| `charact/denis.win/cosmos/output.bin` | 255, 178 |
| `objects/lotnia/output.bin` | 255, 127 |
| `bonus/7-avail/output.bin` | 178 |

These values do not by themselves imply alpha blending. The owner sets blend/depth state. In particular, alpha-zero clock commands are submitted and can draw opaque RGB under source blend mode 0. No adapter discards them solely because their diffuse alpha is zero.

`4142f0` computes `trunc(commandAlpha * actorAlpha / 255)` for actor alpha below 255, then uses mask bit 1 for result 255 and bit 2 for every other result. `414840` uses native cull state 2 for the normal single-sided list, 3 for its reflection, and 1 for the double-sided list. The adapter accounts for Three's automatic winding flip when the object world transform has a negative determinant; native reflection is itself paired with a reflected matrix. Driver rasterization is not covered by the CPU fixture.

The optional `forceDoubleSided` draw policy represents the runtime override from `415c80`, independently of authored command sidedness. Class13 portal descriptors set mask4; `497730` passes that bit to `415c80`, and `415d70` then disables hardware culling and the software winding rejection in `4142f0`. Portal draw views now retain this override instead of reverting to their single-sided file commands. Its default is false, and `forceSinglePass` stays true so a transparent two-sided view is submitted only once. See `evidence/native/portal-ring-material-audit-20261026.json` and the focused check record `evidence/browser/portal-ring-two-sided-fix-20261026.json`; this source correction is separate from native/browser screenshot parity.

The only default model textures with alpha pixels are the explicitly keyed butterfly textures. `nativeTextureMode === 1` is the verified keyed predicate, obtained from the original character `AlphaTexture` configuration and loader mode. Model textures without that mode must have `alphaTest: 0`: the previous blanket cutoff also discarded ordinary actor fading below one half. PD009 now replaces the former 0.5 cutoff for explicitly marked keyed textures with the original inverse-mask test, including the uploaded diffuse alpha and additive upload rule. Keyed blend2 uses a separately registered correction for the original disappearing-fade defect. See `native-keyed-owner-review.md` for the selected 32-bit reference state, precise policy, focused GPU checks and their limits. Nonkey model materials remain outside this correction.

## Integration contract

```js
const draws = createNativeModelDrawViews(mesh, data, {
  policy: 'owner',       // preserve caller blend/depth
  passMask: 3,
  reflected: false,
  // actorAlpha: 255,   // optional source override; default mesh.material.opacity
}).attach();

// After all poses, lighting, alpha, material changes and explosions:
syncNativeModelDrawViews(scene);
// Then apply native per-owner/per-command ordering and fog/additive hooks.

// After cloning a mesh, or constructing an exploding non-indexed mesh:
cloneNativeModelDrawViews(originalMesh, newMesh);

// Before disposing the scene's normal resources:
disposeNativeModelDrawViews(scene);
```

The master keeps its original full geometry and one control material, so animation, original vertex lighting, bounding boxes, and collision buffers keep their current interfaces. Attaching suppresses its draw range; child meshes own materials and draw ranges while sharing the latest attributes and index. Synchronization follows replacement color attributes, positions, geometry, material properties, opacity, layers and render order. The native color hook is explicitly reinstalled on view material clones; the scene's regular fog and additive preparation must include the views.

`cloneNativeModelDrawViews()` removes cloned view children without disposing their shared resources, then makes fresh view resources. It also restores the logical full range copied from a suppressed master into non-indexed explosion geometry. Shared source geometries have suppression reference counts: detaching one clone cannot accidentally restore the other's master draw. Disposal releases only the adapter's view geometries and materials. The normal owner remains responsible for its master geometry/material.

Each view exposes `userData.nativeModelCommand` with range, source alpha and sidedness. `nativeParticleOrder` follows the master every synchronization. `nativeWorldOrder` is inherited only if the view has no explicit value; a world-order helper may assign per-command metadata afterwards. Because synchronization also inherits `renderOrder`, per-command order assignments must follow it. The suppressed master submits zero indices and should be omitted from nonempty geometry counts. Three may still include that zero-index call in renderer.info.render.calls; the portal GPU check records actual indexed counts to distinguish it from a second ring pass.

`policy: 'split'` represents ordinary character command classification: opaque commands have depth writes and no blending, partial-alpha commands use normal blending without depth writes. This is not a generic proxy policy. Native cached proxy drawing can hard-code actor alpha 255 and select only the authored alpha subset when the owner fades. The adapter exposes `actorAlpha` and `passMask` overrides for those exact owner descriptors. Hero body, idle props, death angel, pickups, and particle models retain their caller blend/depth rules with `policy: 'owner'`.

Global owner pass traversal, reflected copies, secondary-texture interpolation, and the alternate deformed/activated model draw paths are separate integration responsibilities. Command alpha is not permission to move every model into a transparent pass. The source hero and idle props submit mask 3 in world pass 0, and the angel inherits pass-0 depth writes.
