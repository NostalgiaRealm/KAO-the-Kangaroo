# Scripted camera paths and controls

`src/game/scripted-camera.js` implements the path construction, sampling and distance search used by the original camera. `NativeCamera` resolves all seven formerly missing shipped camera commands: `vCameraOriginPos`, `vCameraAttachPath`, `vCameraAttachPath1`, `vCameraDetachPath`, `vCameraFollowAngle`, `vCameraInvertY` and `vForceCameraHome`.

Pass the prepared scene's `scripts.cmapaths` text as the `paths` constructor option. Path coordinates remain native XYZ; `NativeCamera` applies its existing `coordinateZ` conversion only at the prepared scene boundary. Existing prepared zones supply the reference argument to `vCameraOriginPos`. Snapshot/restore includes the selected path, search time, sampled point and attachment radius.

## Recovered behavior

- `00450cc0`, `00450a40`, `0044ef30` and `0044f270` construct the endpoint and interior Hermite tangents. `00450b60` samples them with the original reverse summation order and PC24 rounding.
- `00426920` attaches the first path or the case-insensitive named path. It samples at time 0.5, records the horizontal distance from that point to the hero, and stores search time 0.1. This difference is retained.
- `00426aa0` moves backward in increments of 0.01 or forward in increments of 0.001, then bisects the bracket to a width below 0.0001. It seeks the original attachment radius around the moving hero. Reaching an endpoint detaches the path. The original near-equality early exit can retain the previous stored time even though the sampled point changed; that behavior is preserved.
- A path replaces the ordinary camera candidate/collision search. Position smoothing still runs, while the path directly sets both endpoint and smoothed yaw. An abyss endpoint freeze detaches the path.
- `00429f50` moves the camera around the zone center's horizontal direction, using the current camera distance plus 16. The zone's Y coordinate is ignored. `00429840` changes follow-angle mode while compensating the current angle by hero yaw; it does not replace the configured target angle.
- `0043ef20` applies InvertY only when `CameraRelativeControll` is enabled. Its native default is zero, and the supplied INI does not override it. The port retains the original tank-control default. This work does not claim an implementation of the optional camera-relative movement mode.

## Verification and limits

`tools/native/emulate_scripted_camera.py` executes the original code under the measured gameplay x87 control word `007f`, using the live captured original sine table. It hooks heap allocation/free and diagnostic logging only. The resulting `evidence/native/scripted-camera-emulated.json` includes all four authored paths from levels 03, 06 and 20, 36 spline samples, 160 tracking observations, 12 control cases and nine OriginPos resets. The JavaScript values match these original samples exactly. Six new regression tests also cover prepared-coordinate conversion, collision-search bypass, snapshot restoration and abyss detachment.

These controlled fixtures establish the camera kernels and handler behavior, not a complete native playthrough of those levels. No claim is made for the original sampler's out-of-range access at an exactly equal node-count search time; the measured authored trajectories do not hit that boundary. The complete scene camera/collision composition remains covered by its separate evidence and tests.
