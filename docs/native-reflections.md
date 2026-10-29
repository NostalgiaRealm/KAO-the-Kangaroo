# Reflective floors and owner draws

This records the source audit and isolated reflection implementation. Scene and
main integration is owned separately; these tests do not establish browser
visual parity. The audit uses the shipped executable with SHA256
`cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754` and its
`rdx6f.dll`. No game process, GPU capture, or source input was modified.

## Shipped scope

`tools/native/audit_reflections.py` parses the original map files and executes
the original `444650` query for every pickup in each reflective scene.
`evidence/native/reflection-audit.json` retains original object/face order,
source offsets, polygon planes, material display blocks and individual results.

| Scene | Reflective static owners | Flag `0x2000` polygons | Probe eligible polygons | Pickup probes | Reflection hits |
| --- | ---: | ---: | ---: | ---: | ---: |
| bonus.08 | 4 | 60 | 60 | 60 | 60 |
| level.09 | 3 | 13 | 13 | 80 | 9 |
| level.11 | 4 | 65 | 65 | 114 | 65 |
| level.15 | 37 | 365 | 363 | 11 | 11 |

All 503 reflective polygons belong to static objects. Two level.15 faces fail
the normal-Y threshold. Of the remaining 501, 411 have nonzero X/Z normal
components; the feature cannot be represented by one scene-wide mirror plane.
The material overlay is already authored: texture158 has blend2/alpha180 in
bonus.08 and alpha200 in level.09; texture782 has blend2/alpha180 in level.11;
textures926 and571 have blend1/alpha160 in level.15. These are pass1 display
blocks. Preserve the original geometry, command alpha, blending and ordering.

## Height selection is owner-specific

- **Pickup/reset (`41b220`) and active checkpoint placement (`41b9a0`):**
  `444650` walks static owners and their polygons in original order. It accepts
  only face flag `0x2000`, rejects `0x4000`, and requires `abs(normalY)>1e-5`.
  It returns immediately on the first containing face below the point. It
  ignores ordinary nonreflective occluders and all owner runtime flag bits.
  Triangles accept equality with queryY; quads require strict inequality.
  Height must exceed the initial `-999999` sentinel. Negative normalY reverses
  polygon containment order. The reflection flag/height is cached at reset;
  the ordinary pickup shadow probe does not refresh it each frame. The entry
  thunk `4014c4` is this pickup reset, not a general proxy initializer.
- **Characters (`43c040`):** the pass0 traversal calls the ordinary `444d60`
  floor query at actor XYZ, with object mask1 and above10. Reflection requires
  a successful ordinary hit whose polygon has `0x2000`. Its returned Y is the
  mirror height. Nonreflective floors can therefore prevent character
  reflections while a pickup at the same location still reflects.
- **Player (`45f4b0` floor update and `4695f0` render snapshot):** requires the
  loaded map's any-reflective-face flag, the latest ordinary floor's `0x2000`
  flag and plane normalY greater than0.1. The original computes
  `-((playerX*normalX + playerZ*normalZ + planeD)*normalY)`; this is explicitly
  a multiplication by normalY, not plane division. Retain its float32
  arithmetic even on sloped faces. This snapshot is only refreshed inside
  the visible player-body branch.
- **Proxy:** there is no source evidence for probing every proxy. The proven
  caller is the attached player vehicle: `4695f0` invokes `42ca60` or `42caa0`
  on its object wrapper. `42ca60` enables the flag and truncates the float
  height to a signed integer. `4aa480` uses that integer converted to float.
  Preserve this lifecycle instead of inferring reflection from proximity.

Ten additional original-execution boundary cases in the audit cover first-hit
ordering, ignored occluders/owner flags, triangle/quad equality, negative
normals, excluded faces and the lower sentinel. Original broadphase cell tests
are bypassed using the source no-grid flag because the reconstructed face
arrays already contain loaded geometry; the actual polygon test and height
math execute unchanged.

## Draw geometry, state and order

