# Particle bounds, view tests and cached visibility

`src/particle-visibility.js` implements the original renderer-group predicate and constructor bounds separately from simulation scheduling. The native renderer pool at `005b4bd8` has1024 records of80 bytes. Each record stores minimum XYZ at+0x30, maximum XYZ at+0x3c, cached visibility at+0x48 and a free flag at+0x4c. The512 gameplay groups hold the renderer handle at+0x68.

`004969b0` zeroes a reused renderer record and initializes cached visibility to1. `00496c30` stores the componentwise minimum/maximum of its two input points. `00496e50` visits every allocated renderer record, recomputes the cache through `004a5be0`, then draws only visible groups. Zero particle/line/mesh counts do not bypass the visibility update. Free renderer records retain their old cache until allocation resets them.

The ordinary four-tick simulation traversal `00477610` accepts `always`, prior cached visibility, or the dying flag at+0xdc. The render-phase traversal `00477270` accepts `always` or prior cached visibility, without the dying exception. The other three simulation ticks use `00478f30`, which ignores visibility and phase for fast groups. These gates are implemented separately in `NativeParticleScheduler` and covered by its original-code fixtures.

## Exact predicate and coordinates

`004a5be0` transforms all eight AABB corners into native camera space. It rejects a box when no corner has Z strictly greater than16, or none has Z strictly less than the configured far distance. For each of four side planes, it rejects when every corner's plane value is strictly positive. Equality on a side plane remains visible. There is no particle-count, sphere-distance, or facing filter in this predicate.

`nativeParticleViewMatrix(position, angles, coordinateZ)` follows `00429330`: translation by negative camera position, then the original Y, X and Z rotations. The angle lookup discards the low three bits. The table uses the measured startup precision; matrix and point arithmetic use the measured gameplay PC24 rounding. `coordinateZ=-1` accepts the port's prepared camera coordinates and converts them back to native coordinates. Particle records and the returned group bounds already use native coordinates and must not be reflected again.

`nativeParticlePlanes(fovUnits)` follows `00472040`. Zero uses the original special planes derived from300/240 and300/300 ratios. Other values use the sine/cosine table at `fovUnits >> 4`. These are native planes; they do not adapt to a browser viewport's aspect ratio. The caller supplies the actual source projection angle and far clip. The default source far distance is32767.

## Bounds

The following bounds are constructor values, not a fit around visible particles. Their arithmetic and component ordering are verified against original instructions, including reversed endpoint inputs.

| Classes | Native bounds |
|---|---|
|1 snow|Authored min/max, with component sorting|
|3 smoke|Authored min−[128,32,128], max+[128,64,128]|
|5 bubbles|Authored box when param2 is zero; otherwise±65553|
|9 waterfall mist|Authored minY−64, maxY+256; unchanged X/Z|
|11|Authored minXZ−64, maxXZ+64; unchanged Y|
|13 teleport|Authored min point±128|
|14 quake|Authored min point±128 in X/Z, Y to Y+256|
|17 moving trail|Initial position±256 in X/Z, Y to Y+256; each update (480d30) rebuilds it at the current position±256 on all axes (PD069)|
|21 torch|Authored min point±unsigned param4|
|22 lava|Authored min−512 and max+512|
|39 teleport stars|Authored min point±256|
|4,6,7,8,10,15,16,18,19,23,24,25,26,28,30,31,33–37,40–52|±65553|

Class27's native constructor returns−1 and does not create a group. Classes29/32/38 do not assign explicit bounds in their constructors; their renderer allocation defaults to a zero box. Class32 uses its separate always-update flag. Invisible parent38's child39 groups have independent bounds. Rain0 starts from its authored min/max and persistently extends its stored box with each newly initialized drop position and its floor point in `004796a0`, including subsequent respawns. The weather manager owns that evolving box. The class17 group now retains its constructor box before later updates move its record position.

`nativeParticleGroupBounds(manager,item)` accepts the current managers' `groups` Map/array, `beams` Map, or `items` Map. Explicit native group bounds take precedence. Unknown bounds produce a pending diagnostic and preserve the existing cache; the helper does not silently invent a box or hide an unsupported group.

## Integration and scheduling

Construct `NativeParticleVisibility` with a `getBounds` callback using the scheduler's manager registry. Pass `visible:item => visibility.visible(item)` to scheduler traversals. Refresh after the normalized four-tick render batch, using the current native camera matrix, source planes, and far clip. Newly allocated entries are visible until their first refresh. Save/restore the visibility cache for deterministic continuation; native archive loads destroy renderer groups, so clear it when that pool is cleared.

Original cache refresh happened during actual rendering. Refreshing once per fixed logical render batch preserves the previous-pass cache relationship while removing the original dependency on presentation frequency. This is an explicit frame-independence adaptation. The same cached result must gate the corresponding browser effect visuals to preserve native group draw rejection; this helper alone does not wire renderers or claim screenshot parity.

## Verification

`tools/native/emulate_particle_visibility.py` executes original `0042cad0`, Y/X/Z camera rotations, `00472040`, and `004a5be0` without code hooks in those computations. Its1,136 cases include near/far and side boundaries, quantized angle boundaries, translated and rolled cameras, and random finite boxes. All18,176 matrix values,18,176 plane values,27,264 transformed corner coordinates and1,136 boolean results match exactly.94 constructor-bound cases execute their original arithmetic; common particle initialization and external allocation/audio/light/child calls are substituted, so they validate only constructor bounds. A separate native allocation/render fixture proves initial visibility1, zero-particle cache updates, and skipping a freed record.

Run `node tools/compare_particle_visibility.mjs` or `node --test tests/particle-visibility.test.js`. The helper's six tests and the16 ballistic tests passed. This is component evidence, not a full native camera/particle frame comparison or complete campaign validation.

The cutscene adapter `nativeParticleViewFromPreparedMatrix` reflects both world input and camera output Z (`F * view * F`) and rounds the resulting matrix to float32. A point-basis regression verifies this coordinate identity; it is not a native cutscene playback fixture. `adaptedParticlePlanes` expands the native4:3 planes for a wide or tall browser viewport by scaling X bymin(1,(4/3)/aspect) andY bymin(1,aspect/(4/3)). The native function remains unchanged and exact; this separate adaptation has identity/axis regression tests. With these additions, the visibility module has eight passing tests.

Final pool audit added the private rain-splash constructor `0047a180`. It assigns±65553 even though its scheduler class remains0; the browser's private `rainSplash` kind therefore resolves this box separately from its parent rain. Two original constructor cases raise the bound-fixture count to94, all exact.
