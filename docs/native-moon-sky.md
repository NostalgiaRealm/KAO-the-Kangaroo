# Windows flares and sky sprites

The render log label `flares` does not identify a missing Windows renderer. `00448d60` calls thunk `0040222a` after character shadows, but its target `00444630` is one byte, `C3` (`RET`). Executing the original thunk/body makes no memory writes or renderer calls. The port requires no extra flare layer, update clock, snapshot state or effect for this function.

The audit did identify a separate omission: `004a2b70` draws configurable sun, moon and nebula quads at the end of the **background sky** pass. `0045b770` reads eight records (`moon`, `moon1` through `moon7`), `0045b0b0` loads their textures, and `004a2190` constructs their vertices. Twenty prepared scenes contain25 enabled descriptors. The three in bonus20 are suppressed by its skytype0, leaving22 active quads across19 scenes, including the first intro scene and the multiple moons/nebula in level23. `src/moon-sky.js` now supplies their geometry and rendering through the existing `createNativeSky` interface.

## Source behavior and integration

Defaults are disabled, angle0, height128, scale/scalex/scaley1, intensity128 and horizontal0. Intensity is confusingly named `moon.alpha` in the data: the original converts it to equal vertex RGB channels while setting the alpha byte to254. The native draw uses additive ONE+ONE, fog disabled and no depth writes. It occurs after dome/panorama drawing and before world geometry. The port retains full-color texture RGB and full-color WebGL output; it does not introduce a16-bit framebuffer or palette restriction.

The later DLL vertex upload scales those RGB bytes by254/255, quantizes them with the native biased ties-to-even conversion and forces output alpha255. `nativeMoonData` preserves the frontend's original RGBA for geometry evidence; the renderer uses `nativeAdditiveDiffuse` for the subsequent upload. See [native additive upload](native-additive-upload.md).

The existing normal PNG conversions of `misc/sky/sun.bmp`, `moon1.bmp`, `moon2.bmp`, `moon3.bmp` and `mglawica.bmp` are used directly. Their decoded RGBA pixels equal the original BMP pixels. They must not use the dome/panorama atlas preparation. Existing scene `config` fields already contain every descriptor, so no new extraction metadata or scene/main API is required. `tools/prepare_assets.py` already creates these normal PNGs and preserves the unrelated sea texture descriptors.

The vertices use the original quantized yaw, `[40,2,40]` sky scale, translation-free view and fixed sky projection. The shader clips at native depth32. Widescreen/portrait expansion follows the existing documented sky adaptation. Sky sprites have no animation clock or RNG; their visibility follows the existing sky object. Geometry/materials are disposed with the sky, while loaded textures remain owned by the scene cache.

## Original defect correction

`004a2190` stores UVs `(0,0),(255,0),(255,255),(255,0)` in the quad, duplicating corner1 at corner3. Executing `004a1fc0 → 004a1ea0 → 00439550` confirms all four coordinates reach the renderer interface, normalized by256. Both geometric triangles consequently sample the same half of the source texture, with opposite orientation. This is a folded texture mapping, not an unused fourth entry or a zero-area geometric triangle.

The requested Section8 correction changes only the rendered fourth coordinate to `(0,255)`. The source-exact helper and original fixtures retain the defective UVs; the renderer explicitly requests the correction. Positions, intensity, texture content, camera projection, visibility and all gameplay remain unchanged. Regression tests check the native draw output and the corrected rectangular mapping separately. Native/browser pixel comparisons must account for this intentional difference.

## Evidence and limits

`tools/native/emulate_moons.py` executes the original geometry and projection under measured gameplay FPCW007f with the live captured sine table. `evidence/native/moon-sky-emulated.json` contains25 authored records,54 controlled geometry boundaries and1,580 projected vertices. All source vertex, color, UV, projection and near-plane values match the JavaScript helper exactly. The external renderer capture separately proves fourth-corner consumption; the flare trace proves the empty Windows pass. Five source/prepared texture hashes and exact decoded-pixel comparisons are included.

The six new tests plus the five existing sky tests pass. This covers arithmetic, asset selection, material state, pass placement, aspect forwarding and resource disposal. It does not establish native/browser pixel equivalence or complete scene visibility coverage; those remain visual validation work. The later integrated builds and browser checks are recorded in validation.md. Entry screenshots may occlude authored sprites and do not establish pixel equivalence.
