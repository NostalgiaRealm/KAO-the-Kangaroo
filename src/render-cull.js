import { Box3, Frustum, Matrix4, Sphere } from 'three';

/** PD107: the frustum three culls with, for objects whose per-frame work is skipped
 * before the render. A proxy's box covers all its key frames; the margin covers
 * the interpolated poses between them. */
export class RenderCull {
  constructor() { this.frustum = new Frustum(); this.matrix = new Matrix4(); this.sphere = new Sphere(); this.box = new Box3(); }
  begin(camera) {
    this.matrix.multiplyMatrices(camera.projectionMatrix, camera.matrixWorldInverse);
    this.frustum.setFromProjectionMatrix(this.matrix, camera.coordinateSystem, camera.reversedDepth);
  }
  //PD136: the box itself, expanded by the margin; tighter than a sphere around it.
  boxVisible({ min, max }) {
    const x = (max.x - min.x) * .25 + 32, y = (max.y - min.y) * .25 + 32, z = (max.z - min.z) * .25 + 32, box = this.box;
    box.min.set(min.x - x, min.y - y, min.z - z); box.max.set(max.x + x, max.y + y, max.z + z);
    return this.frustum.intersectsBox(box);
  }
  pointVisible(point, radius) {
    this.sphere.center.set(point[0], point[1], point[2]); this.sphere.radius = radius;
    return this.frustum.intersectsSphere(this.sphere);
  }
  sphereVisible(sphere, mesh) {
    mesh.updateWorldMatrix(true, false);
    return this.frustum.intersectsSphere(this.sphere.copy(sphere).applyMatrix4(mesh.matrixWorld));
  }
}