`42db20` builds a horizontal world-space matrix with Y scale−1 and translation
`2*height`. A sloped source polygon still selects a **horizontal** mirror at
the sampled height. This does not reflect about its full plane equation.

No inspected reflection path allocates a render texture, clips to a mirror
aperture, or installs reflection stencil state. `rdx6f` state selector17, which
surrounds the character/pickup/player calls, only stores its cache value and
increments a change counter; it is outside the backend's0..16 dispatch table
(`evidence/native/reflection-state17.txt`). It must not be interpreted as
stencil. Reflections share the world depth buffer and original owner pass.
The translucent/additive authored floor overlays them in normal world order.

- Pickup model and sprite: main draw, then reflected draw, within that pickup
  index in pass0. Models use command mask3 and alpha255; the reflected sprite
  mirrors the world Y of each upright corner before view transformation. Its
  camera-horizontal offset and UV are unchanged. Reflecting a fully camera-
  facing quad after view orientation would produce a different result.
- Character: main draw, then reflection within each participating pass.
  Opaque actors use mask1/pass0, then mask2/pass1 if the model has partial-alpha
  commands. A faded actor uses mask3/pass1 for both copies. Its reflection
  retains the actor's already resolved fade alpha.
- Player: reflection **before** body in pass0, command mask3, same body alpha.
  Accessories and idle props each have their own original main/reflected
  pairing. The thrown glove and death angel have no corresponding reflection
  call in this path. Existing `NATIVE_HERO_SUBDRAWS` reserves the body reflection
  order; accessory and idle subdraws need a stable nested main/mirror order.
- Cached proxy: ordinary draw then reflection. Use the existing explicit
  `nativeWorldModelPasses('proxy',...,{reflected:true})` descriptor. The
  reflected copy uses ownerAlpha while the ordinary cached copy hardcodes255.
  Activated/deformed proxy branches instead repeat their **normal** geometry;
  they do not submit the computed mirror buffer. Do not generalize character
  fade policy or ordinary proxy mirror geometry to them.

Model command `reflected=1` reverses original single-sided culling. The existing
model draw adapter additionally compensates Three's automatic winding change
for a negative-determinant world matrix. Set both the reflected command flag
and actual mirror matrix; do not apply a second geometry reversal.

### Activated/deformed proxy defect, confirmed by execution

`tools/native/emulate_proxy_reflection_buffers.py` executes64 original4aa480
cases through the actual46d8f0 implementation. The mirror matrix and494f00
projection execute unchanged; controlled deformation leaves supply vertices,
and the final470a50/46e120/413f60 submission boundaries record buffer identity
and contents. Pass1 runs after pass0, so its cached projection is initialized.
The cases span ordinary, deformed, activated indexed and activated expanded
geometry, both passes, alpha128/255, alpha-command presence and reflection flag.

All three special variants compute the reflected buffer+0x40 but submit the
normal+0x3c buffer a second time. Deformed4aa480 even passes a sixth argument1;
46d8f0 only consumes five arguments and unconditionally selects+0x3c. Activated
calls pass0 as that unused sixth argument. The expanded46e120 triangle branch
also reads+0x3c. Both special calls preserve ordinary culling. Alpha below255
rejects their inner pass0 entirely, including the second call.

The original behavior is a duplicate normal draw when that proxy's retained
reflection flag is enabled. The port deliberately corrects this under prompt
Section8: it submits the already computed mirror transform instead, preserving
the source owner pass, opacity and subdraw order. This fixes the ignored mirror
selector without inventing reflections for other objects or adding an aperture,
stencil or render texture. `src/reflection-visuals.js` retains this corrected
behavior; its regression distinguishes original main/main from corrected
main/mirror and verifies faded special proxies remain absent. The source
fixture is `evidence/native/proxy-reflection-buffers-emulated.json`.

