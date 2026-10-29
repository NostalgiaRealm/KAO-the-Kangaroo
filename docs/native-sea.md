# Original sea surface

`src/game/sea.js` recovers the original `49ffc0` geometry and `4a0470` draw data. `src/sea-visuals.js` renders that geometry with the original procedural texture. This surface was previously absent from the browser scene. It is enabled in nine shipped scenes: boss.02, level.04, level.08, bonus.12, level.12, level.14, level.25, level.26 and level.29. `evidence/assets-sea-inventory.json` preserves their authored parameters.

## Geometry, alpha and time

The source sets active=true on initialization independently of the configured `sea.enable`. It forms an axis from point1 to point2, normalizes it to 1024 units and obtains a perpendicular axis by a quarter-turn around Y. The grid has 16 rows and `trunc(trunc(length+1024)/1024)+16` columns, with eight cells of margin on each end. A segment shorter than one unit instead uses a unit X axis and 16 columns. That degenerate case is preserved.

Every source position and packed vertex alpha is retained with the observed PC24 rounding. The alpha fades with perpendicular distance in the middle of the segment and three-dimensional distance from the nearer authored endpoint in the end margins. The fade radius is 8192 units. Fully transparent quads are omitted; other quads retain all four vertex alphas. Each quad subtracts the floor of its minimum U and V from its texture coordinates. This also preserves negative tiling.

Level29 has different endpoint heights. The original Y rotation retains the axis Y component, so this surface slopes in both grid directions. It has not been flattened. All surface vertices receive a shared Y displacement of `sinTable[(tick*25)&8191]*10`.

The gameplay query `4a09f0` is deliberately separate. It requires configured enable, active enable and strict `position.y < point1.y`; it ignores X/Z and point2. On success it returns point1.y plus the same wave displacement. The existing `nativeSeaHeight` matches the recovered source, including the sloped scene's simpler gameplay height.

## Texture and rendering

`49ffc0` loads sea.texname through procedural loader `494050`, even when the same texture is absent from the map's material list. The default is 722; the other shipped sea texture is 926. Normal asset preparation now writes `manifest.seaTextures` with these original mode1 descriptors and BMP pixels using the PT palette. Original assets and unmodified image conversions remain available. The shared procedural water generator changes pixels on its eight-tick schedule.

The native render order at `448d60` is world/characters/player pass0, their pass1, sea, particles, hero/character shadows, then flares. Pickup shadows belong to `41a680(1)`, before sea. Sea uses renderer blend mode2 (SRCALPHA/INVSRCALPHA), depth testing with depth writes disabled, and fog disabled. Source far clipping is 32767 for this pass, regardless of the world's configured fog far limit.

The browser mesh uses render layer2. Root's native pass orchestration retains the shared depth buffer. A shader clamps only sea clip-space depths beyond the world camera's far limit, while retaining the ordinary camera depth mapping everywhere else; fragments past depth32767 are discarded. This is an explicit WebGL adaptation to the original renderer's independent inverse-depth test and software far clip. It permits sea beyond fog.max without changing the depth mapping of existing world geometry. Original texture RGB and vertex tint are multiplied in encoded color space. GPU texture filtering still follows the port's existing browser texture policy.

## Integration and ownership

Call `await createNativeSeaVisuals(scene,{signal})` after props and `scene.sea` exist. It attaches its object to `scene.scene`; its mesh is already on `NATIVE_RENDER_LAYERS.sea`. Call `updateNativeTicks(tick)` on the logical clock and `dispose()` during scene teardown. It reads the shared `scene.sea.enabled` and `.active` on every update. Scene event save/restore owns the active flag; the visual has no additional gameplay archive fields. The helper owns its geometry, material and generated DataTexture. The original PNG remains owned by the scene texture cache. Aborting an in-flight image load releases generated resources and never attaches the mesh.

## Reproduction and scope

Run:

```sh
re-python tools/native/emulate_sea.py '/path/to/original/kao.exe'
node --test tests/sea.test.js tests/sea-visuals.test.js tests/procedural-texture.test.js
python3 tools/prepare_assets.py --source '/path/to/original' --only images --skip-video --skip-audio
python3 tests/test_assets.py
python3 tools/validate_prepared.py
```

The original-execution fixture contains 12 initialization cases, including all nine shipped configurations: 5,117 source vertices, 4,242 drawn quads and 600 height queries. All match exactly. The allocator and procedural texture handle leaves are captured. The draw fixture substitutes projected screen coordinates and zero clip flags only; original topology, UV, alpha rejection, render-state selection and wave matrix execute unchanged. It therefore does not claim rasterization or clipping parity from the fixture. The dedicated renderer tests cover conversion, original blend state, shared enable state, wave timing, visibility restoration and cancellation/disposal. Eleven focused JS tests and 22 asset tests pass; prepared asset validation reports zero errors and the existing 17 unrelated warnings. A live native/browser sea image comparison has not yet been performed.
