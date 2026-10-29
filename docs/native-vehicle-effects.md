# Vehicle emitter selection and source poses

`42a950/42b970` load particle class, animation membership, four parameters,
color and relative bounds from each vehicle's `control.def`. The shipped
selectors are hovercraft `slizgacz` →33, motorboat `skuter` →34, both snowboards
`decha`/`decha_ex` →35, crocodile `aligator` →36 and glider `lotnia` →48.

`42a550`, called through `42c9f0` in the animated-object pass, visits at most
eight model emitter faces. It uses the **source** motion and integer source
frame, including during an animation transition. The source model loader
partitions flag2 faces to the end by swapping; `nativeEmitterFaces` preserves
that order. Five models have one emitter; the hovercraft has two. The prepared
models already retain all required faces, vertex groups and animation keys.

The enable predicate is the current animation membership flag, object
`activatedTick < 0`, and object visibility. Disabled emitters immediately
remove their pooled group. Enabled emitters create a group once and subsequently
update its descriptor. Each descriptor uses the triangle centroid, normalized
`cross(c-a,b-a)`, configured relative bounds and authored parameters. The
unused descriptor flags/padding are zeroed by the port; the native routine
does not initialize that stack padding explicitly.

`src/game/vehicle-emitter-vertices.js` implements original `416440`: the exact
integer expanded key, `410590` quaternion, `4980a0` matrix without normalization,
vertex-group selection and reversal, `42dc50` type6 object transform, and the
fixed source Y/Z exchange. Native matrix and vertex arithmetic order is
preserved at live PC24 precision. The native sine table is generated at PC53,
matching the measured original table. No renderer SLERP or enemy180-degree
rotation enters this path.

Integration:

```js
nativeVehicleEmitterVertices(record, index, sourceMotion, sourceFrame, {
  coordinateZ: -1,
  motion: vehicles.active === record ? vehicles.motion : undefined,
});
```

The result is three **native XYZ arrays**. `coordinateZ` converts only the
input record position. Active motion supplies native `roll,yaw,pitch`, mapped
to type6 raw angles in that order; inactive records use retained authored
`rotationRaw` and `scale`. `NativeVehicleEffectEmitters` takes this sampler and
`spawn(record)`, `update(handle,record,classId)`,
`remove(handle,classId,immediate)` callbacks. Invoke it on the same unsuspended
physics-tick animated-object pass, after inactive vehicle animation advancement
(which itself occurs every fourth tick), and before player movement/active
vehicle animation advancement. `4485b0` first runs particle simulation, then
`4aac30 →42c9f0 →42a550`, and only afterward player `46a7b0`. It does
not independently bypass the outer object-pass suspension gate. Native
vehicle archives do not contain these live group handles; `resetHandles()`
clears them after a native archive reset.

# Class48 glider sound group

`48fba0` allocates capacity1 but its initializer `48fa50` is a bare return:
there are zero visible particles. `NativeGliderParticles` therefore needs no
renderer. It starts the shared `engine/lotnia` loop if absent. Its ordinary
four-tick update `48fa70` runs shared ground/yaw bookkeeping `474910`, positions
the sound at playerY+100 with near/far1024, and sets volume to
`(clamp(speed/8,0,1)+1)/2` and pitch to `clamp(speed/8,0,1)/2+1`, preserving
native float operation order. It consumes no RNG. The native destructor does
not stop this shared loop because class48 leaves group+9c at−1; other vehicle
classes set it to−2. Scene audio teardown remains a separate owner operation.

The manager exposes the standard pool methods, `beginTick`, `stepGroup`,
`spawnEmitter`, `updateEmitter`, `remove`, `capture` and `restore`. Supply
player/active-vehicle getters, ordinary floor query, the shared horizontal
per-tick speed getter, and optional common vehicle audio/ground state. Its
fallback speed calculation is the native horizontal distance from the previous
physics-tick position. Floor queries use native player/vehicleY+16, mask1,
above0; returned surface flag1 controls water bookkeeping.

# Verification scope

`tools/native/emulate_vehicle_effects.py` executes original selector arithmetic
with supplied pose vertices and original class48 constructor, update, ground
helper and destructor with controlled floor/allocation/audio interfaces.
Five selector cases cover0/1/2/8/10 faces, source frame selection, the eight-face
cap and all enable/visibility/activation transitions. Three glider cases cover
speed clamping, attached and unattached floors, missing floors and existing
shared audio. `vehicle-effects-comparison.json` records zero differences.

`tools/native/emulate_vehicle_emitters.py` separately executes original416440
and every pose/matrix callee without hooks. All441 triangles (3,969 coordinates)
match exactly: first/middle/final frames of every motion of all six shipped
vehicle models, every emitter and three type6 rotation/scale placements.
`tests/vehicle-effects.test.js` covers both fixture sets and snapshot retention.

All six shipped selectors now have component implementations. These bounded
component fixtures do not establish a native vehicle-course or full campaign
comparison. Integration and route-level validation are separate evidence.

# Shared state and water vehicles34/36

