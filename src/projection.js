/** Original software projection, 0x495230 (thunk0x40307b), with the
 * degree-to-angle call at0x45c081 and map defaults at0x45b770.
 * A zero FOV has independent X/Y focal lengths, not a 60-degree perspective.
 * Nonzero FOV is horizontal and quantized through the native 16-bit angle. */
export function nativeProjection(fieldOfView = 0) {
  const angle = Math.trunc(fieldOfView * (65536 / 360)) & 65535;
  if (!angle) return { angle, focalX: 320, focalY: 300, scaleX: 1, scaleY: 1.25 };
  const radians = ((angle >>> 1) & 32767) * Math.fround(2 * Math.PI / 65536);
  const focal = Math.fround(640 / (2 * Math.tan(radians)));
  return { angle, focalX: focal, focalY: focal, scaleX: focal / 320, scaleY: focal / 240 };
}
/** Preserve native framing at4:3, expand horizontally for wide views and
 * vertically for portrait. The native default's unequal scale is retained. */
export function adaptedProjection(fieldOfView, aspect, referenceAspect = 4 / 3) {
  if (!(aspect > 0) || !Number.isFinite(aspect)) throw new Error('Invalid viewport aspect');
  const source = nativeProjection(fieldOfView);
  return { ...source, scaleX: source.scaleX * Math.min(1, referenceAspect / aspect), scaleY: source.scaleY * Math.min(1, aspect / referenceAspect) };
}
/** `fill`: always keep the reference vertical extent; a portrait view crops
 * the sides instead of expanding vertically. Authored views (the menu) were
 * never composed beyond the 4:3 frame; expanding a portrait view showed
 * unfinished geometry below it (the edge of the menu's dark water) and,
 * anchored at the bottom instead, the empty space above the sky band. */
export function applyNativeProjection(camera, fieldOfView, aspect, { fill = false } = {}) {
  const projection = fill ? filledProjection(fieldOfView, aspect) : adaptedProjection(fieldOfView, aspect);
  camera.aspect = aspect; camera.fov = 2 * Math.atan(1 / projection.scaleY) * 180 / Math.PI;
  camera.updateProjectionMatrix();
  camera.projectionMatrix.elements[0] = projection.scaleX;
  camera.projectionMatrix.elements[5] = projection.scaleY;
  camera.projectionMatrixInverse.copy(camera.projectionMatrix).invert();
  return projection;
}
/** Reference vertical framing at every aspect (horizontal follows the view). */
export function filledProjection(fieldOfView, aspect, referenceAspect = 4 / 3) {
  if (!(aspect > 0) || !Number.isFinite(aspect)) throw new Error('Invalid viewport aspect');
  const source = nativeProjection(fieldOfView);
  return { ...source, scaleX: source.scaleX * (referenceAspect / aspect), scaleY: source.scaleY };
}