Expanded triangles call46dda0 with its third argument1, which forces cull1
(DoubleSide), independently of the authored single-sided header. The mirror
adapter now honors `pass.expanded` for that state. Original4aa480 distinguishes
activated indexed geometry (owner+0x19c nonzero) from expanded geometry (zero);
the current renderer's exploded clone is always nonindexed and uses the
expanded descriptor. The focused fixture retains both original branches.
These tests do not claim deformation or GPU pixel parity. The coordinator now
registers the current exploded clone through `registerExplodedProxy(source,clone)`
when the explosion renderer first creates it. Only previously registered vehicle
proxy owners qualify. The clone borrows its current expanded positions/colors,
retains the same owner index/cache and uses activated command policy. Hiding
the ordinary source suppresses its ordinary mirror; resetting activation hides
the clone mirror and restores the cached ordinary one. Repeated activation reuses
the one registration. Reflection disposal precedes borrowed clone disposal.
The shipped-glider coordinator regression checks these transitions, fading,
resource ownership and the absence of duplicate mirrors during substitution.

## Lighting and a native uninitialized buffer

Player and animated pickup reflection calls run `415580` again using reflected
view-space geometry. They need an independent color attribute calculated from
that mirror transform. Sharing current positions/UV is safe, but reusing the
main draw's diffuse colors is not generally equivalent. Static pickup draw
`415d70` uses its explicit constant color. Proxy `4aa480` copies its baked color
bytes into both projected buffers.

Ordinary character reflections have an original defect. `43bac0` allocates
separate main and reflected projected buffers using `49a380`→malloc. Normal
`413a60` updates the main buffer's diffuse bytes. `43c040` runs `494f00` into the
reflected buffer, which writes projection/clip fields but leaves the diffuse
DWORD at+0x1c untouched; it then calls `413f60`, whose `4142f0` reads those
bytes. No initialization/copy was found in this lifetime. The original
execution fixture in `evidence/native/reflection-render-emulated.json` seeds
three distinct RGB sentinels and confirms they survive into both opaque and
faded reflection submissions. It also checks six original mirror matrices.
The fixture does not predict allocator contents in a live game.

A browser implementation should use a deterministic documented correction,
preferably copying the normal character's current lit RGB into the mirror
view. This preserves the source transform/pass/alpha while avoiding arbitrary
heap data. Such a correction must not be described as exact native RGB parity.

## Implemented adapter and integration contract

1. Add a pure `nativeReflectionProbe(staticParts, position)` using original
   polygon order, cached source planes, float32 arithmetic and the special
   predicate above. Test against all265 shipped pickup queries plus ten
   boundary cases. Keep this separate from `TriangleWorld.floorAt`.
2. Add pure `nativeHeroReflection(snapshot)` and horizontal matrix helpers.
   Capture the floor plane/flag at the existing native player snapshot point;
   do not replace it with a render-time floor query. Expose the integer vehicle
   height separately.
3. Add an isolated mirrored draw-view owner that shares current position/UV/
   index attributes with the animated source, tracks replacement attributes,
   and uses the existing model command adapter with `reflected:true` plus
   explicit world owner passes. Its color attribute is independent when the
   source recomputes lighting. It borrows textures and disposes only its own
   geometry shells/materials/lighting buffers. Sprite pickups need a separate
   upright-corner path using their existing frame binding.
4. Cache pickup reflection metadata on initial/full reset and checkpoint
   placement. Characters use their ordinary floor probe each render pass0;
   proxies subscribe only to the verified attached-vehicle control. Preserve
   replay/native-world reset semantics rather than probing all owners.
5. Register all reflected subdraws in the existing world ordering. No new
   Three pass, camera, stencil state, invented reflection fade or mirror-plane
   clipping is warranted by the inspected source.

The isolated implementation is `src/game/reflections.js` and
`src/reflection-visuals.js`. Scene/main/world rendering are deliberately not
edited here. `tests/reflections.test.js` verifies275 exact probe results,
20 original player snapshots and integer vehicle conversions,18 original
reflected pickup quads,6 matrices, cache lifetime, mirrored lighting, source
attribute replacement, owner passes, visibility restoration and disposal.
The33 focused reflection/model/billboard/world-order/lighting tests pass.

