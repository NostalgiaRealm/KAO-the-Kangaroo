/** Native 0x4554c0 creates model-proxy collision triangles from T83d faces.
 * Face indices are A,C,B in native world; world-Z reflection yields A,B,C in
 * prepared coordinates. These differ from texture-split display triangles. */
export class NativeProxyCollision {
  constructor(data, placement) {
    this.data = data;
    this.part = { name: placement.name, kind: 'proxy', sourceOffset: placement.sourceOffset, flags: placement.flags, damage: placement.damage || 0,
      positions: new Float32Array(data.mesh.sourcePositions.length), indices: [], types: [], bounds: null };
    for (const face of data.facesRaw) {
      this.part.indices.push(face[0], face[2], face[4]);
      this.part.types.push((face[6] & 1 ? 0x80 : 0) | (face[6] & 4 ? 0x4000 : 0));
    }
  }
  update(sourcePositions, matrix) {
    const e = matrix.elements || matrix, p = this.part.positions;
    const min = [Infinity, Infinity, Infinity], max = [-Infinity, -Infinity, -Infinity];
    for (let i = 0; i < p.length; i += 3) {
      const x = sourcePositions[i], y = sourcePositions[i + 1], z = sourcePositions[i + 2];
      for (let j = 0; j < 3; j++) {
        const value = Math.fround(e[j] * x + e[j + 4] * y + e[j + 8] * z + e[j + 12]);
        p[i + j] = value; min[j] = Math.min(min[j], value); max[j] = Math.max(max[j], value);
      }
    }
    this.part.bounds = { min, max };
    return this.part;
  }
}
