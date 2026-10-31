import { BufferAttribute, Matrix4 } from 'three';
import {isNativeByteTexture,NATIVE_TEXTURE_MAP_FRAGMENT} from './native-texture.js';
import {applyNativeKeyedTexture} from './native-keyed-texture.js';

// 004102e7 prepares this lookup at00521954; array0 is signed index-256.
// The live original table matches PC24. Its CRT acos uses rounded product/
// sqrt plus FPATAN, then the caller rounds the scale and offset separately.
const f = Math.fround;
const shadeTable = new Float32Array(512);
const encodedModulationMaterials = new WeakSet();
for (let i = -256; i < 256; i++) {
  const input = f(i * (1 / 252));
  const angle = Math.atan2(f(Math.sqrt(f(f(1 + input) * f(1 - input)))), input);
  // The original unordered comparison selects .25 for invalid-domain padding.
  shadeTable[i + 256] = Number.isNaN(angle) ? .25 : f(Math.max(.25, Math.min(.98, f(Math.abs(f(angle * .31830987732601135)) + .25))));
}
// 00415762/94 subtract exact0.5 and FISTP under nearest-even. At integral
// boundaries this differs from floor; each preceding multiply is PC24 too.
function nativeShadeInteger(value) {
  const shifted = f(value - .5), low = Math.floor(shifted), fraction = shifted - low;
  return fraction < .5 ? low : fraction > .5 ? low + 1 : low % 2 === 0 ? low : low + 1;
}
export function nativeNormalIntensity(x, y, z) {
  const length = f(Math.sqrt(f(f(f(x * x) + f(z * z)) + f(y * y))));
  if (!(length > 0)) return 0; //00415803 writes opaque black for a zero normal.
  const index = nativeShadeInteger(f(f(x * 252) / length));
  return shadeTable[index + 256];
}

/** Original software-transformed D3D diffuse is encoded byte RGB. Native maps
 * filter their stored components before this explicit sample decode. Retain
 * the established encoded diffuse multiplication and final display transfer. */
export function applyNativeColorModulation(material) {
  // Three copies userData into clones but leaves shader hooks at defaults.
  if (encodedModulationMaterials.has(material)) return material;
  encodedModulationMaterials.add(material);
  material.userData.nativeEncodedModulation = true;
  const previous = material.onBeforeCompile, cacheKey = material.customProgramCacheKey.bind(material);
  material.onBeforeCompile = function(shader, renderer) {
    previous.call(this, shader, renderer);
    if(isNativeByteTexture(this.map))shader.fragmentShader=shader.fragmentShader.replace('#include <map_fragment>',NATIVE_TEXTURE_MAP_FRAGMENT);
    shader.fragmentShader = shader.fragmentShader.replace('#include <color_fragment>', `
      diffuseColor = sRGBTransferOETF( diffuseColor );
      #include <color_fragment>
      diffuseColor = sRGBTransferEOTF( diffuseColor );
    `);
  };
  const originalKey = cacheKey();
  material.customProgramCacheKey = () => `${originalKey}:kao-byte-rgb-v2:${isNativeByteTexture(material.map)?'raw':'standard'}`;
  material.toneMapped = false; material.needsUpdate = true;
  return applyNativeKeyedTexture(material);
}

/** Equal-weight unit face normals, summed at the original shared vertices.
 * This must use faces from T83d, not the duplicated display-command vertices.
 * Input/output axes are the prepared Three.js axes. */
let scratchTransformed = new Float32Array(0), scratchNormals = new Float32Array(0);
export function nativeModelColors(positions, faces, matrix, sourceIndices, baseColor = [255, 255, 255], output) {
  //PD118: scratch buffers are reused; normals start from zero as a new array would.
  const n = positions.length; if (scratchTransformed.length < n) { scratchTransformed = new Float32Array(n); scratchNormals = new Float32Array(n); }
  const transformed = scratchTransformed, normals = scratchNormals; normals.fill(0, 0, n);
  const e = matrix.elements || matrix;
  for (let i = 0; i < n; i += 3) {
    const x = positions[i], y = positions[i + 1], z = positions[i + 2];
    transformed[i] = e[0] * x + e[4] * y + e[8] * z + e[12];
    transformed[i + 1] = e[1] * x + e[5] * y + e[9] * z + e[13];
    transformed[i + 2] = e[2] * x + e[6] * y + e[10] * z + e[14];
  }
  for (const face of faces) {
    const a = face[0] * 3, b = face[1] * 3, c = face[2] * 3;
    const ux = f(transformed[b] - transformed[a]), uy = f(transformed[b + 1] - transformed[a + 1]), uz = f(transformed[b + 2] - transformed[a + 2]);
    const vx = f(transformed[c] - transformed[a]), vy = f(transformed[c + 1] - transformed[a + 1]), vz = f(transformed[c + 2] - transformed[a + 2]);
    let x = f(f(uy * vz) - f(uz * vy)), y = f(f(uz * vx) - f(ux * vz)), z = f(f(ux * vy) - f(uy * vx));
    const squared = f(f(f(z * z) + f(y * y)) + f(x * x));
    if (squared > 0) {
      const inverse = f(1 / f(Math.sqrt(squared))); //00418100 reciprocal sqrt.
      x = f(inverse * x); y = f(inverse * y); z = f(inverse * z);
    }
    normals[a] += x; normals[a + 1] += y; normals[a + 2] += z;
    normals[b] += x; normals[b + 1] += y; normals[b + 2] += z;
    normals[c] += x; normals[c + 1] += y; normals[c + 2] += z;
  }
  output ||= new Float32Array(sourceIndices.length * 3);
  for (let i = 0; i < sourceIndices.length; i++) {
    const p = sourceIndices[i] * 3, x = normals[p], y = normals[p + 1], z = normals[p + 2];
    const shade = nativeNormalIntensity(x, y, z);
    for (let channel = 0; channel < 3; channel++) output[i * 3 + channel] = nativeShadeInteger(f(baseColor[channel] * shade)) / 255;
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
  const matrix = new Matrix4(), lastMatrix = new Matrix4(), lastColor = [NaN, NaN, NaN]; let lastVersion = -1, lastAttribute = null;
  function update(camera) {
    mesh.updateWorldMatrix(true, false); camera.updateWorldMatrix(true, false);
    matrix.multiplyMatrices(camera.matrixWorldInverse, mesh.matrixWorld);
    //PD130: the colours follow only from the pose, this matrix and the base colour.
    const posed = geometry.getAttribute('position').version, colorAttribute = geometry.getAttribute('color');
    if (lastVersion === posed && lastAttribute === colorAttribute && !getPositions && matrix.equals(lastMatrix) && lastColor[0] === baseColor[0] && lastColor[1] === baseColor[1] && lastColor[2] === baseColor[2]) return;
    lastVersion = posed; lastAttribute = colorAttribute; lastMatrix.copy(matrix); lastColor[0] = baseColor[0]; lastColor[1] = baseColor[1]; lastColor[2] = baseColor[2];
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
