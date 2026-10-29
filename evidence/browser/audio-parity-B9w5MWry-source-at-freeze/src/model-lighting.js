import { BufferAttribute, Matrix4 } from 'three';

// 0x40fb60 prepares this lookup at 0x521954; index0 is signed index-256.
// 0x4b3070 is the x87 acos wrapper, with its argument stored as float32.
const shadeTable = new Float32Array(512);
const encodedModulationMaterials = new WeakSet();
for (let i = -256; i < 256; i++) {
  const input = Math.fround(i / 252);
  // The table has invalid-domain padding; valid normalized normals use ±252.
  shadeTable[i + 256] = Math.fround(Math.max(.25, Math.min(.98, Math.abs(Math.acos(Math.max(-1, Math.min(1, input))) * .31830987732601135) + .25)));
}
export function nativeNormalIntensity(x, y, z) {
  const length = Math.hypot(x, y, z);
  if (!length) return 1; // Native degenerate normal writes opaque white.
  const index = Math.max(-252, Math.min(252, Math.floor(Math.fround(x * 252 / length))));
  return shadeTable[index + 256];
}

/** Original software-transformed D3D diffuse is encoded byte RGB. Three's
 * texture is decoded to linear on sampling; multiply in encoded space and
 * return to linear before the renderer's output transfer. The GPU texture's
 * filtering still occurs in its configured color space. */
export function applyNativeColorModulation(material) {
  // Three copies userData into clones but leaves shader hooks at defaults.
  if (encodedModulationMaterials.has(material)) return material;
  encodedModulationMaterials.add(material);
  material.userData.nativeEncodedModulation = true;
  const previous = material.onBeforeCompile, cacheKey = material.customProgramCacheKey.bind(material);
  material.onBeforeCompile = function(shader, renderer) {
    previous.call(this, shader, renderer);
    shader.fragmentShader = shader.fragmentShader.replace('#include <color_fragment>', `
      diffuseColor = sRGBTransferOETF( diffuseColor );
      #include <color_fragment>
      diffuseColor = sRGBTransferEOTF( diffuseColor );
    `);
  };
  const originalKey = cacheKey();
  material.customProgramCacheKey = () => `${originalKey}:kao-byte-rgb-v1`;
  material.toneMapped = false; material.needsUpdate = true;
  return material;
}

/** Equal-weight unit face normals, summed at the original shared vertices.
 * This must use faces from T83d, not the duplicated display-command vertices.
 * Input/output axes are the prepared Three.js axes. */
export function nativeModelColors(positions, faces, matrix, sourceIndices, baseColor = [255, 255, 255], output) {
  const n = positions.length, transformed = new Float32Array(n), normals = new Float32Array(n);
  const e = matrix.elements || matrix;
  for (let i = 0; i < n; i += 3) {
    const x = positions[i], y = positions[i + 1], z = positions[i + 2];
    transformed[i] = e[0] * x + e[4] * y + e[8] * z + e[12];
    transformed[i + 1] = e[1] * x + e[5] * y + e[9] * z + e[13];
    transformed[i + 2] = e[2] * x + e[6] * y + e[10] * z + e[14];
  }
  for (const face of faces) {
    const [a, b, c] = face.map(v => v * 3);
    const ux = transformed[b] - transformed[a], uy = transformed[b + 1] - transformed[a + 1], uz = transformed[b + 2] - transformed[a + 2];
    const vx = transformed[c] - transformed[a], vy = transformed[c + 1] - transformed[a + 1], vz = transformed[c + 2] - transformed[a + 2];
    let x = uy * vz - uz * vy, y = uz * vx - ux * vz, z = ux * vy - uy * vx;
    const length = Math.hypot(x, y, z);
    if (length) { x /= length; y /= length; z /= length; }
    for (const i of [a, b, c]) { normals[i] += x; normals[i + 1] += y; normals[i + 2] += z; }
  }
  output ||= new Float32Array(sourceIndices.length * 3);
  for (let i = 0; i < sourceIndices.length; i++) {
    const p = sourceIndices[i] * 3, x = normals[p], y = normals[p + 1], z = normals[p + 2];
    const shade = nativeNormalIntensity(x, y, z);
    for (let channel = 0; channel < 3; channel++) output[i * 3 + channel] = x || y || z ? Math.floor(Math.fround(baseColor[channel] * shade)) / 255 : 1;
  }
  return output;
}

/** Install on a hero/enemy/cutscene model. World proxies use their shipped
 * baked colors instead; give those only applyNativeColorModulation(). */
export function createNativeModelLighting(data, mesh, { getPositions, baseColor = [255, 255, 255] } = {}) {
  if (!data.normalFaces) throw new Error('Model needs the prepared original normalFaces metadata');
  const geometry = mesh.geometry, sourceIndices = data.mesh.sourceIndices;
  const colors = new Float32Array(sourceIndices.length * 3), fallback = new Float32Array(data.mesh.sourcePositions);
  colors.fill(1);
  geometry.setAttribute('color', new BufferAttribute(colors, 3));
  for (const material of Array.isArray(mesh.material) ? mesh.material : [mesh.material]) { material.vertexColors = true; applyNativeColorModulation(material); }
  const matrix = new Matrix4();
  function update(camera) {
    mesh.updateWorldMatrix(true, false); camera.updateWorldMatrix(true, false);
    matrix.multiplyMatrices(camera.matrixWorldInverse, mesh.matrixWorld);
    let positions = getPositions?.();
    if (!positions) {
      // Read current command vertices; retained source positions cover any
      // original vertices omitted from the display stream.
      const p = geometry.getAttribute('position').array;
      for (let i = 0; i < sourceIndices.length; i++) for (let j = 0; j < 3; j++) fallback[sourceIndices[i] * 3 + j] = p[i * 3 + j];
      positions = fallback;
    }
    nativeModelColors(positions, data.normalFaces, matrix, sourceIndices, baseColor, colors);
    geometry.getAttribute('color').needsUpdate = true;
  }
  // Call before renderer.render: Three uploads attributes while constructing
  // its render list, before individual mesh.onBeforeRender callbacks.
  return { update, baseColor, dispose() {} };
}