```js
const probe = new NativeReflectionProbe(scene.data.collisions);
const pickupCache = new NativePickupReflectionCache(probe, scene.data.bonuses);
const heroReflection = new NativeHeroReflectionState();
const reflections = createNativeReflectionVisuals(scene);

// Keep the original item's world center even if its main sprite is represented
// by view-space geometry with mesh.matrix=camera.matrixWorld.
reflections.registerSprite(pickupMesh, {
  width: descriptor.width, height: descriptor.height, index,
  getPosition: () => items[index].position,
  getVisible: () => items[index].active && !items[index].hidden,
  getState: () => pickupCache.get(index),
});
reflections.registerModel(characterMesh, characterData, {
  kind: 'character', index: characterIndex,
  getState: () => nativeCharacterReflection(
    (position, options) => world.floorAt(position, options), actor.position),
});
reflections.registerModel(heroMesh, heroData, {
  kind: 'hero', index: heroSourceIndex, subdraw: 0,
  getPositions: () => heroAnimation.vertices,
  baseColor: heroLighting.baseColor,
  getState: () => heroReflection,
});
// Give the corresponding normal hero owner subdraw1: reflection precedes body.
// Normal character/pickup/idle subdraw0 -> default reflection subdraw1.
```

Call `heroReflection.update({position, floorPlane, surfaceFlags,
mapReflective:probe.hasReflectiveFaces, bodyVisible})` at the player render
snapshot using the current native floor result. Forward the original plane
through the collision move result rather than deriving it from rounded Y.
The class retains its cached state when the body is hidden. `heroReflection.vehicle`
provides the separately truncated integer height for a verified attached-vehicle
proxy registration. Do not apply it to all proxies.

`registerModel(sourceMesh,data,{kind,index,subdraw,getState,lighting,
getPositions,baseColor})` returns the registered entry. `getState` returns null
or `{enabled,height,alpha?,deformed?,activated?}`. Normal model source visibility also
gates its mirror. Sprite registration optionally accepts `getVisible`; supply
the owner active/hidden/difficulty predicate so rejection of the ordinary quad
at the near plane does not suppress an independently visible mirror. Supported kinds are hero, character, pickup, proxy, accessory
and idle-prop; glove/angel registration is rejected. Lighting defaults are
character=`copy` (documented correction), proxy=`baked`, static pickup=`constant`,
and other models=`recompute`. `copy` owns its RGB buffer and follows replacement
source color attributes. `baked` borrows the current source color attribute.
Callers may explicitly select one of these four policies when their exact
native model entry differs. Position, UV and index attributes always follow
the current source geometry without taking ownership.

`reflections.update(camera)` must run **after** current poses, normal instance
lighting, global model-view synchronization and `prepareNativeWorldRendering`,
and **before** fog/additive shader preparation and render-list construction.
It applies its own reflected owner passes and command masks. Do not register
these mirrored masters in `scene.modelDraws` or `nativeWorldOwner`: ordinary
world preparation would overwrite the reflected descriptor. Mirrored command
views already have `nativeWorldOrder` metadata and join the existing world
list. No additional render pass is created.

`reflections.remove(entry)` releases a single mirrored view;
`reflections.dispose()` releases all owned shells/materials and detaches the
group. Textures, source geometry/materials and live animation buffers remain
borrowed. The helper has no asynchronous asset loading.

Native lifetime details are also checked by original execution:

- Ordinary pickup reflection+0x28/height+0x24 are not in41b0f0's archive. Their
  cached values survive quickload and are recomputed by41b220 on full reset.
- The active checkpoint graphic is separate from its respawn archive.41b9a0
  archives the previous graphic first, then places the new one atplayerY+120,
  enables it, sets type11 and probes reflection using that raised graphic Y.
  41b0f0 archives its position, visible byte523641, reflection byte523640,
  planeY52363c and type523628. Native load therefore restores the previous
  graphic and its reflection. The shadow refresh on load does not re-probe
  reflection. Fullreset41be00 disables the graphic but leaves dormant mirror
  flag/height; the next placement overwrites them.
