# World camera-normal texture coordinates

Source object flag `0x10` requests camera-normal UV mapping. It is the flag at
native object `+0x34`, not the unrelated runtime collision flag at `+0`.
The renderer calls `00494f00` followed by `004a8a60` in world pass0:
static objects use `004a9820`, moving objects use `004a9390`, pushables use
`004a9a80`, and model proxies use `004aa480`. The call is skipped for an
active expanded explosion. It changes the existing texture coordinates; it
does not select a new reflection texture, create particles, or draw a mirror.

The supplied maps have150 flagged owners:142 static and8 moving, spread across
12 scenes and160 display parts.142 owners/152 parts are initially enabled on
Normal. The eight flagged movers are in level21 and have translation-only
tracks. No supplied proxy or pushable has this flag. The inventory, original
map hashes and source offsets are retained in
`evidence/native/environment-uv-emulated.json`.

| Scene | Flagged owners | Initially visible on Normal |
| --- | ---: | ---: |
| bonus.06 | 1 | 1 |
| boss.04 | 8 | 8 |
| extra | 16 | 8 |
| level.03 | 62 | 62 |
| level.06 | 11 | 11 |
| level.08 | 2 | 2 |
| level.09 | 20 | 20 |
| level.12 | 6 | 6 |
| level.16 | 4 | 4 |
| level.21 | 9 | 9 |
| level.23 | 10 | 10 |
| level.29 | 1 | 1 |

The previous renderer retained file UVs for these owners. The correction uses
the same source textures (principally763,765,813 and845), topology, materials
and owner order. It does not introduce a physically based environment map.

## Original arithmetic and topology

`494f00` transforms the current world vertices to native forward-Z camera
coordinates. Each component adds its X product and Z product, then the Y
product and translation, with gameplay PC24 rounding. `4a8a60` computes a
negative cross product from each original polygon's first three vertices,
normalizes it, and adds that unit normal to each original vertex. A quad
contributes once to all four vertices. It is not split into two normals.
All shared-vertex sums are normalized again; face area does not weight them.
Degenerate faces add zero, and unreferenced/zero-sum vertices retain zero.

The final coordinates are unsigned16-bit truncations of
`(normalX * float32(.48) + 1.5) * 256` and the same expression for normalY.
The output is divided by256 and V-reflected only at the prepared texture
boundary. The original addition order and separate float32 operations matter
around integer UV boundaries. The helper retains both face-square and
vertex-square summation orders observed in the instructions.

The map parser now preserves `meshes[].sourceIndices` for flag0x10 parts.
Each element is the original display vertex's unsigned index, not an index
guessed from coordinates. The already retained collision polygons supply
the original shared topology; reversing their prepared order recovers the
source triangle/quad order. Display duplicates therefore share the correct
normal even across different material blocks.

## Integration and lifetime

`NativeEnvironmentUVs` is owned by `OriginalScene`. Registration groups parts
by original source offset. Its buffers are CPU scratch storage; geometry,
UV attributes, materials and textures remain scene-owned. Scene rendering
updates it after current object transforms and camera state, immediately
before explosion substitution. It writes every part of a participating owner
and leaves unrelated owners unchanged. The current supplied movers use their
existing translated world pose. No main-loop hook, RNG draw or timer is needed.

Hidden owners and active expanded explosions retain their last UVs, matching
the source render gate. Explosion clones copy the current UV stream along
with current colors, so reset/reappearance followed by a second explosion
uses the newly mapped coordinates rather than its first activation's clone.
This also preserves the existing source pose/collision buffers unchanged.

The native world archive (`4abf20` called by `4ac1d0`) does not serialize the
display UV stream. Native checkpoint/full-reset paths retain this derived
cache; the next ordinary render recomputes it. `SceneEvents.capture` includes
the UV attribute arrays only in component replay snapshots, and its replay
restore branch applies them before restoring owner activation. This preserves
snapshots taken while an explosion has frozen the previous mapping. Native
checkpoint and full-reset restoration leave the current stream untouched,
even if an archive also contains a replay UV field. Older replay snapshots
without this field remain accepted. These are not native checkpoint fields.
Disposal drops CPU references and does not dispose any borrowed renderer
resource.

## Evidence and reproduction

```sh
re-python tools/native/emulate_environment_uv.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe'
python3 tools/export_environment_uv.py
node --test tests/environment-uv.test.js tests/object-explosion.test.js tests/scene-reflections.test.js
python3 -m unittest discover -s tests -p test_assets.py
python3 tools/validate_prepared.py
```

The normal `prepare_assets.py` pipeline obtains the same metadata directly
from `read_level`. The incremental exporter only refreshes this new field in
the existing prepared scenes and updates their recorded output hashes; its
report is `evidence/assets-environment-uv.json`. It writes no original inputs.

The fixture executes unmodified original `494f00` and `4a8a60`, including the
original normalization and integer conversion, with FPCW007f.34 cases cover
axes, unequal face areas, nonplanar quads, degenerate/unreferenced vertices,
mixed camera matrices, both display lists, repeated display indices, and26
shipped-object cases spanning all12 scenes. All3,888 transformed coordinate
components and2,592 UV components agree exactly;1,456 original display-vertex
writes are captured. Renderer tests additionally cover all prepared indices,
translated movers, camera changes, hidden/exploded retention, replay restore,
reactivation, and borrowed-resource disposal.

The archival integration test instantiates real `SceneEvents`,
`NativeObjectStates`, and `NativeEnvironmentUVs` with level06's shipped `e6`
geometry and topology. It captures an active explosion, changes the camera
and UV stream, verifies exact replay restoration and continued frozen UVs,
then verifies both native load paths retain the new stream without dirtying
the attribute. The test also covers replay archives predating this field.

The isolated Chromium WebGL fixture also passes for the shipped level06/e6
static owner and level21/emiter_07 mover. It uses original texture763 and
the production UV/material/explosion adapters. At the same camera pose,
refreshing the UVs changes4,174 and10,594 pixels respectively, while a repeated
unchanged render changes none. Hidden retention, visible refresh, authored
translation, explosion retention and reused-clone reactivation all pass.
Disposal returns the renderer to0 geometries/0 textures in both cases, with
zero browser errors. See `evidence/browser/environment-uv-presentation.json`
and the adjacent static/moving PNGs. The combined CMecMehb production batch
also passes startup in all12 affected scenes and inspection of all65 scenes.

These checks establish the arithmetic and adapter boundaries. They do not
claim native rasterization, texture-filter or whole-scene pixel parity. The
adapter receives the current Three camera/world matrices, so preexisting
camera/track reconstruction limits remain separate. Native frustum rejection
and the port's render culling can affect the last retained offscreen UV cache
before an explosion; no new culling approximation is introduced here.

## Isolated presentation check

`node tools/validate_environment_uv_presentation.mjs` prepares two isolated
real-asset WebGL cases: static `level.06/e6` and moving `level.21/emiter_07`,
using their original texture763, topology, diffuse colors, material passes,
production UV adapter, and explosion substitution. At the second camera pose
it compares frozen UVs against newly mapped UVs without moving the camera
between those two draws. This separates actual texture-coordinate changes
from ordinary camera-motion pixel changes. It also checks identical repeated
draws, hidden/revealed cache behavior, the original translation track, active
explosion retention, clone reuse after reactivation, and GPU/CPU disposal.

The script writes `evidence/browser/environment-uv-presentation.json` and one
image per owner kind. Both GPU cases pass with zero errors and zero retained graphics resources,
as detailed above. It does not enter a campaign or establish a
native pixel match. The original arithmetic fixture remains the separate
34-case evidence described above.
