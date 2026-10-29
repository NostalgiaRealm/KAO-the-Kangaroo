# Native fog

`src/native-fog.js` replaces Three's smoothstep of interpolated camera depth
with the original quantized linear **vertex** fog factor. It leaves color
conversion, framebuffer depth/color precision, antialiasing and audio sampling
policy unchanged. The byte quantization belongs to the original fog effect;
it is not a 16-bit output-color limit.

## Original arithmetic

`448d60` enables renderer state 7 and passes the current fog minimum/maximum
through `5ccdbc`, with packed RGB color through `5ccdc0`. The DLL interface
table is `1001e2b0` (copied to EXE `5ccd28`). Range offset 0x94 selects thunk
`10001145` → `10005cb0`; color offset 0x98 selects `10001091` → `10005cf0`.

The range function stores both bounds and float32(255 / float32(far − near)).
Both actual upload paths use the same fog arithmetic:

- Lines: interface offset 0x7c → `1000112c` → `10004f30`.
- Polygon fans/strips: offset 0x78 → `10001073` → wrapper `100048e0` →
  `1000104b` → `100051f0`.

Below the minimum, fog amount is zero. Above the maximum it is 255. Inside the
range, the uploader computes float32(float32(depth − near) × stored scale),
then uses x87 `FISTP` with the live-confirmed `007f` control word: nearest
integer, ties to even. It packs **255 minus that byte** into specular alpha.
The ordinary opaque and alpha-blend paths preserve input diffuse RGB.
The additive mode's separate RGB premultiplication is outside this fog helper.

The input is positive camera-space Z from the software projection record,
not Euclidean distance, normalized device depth or reciprocal depth. Near/far
camera clipping is a separate step. `45b770` supplies defaults minimum 1024,
maximum 2048 and packed color `0xffbebebe`; authored zero values must not be
replaced by JavaScript `||` fallbacks.

`10005cf0` sends the original packed color unchanged as D3D render state 34,
FOGCOLOR, skipping redundant writes. The port's Three 0.186.1 Basic shader
already blends fog after `colorspace_fragment`, and `refreshFogUniforms`
converts the fog color into the renderer output color space. Thus its encoded
RGB mix is retained. The mismatch was interpolation/quantization, not a need
to apply a second color transfer to fog RGB.

## Interpolation and integration

Microsoft's [vertex-fog documentation](https://learn.microsoft.com/en-us/windows/win32/direct3d9/vertex-fog)
describes application-supplied specular-alpha fog factors interpolated across
the polygon. The available reference-wrapper source at d7vk commit
`18b3643bddb0d7e384eb5f2046f6d89bd86b97ae` reads `specular.w` for transformed
vertices and supplies `out_Fog` as an ordinary perspective-interpolated varying.
Its fragment shader uses that value directly for fog. Relevant file hashes and
scope are retained in `evidence/native/fog-interpolation-reference.json`.
The browser helper likewise uses an ordinary varying; it does not add a
`noperspective` correction.

```js
// After current dynamic meshes exist, before the native render passes:
prepareNativeFogMaterials(scene.scene);
```

The traversal installs composable shader hooks on standard fog-enabled
materials, once per material identity. It skips custom sky/sea ShaderMaterials.
It also covers later-created projectiles, particles and material clones.
`applyNativeFog(material)` is available for direct installation. WeakSet
identity tracking is necessary because Three copies `userData` but does not
copy `onBeforeCompile`; the same narrow correction was made to
`applyNativeColorModulation`. Diagnostic userData flags remain available.

The vertex hook computes the byte-derived fog amount from `-mvPosition.z` and
Three's current fog uniforms. The fragment hook mixes the encoded output RGB
with the current fog color. Material `fog:false` remains authoritative, so
additive effects and other native fog-disabled passes do not acquire fog.

## Particle material policy

The original state dispatcher `10005760` caches world fog at state7.
Changing state5 to mode0 or mode2 reenables D3D `FOGENABLE` from that cache;
mode1 or mode3 disables raster fog. Eight original dispatcher executions
retain the full render-state writes in `fog-emulated.json.blendFogStates`.
The billboard (`4973e0`) and indexed (`497900`) frontends set descriptor
state5 without overriding world state7.

The port therefore enables the shared fog shader for mode2 footprints40,
snowboard35/42 ribbons and spray, motorboat34/crocodile36 wakes, and the mode2
runs of boss plume52. Runtime billboard wrappers mark the material for
recompilation when switching its fog policy. Additive runs retain `fog:false`.
Hovercraft33 is deliberately unchanged: initializer `486c60` explicitly
writes mode1 to both its billboard+0x3e and indexed descriptor+0x20.
This differs from water-wake initializer `487b20`, which writes mode2.
The separate additive upload helper handles its source fog-distance attenuation;
that arithmetic is not a raster blend toward the fog color.

## Sky

The sky is projected separately by `4a2f80`, which adds 460 to its rotated
camera depth. `4a1ea0` multiplies that depth by `sky.fogcoef` for ordinary dome
vertices before calling the same polygon uploader. Alpha-marker 254 celestial
vertices bypass this multiplier, and `4a2b70` disables fog for the celestial
and panorama passes. Twenty-four original executions confirm this boundary,
including a zero coefficient that yields native infinite reciprocal depth.

`src/sky.js` therefore calculates the same quantized amount in its vertex
shader from `(460 − eye.z) × sky.fogcoef`. The fragment shader interpolates the
amount and retains its existing encoded RGB blend. Sky positions, projection,
texture movement and visible-field adaptation were not changed. The scene forwards its current fog color, range and enabled state on each
render. Existing `vFogColor` actions and archived color restoration therefore
reach the dome as well as world materials; panorama and celestial passes remain
fog-free. A regression changes/restores the shared state, including near zero.

## Evidence and limits

`tools/native/emulate_fog.py` executes the original DLL range and both upload
kernels, stopping before GPU drawing. All **464** retained vertices match the
CPU helper, including below/inside/above ranges, nearest-even ties, disabled
fog, equal/inverted ranges and both opaque/alpha modes. Three packed fog-color
writes also match; eight original blend/fog state transitions confirm the particle material policy. `tools/native/emulate_sky_fog.py` captures the original sky
frontend separately. The original binaries are read-only.

```sh
re-python tools/native/emulate_fog.py '/path/to/original/rdx6f.dll'
re-python tools/native/emulate_sky_fog.py '/path/to/original/kao.exe'
node --test tests/native-fog.test.js tests/sky.test.js tests/model-lighting.test.js
```

Fifteen focused tests cover the original fixture bytes, sky boundary, hook
composition, cloned materials and unchanged custom/disabled-fog paths.
These do not establish pixel-identical GPU rasterization. GPU arithmetic may
round differently at rare half-byte boundaries; original software clipping
may create and quantize additional vertices before upload, whereas WebGL clips
interpolants after vertex shading. The ordinary varying matches the inspected
reference wrapper, without claiming identical interpolation on every original
Direct3D hardware device. Existing texture filtering and model pose precision
remain separate limitations.
