# Original animated-object placement

Animated model proxies loaded by `0x4564b0` use transform type6. `0x42dc50` interprets the three packed16-bit angles as Z, Y, X, in that order. Each rotation uses the source sine table indexed by `unsignedAngle >> 3`. After reflecting native world Z into prepared coordinates, the column matrix is `Rx(-raw2) * Ry(-raw1) * Rz(raw0)`.

`src/proxy-transform.js` centralizes this mapping as Three's XYZ Euler, with the native8-unit quantization applied before conversion to radians. `OriginalScene.load` calls it for every animated-object proxy. The previous scene assignment instead treated raw0 as X and raw2 as Z and used ZYX composition; foliage with compound angles therefore leaned around the wrong axes.

Position and scale still come directly from the prepared source placement. `OriginalScene.updateCollisionWorld` supplies each proxy's `mesh.matrixWorld` to `NativeProxyCollision`, so display and collision inherit the same corrected rotation. The helper does not alter texture conversion, color precision or any rendering setting.

`tools/native/emulate_proxy_transform.py` executes the original `0x42cad0` identity initializer and `0x42dc50` transform routine, including all native matrix helpers. It uses measured gameplay FPU007f and validates its generated startup trig table against the complete native table dump. No called routine is replaced. The fixture contains all2001 shipped proxy placements plus27 angle/scale boundary cases.

The Three helper uses double-precision quaternion/matrix arithmetic and mathematical trig, whereas the original uses its float sine table and PC24 operations. This comparison therefore declares a matrix-element tolerance of `5e-7 * max(1, abs(scale))`. The measured maximum normalized residual is `2.0635325012619e-7`, and maximum absolute residual is `4.4408637329095e-6`. All2028 transforms pass. This verifies axis mapping, composition, unsigned wrapping, quantization, scale and translation; it does not establish full rendered pixel equality or resolve native/browser animation sampling phase. Reference foliage recapture is tracked separately.

Evidence: `evidence/native/proxy-transform-emulated.json`, `proxy-transform-comparison.json`, source pseudocode `0042dc50.c`/`004564b0.c`, and `tests/proxy-transform.test.js`.
