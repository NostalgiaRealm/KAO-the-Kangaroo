# Black squares around coins on a phone (2026-10-29)

**Device.** Fairphone 5 (Android 15), Chrome 156.0.8078.73, ANGLE on Qualcomm Adreno 643 (OpenGL ES 3.2). The phone was connected over USB. The local build was reached through `adb reverse`, and the page was controlled through Chrome remote debugging. Captures are the WebGL buffer read back before presentation, at 682×1350 (the touch Auto budget).

**Symptom.** Every coin was drawn as a black square (`phone-before-baseline.png`, `before-after-crop.png`, left). The same build showed no squares in SwiftShader (`swiftshader-phone-budget.png`) or in the Android emulator on a desktop GPU (`emulator-baseline.png`).

**What was ruled out.**
- **Texture contents.** The decoded image and the texture three.js uploaded, read back through a framebuffer, both have exact alpha: 1,846 texels at 0 and 2,250 at 255.
- **Material settings.** Opacity is 1, there is no vertex-colour alpha, and the keyed uniforms are enabled = 1, mode = 0.
- **Shadows and filtering.** Hiding the pickup shadows or using nearest filtering changes nothing.
- **The port's fallback test.** Turning the keyed path off, so three.js's own `alphaTest` runs inside the same `else` branch, changes nothing.
- **The port's other hooks.** A plain `MeshBasicMaterial({map, alphaTest: .5})`, without the hooks, renders correctly (`toggles-T5-plain-basic.png`).

**Cause.** The keyed alpha test (`NATIVE_KEYED_ALPHA_FRAGMENT`) discarded inside an `if/else` on a uniform. On this GPU those discards did not take effect, so the transparent texels, stored as black, were drawn.

**Shader variants tested on the phone** (`probe-shader.mjs`, `shader-X*.png`). All three work:
- **X1:** the same logic, computing a kill flag in both branches and discarding once after them.
- **X2:** the keyed test alone, with no branch.
- **X3:** three.js's test alone, with no branch.

**Fix.** X1 went into `src/native-keyed-texture.js` (cache key `kao-native-key-mask-v2`). Its results are identical to the previous logic. On the phone, the shipped build `index-yt-JXwaw.js` draws clean coins (`phone-after-fixed-build.png`).