- Vehicle detach (safe or fatal), damage detach and60600 attachment reset do
  not clear proxy+0x90/+0x94. Fullobjectreset4a8310 and vehicle42bc90 also retain
  them, as the original execution fixture verifies.4abf20/42c4a0 archive omits
  them. Retain per-object mirror state across these operations until attached
  player4695f0 explicitly enables/disables it; fresh map allocation begins a
  new object lifetime. Do not clear it simply because a vehicle detached.
- Player60600 does not clear566059/56605c. Keep the dormant hero snapshot until
  the next visible-body4695f0 update; source visibility still gates its draw.

A pickup full reset calls `pickupCache.reset(items)`; checkpoint placement
calls `pickupCache.place(checkpointIndex,position)` and uses the resulting
cached state. `capture/restore` exists for deterministic replay; actual native
archive integration must follow the enclosing pickup archive's reset order.
Ordinary pickup shadow updates do not modify this reflection cache.

Reproduction:

```sh
re-python tools/native/audit_reflections.py '/path/to/original/kao.exe'
re-python tools/native/emulate_reflection_render.py '/path/to/original/kao.exe'
```

## Coordinator integration review

`src/scene-reflections.js` now connects the isolated helpers to the original
pickup/model instances, character floor queries, player props, attached
vehicles and active checkpoint. `tests/scene-reflections.test.js` adds six
integration checks using the real coordinator, world ordering, SceneEvents
archive, NativePlayer and NativeVehicles adapters. They establish:

- Native-world restore rewinds checkpoint mirror metadata while retaining
  ordinary pickup, hero and proxy caches. Full retry re-probes ordinary items;
  deterministic replay restores every captured cache.
- SceneEvents restores the previous checkpoint graphic and its reflection
  together after a later checkpoint was placed outside reflective geometry.
- Vehicle mirror state keeps the most recent logical snapshot when attachment
  and detachment occur between browser renders, and survives native reset/load.
- Camera-look hiding gates the draw but does not stop the logical snapshot.
  Zero native hero alpha retains the prior snapshot as4695f0 does.
- Actual world tuples put hero reflection before body and the ordinary
  pickup/character/idle draw before its mirror. Ordinary sprite near rejection
  does not suppress an independently visible reflected quad.
- TriangleWorld forwards the original source plane to afterFloor and the move
  result. Both ordinary and dead-player movement store it. NativeVehicles
  retains the unoffset source plane even when the ride adds a height offset.
  NativePlayer.reset clears the floor plane/flags, matching60600's seven-DWORD
  clear at566088 and explicit56622c reset.

The review corrected the initial coordinator's render-driven hero snapshot:
`4695f0` runs once at the tail of each46a7b0 logical update, after final position
corrections and before the quarter counter increments. Main now calls
`scene.reflections.snapshotPlayer()` after player movement/attachment; it uses
native hero alpha, independent of camera-look visibility. Scene rendering calls
only `reflections.update()` after ordinary world/popups and before fog/additive
preparation. This avoids retaining a different detached-vehicle height at
different browser frame rates. These CPU integration tests do not constitute
a GPU or live-native reflection visual comparison.

## Updated WebGL and32-bit native observations

`tools/validate_reflection_presentation.mjs` now passes nine isolated GPU cases:
eight full/faded ordinary mirrors plus a real shipped glider expanded into
exploded triangles. The corrected activated mirror draws visible pixels below
its plane, uses DoubleSide views and releases all owned GPU resources
(9 geometries/4 textures before disposal,0/0 afterward). This validates the
intentional correction, not the original defective duplicate-main draw.

`evidence/reference/level15-reflection32-active.json/.png` records an alive
original jet-ski rider at tick7549 in640×480×32. Map, floor and hero reflection
flags are all1; hero mirror height is1287.9320068359375. The image visibly shows
the inverted rider and craft. It is a controlled clone-save/reference capture,
not earned browser progress or an exact presented-frame pixel comparison.
The original process was stopped for observation, and its last displayed frame
can precede the sampled logical state by one30fps interval.