Use one `createVehicleParticleState()` object for player ice42, glider48 and
all vehicle particle managers. The source uses common loop IDs004dc850/54,
speed/previous position005ab284/0057fdf4, ground/yaw/cooldowns005ab298–2c8,
pan005ab288, airborne motor pitch boost005aaf8c, snowboard history and water
wake history. `beginTick(tick)` deduplicates the common speed sample across
managers; each original474910 invocation still advances ground state in pool
order. `resetVehicleParticleStateForLevel` stops both shared loops and clears
the air pitch boost, matching475b10/475bd0. It preserves the other native
history and ground globals. A quick checkpoint load must omit this reset.

`NativeVehicleWaterParticles` handles34/36 with the same state/getter/floor/
sound options as48, plus shared RNG and optional GPU vendor/device. Both are
fast groups. Their emitters supply the position used for an82-vertex,
40-segment wake; the floor/air/water decision follows the player or attached
vehicle. The persistent42-point shared history is shifted in original order.
`487d20` expands that history around the current emitter, applies yaw and
width, collapses crossed strips, fades alpha at both ends, and advances byte
texture coordinates. The legacy ATI collapse case is retained.

Motorboat34 consumes one RNG value per update to modulate engine intensity.
Its preloaded sample is `engine/engine`, with near/far65535. Crocodile36 uses
`engine/crock`, near/far1024, without RNG. Both update shared pan and select
original splash, landing and ground-scrape sounds. The scrape completion
counter is represented by the sound backend's active voice state; tests can
inject `isSoundActive`. Both destructors stop both shared loops.

`createVehicleWaterParticleVisuals` uses original `particle/wasser.tga`,
source alpha blending (SRCALPHA/INVSRCALPHA), disabled depth writes, native
byte/256 UVs and native-Z reflection. Each group's `particles[0]` contains
`vertices`, `rgba`, `triangles`, `drawn`; its renderer also honors cached
`renderVisible`.

Fifteen independent original487d20 fixtures match all1,230 vertices, alpha
values and UV triangles exactly. Six full34/36 sequences cover438 snapshots,
35,424 wake vertices, ground/air/water transitions, both turn directions,
shared second-loop updates, legacy ATI behavior, RNG and destructor sound
calls. Every compared field is exact (`vehicle-water-comparison.json`). The
audio interface is controlled; the fixture leaves the scrape completion
counter zero, representing immediate completion, and does not measure real
audio-device completion timing. Constructor mesh bytes not initialized by the
original hidden-mesh initializer are deliberately excluded from comparison.

# Attached snowboard35

`NativeVehicleSnowboardParticles` uses the same options and shared state as42.
`48a850` allocates17 particles (7 on the four retained legacy ATI devices),
starts the two shared `engine/snowbord`/`engine/snowb1` loops, resets the shared
52-row history to the emitter origin, and plays the landing sound. The first
particle is a ribbon; later particles are source `489800` spray. The normal
from the authored emitter controls the spray direction. `48a170` is a fast
update, samples the attached vehicle floor and switches between snow marks
and brown spray according to polygon flag1. It uses source `489c40` ribbon
width1.2 rather than42's0.8, preserving all original history queries and UVs.

`createSnowboardParticleVisuals(scene,{classId:35})` renders original
`snowbord.tga` spray and luminance-alpha `snowmark.bmp` ribbon with source
alpha blending. `updateEmitter` accepts the native position/normal descriptor.
Three100-update original-code sequences compare303 snapshots,3,224 particle
records and30,600 ribbon vertices exactly, including RNG, audio, floor queries,
legacy capacity and water/air transitions (`vehicle-snowboard-comparison.json`).
The original hidden constructor mesh initializes only part of its buffer;
uninitialized vertices are excluded until the first actual geometry update.

There is a narrow native defect after detach: `469380` immediately clears the
attached pointer, but particle simulation precedes the next selector removal.
During that interval `48a170` reads uninitialized stack `local_3c/RenderMarks`.
The port skips that invalid update deterministically, records a bounded
diagnostic, and clears its live pending marker when the selector removes the
group. This is an intentional correction, not claimed native parity.

# Hovercraft33

`NativeVehicleHovercraftParticles` uses the same shared state/getters/audio
interface and RNG. Original `487870/486c60` create a `showd.bmp` billboard and
two crossed five-segment strips using `particle/cross/slizg.bmp`. Both use additive
ONE/ONE blending, no depth writes and original byte/256 UVs. The dedicated
`createVehicleHovercraftParticleVisuals` handles both particles. `487490` is
a fast update, consumes one RNG value for engine intensity and two more in
`486f50` for exhaust alpha/length. Geometry follows the native emitter normal;
zero and vertical normals retain their original degenerate geometry. It does
not create a42 child or invoke the shared ground helper.

The shared voices are `engine/silnik` (initial near/far128) and
`engine/otwsilnk` (14024), subsequently positioned at the player with1024
distances. Source sine modulation governs the first275 updates, while the
second voice's pan decreases. At update276 its shared handle is relinquished
without a stop call; this original behavior is retained. The destructor stops
only shared handles still present. Full-level reset remains the owner of
voice cleanup. Four290-update original sequences compare1,164 snapshots and
27,936 mesh vertices exactly, covering the warmup boundary, all sprite fields,
UVs, alpha, random state and sound calls (`vehicle-hovercraft-comparison.json`).

All original-code fixtures explicitly use measured runtime x87 PC24/007f.
Pose and rotation fixtures use the measured startup-PC53 sine table. External
allocation, renderer and sound interfaces are controlled; this does not claim
a hardware audio mix or a complete native vehicle course has been compared.
