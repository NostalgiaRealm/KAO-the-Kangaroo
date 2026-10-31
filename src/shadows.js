import { BufferGeometry, Float32BufferAttribute, Mesh, MeshBasicMaterial, Group, DoubleSide, LessDepth, Sphere } from 'three';
import { applyNativeColorModulation } from './model-lighting.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';

/** 0x46cf70 ordinary play uses the movement plane and departure scale,
 * and suppresses the hero shadow while a vehicle is attached. */
export function heroShadowState(player, {position, visible = true}) {
  return {position, plane: player.floorPlane, scale: player.leave?.renderScale ?? 1,
    visible: visible && !player.vehicles?.active};
}

/** 0x4175a0 case1: square at vertical ground hit, then orthogonally project
 * each corner onto the unit plane with one original unit of normal offset.
 * Plane and position use prepared map axes [x,y,-z]. */
export function heroShadowVertices(position, plane, halfSize = 24) {
  const [nx, ny, nz, distance] = plane;
  if (ny < Math.fround(.7)) return null;
  const [x, , z] = position, y = -(nz * z + nx * x + distance) / ny;
  const result = [];
  for (const [px, pz] of [[x + halfSize, z - halfSize], [x + halfSize, z + halfSize], [x - halfSize, z + halfSize], [x - halfSize, z - halfSize]]) {
    const delta = px * nx + y * ny + pz * nz + distance - 1;
    result.push(px - nx * delta, y - ny * delta, pz - nz * delta);
  }
  return result;
}
export const pickupShadowSize = type => type === 0 || type === 4 ? 32 : 64;
/** 0x419890 saves a floor hit at y+2; 0x419fc0 adds another .5. */
export function pickupShadowVertices(floorPosition, type) {
  const [x, floorY, z] = floorPosition, y = floorY + 2.5, radius = pickupShadowSize(type) * .5;
  return [x-radius,y,z+radius, x+radius,y,z+radius, x+radius,y,z-radius, x-radius,y,z-radius];
}
/** 0x41a680 suppresses a later shadow if any earlier active shadow's cached
 * center is within five units on every axis. */
export function duplicatePickupShadow(position, earlier) {
  return earlier.some(p => p && p.every((v, i) => Math.abs(v - position[i]) <= 5));
}
/** Original 0x419890 cache, called by0x419840 every fourth8ms tick.
 * Caller supplies the shared native RNG and collision/visibility probe. */
export class NativePickupShadowCache {
  constructor(items, { difficulty = 2, random, floorAt }) {
    this.items = items; this.difficulty = difficulty; this.random = random; this.floorAt = floorAt;
    this.records = items.map(() => ({ countdown: 0, invalid: true, position: null })); this.lastTick = null;
  }
  step(tick, state = this.items) {
    if ((tick & 3) || this.lastTick === tick) return false;
    this.lastTick = tick;
    for (let i = 0; i < this.records.length; i++) {
      const item = state[i], cache = this.records[i];
      if (!item || item.active === false || item.hidden) continue;
      if (cache.countdown < 2) {
        const position = item.position || this.items[i].position;
        const hit = this.floorAt({ x: position[0], y: position[1], z: position[2] }, { above: 0, objectMask: 1 });
        cache.invalid = !hit || hit.visible === false;
        if (!cache.invalid) {
          const next = [position[0], Math.fround(hit.y + 2), position[2]];
          const changed = tick === 0 || !cache.position || next.some((v, axis) => Math.abs(v - cache.position[axis]) > .01);
          cache.position = next;
          if (changed) { cache.countdown = 1; continue; }
        }
        // 0x4992c0 is trunc(lo + unsignedLCG /2^32 *(hi-lo)); hi is excluded.
        cache.countdown = 8 + this.random.range(24);
      }
      cache.countdown--;
    }
    return true;
  }
  visibleEntries(state = this.items) {
    const earlier = [];
    return this.records.map((cache, i) => {
      const item = state[i], original = this.items[i];
      const active = item && item.active !== false, valid = active && !cache.invalid && cache.position;
      const duplicate = valid && duplicatePickupShadow(cache.position, earlier);
      // The inner native duplicate loop tests active+valid only. A hidden or
      // other-difficulty earlier record can suppress a later drawing record.
      if (valid) earlier.push(cache.position);
      return { index: i, type: original.type,
        floorPosition: cache.position ? [cache.position[0], cache.position[1] - 2, cache.position[2]] : null,
        visible: Boolean(valid && !item.hidden && (original.difficulty & this.difficulty) && !duplicate) };
    });
  }
  capture() { return { lastTick: this.lastTick, records: structuredClone(this.records) }; }
  restore(snapshot) {
    if (!snapshot) { this.lastTick = null; this.records = this.items.map(() => ({ countdown: 0, invalid: true, position: null })); return; }
    this.lastTick = snapshot.lastTick; this.records = structuredClone(snapshot.records);
  }
}
function shadowMesh(texture, color) {
  const geometry = new BufferGeometry();
  geometry.setAttribute('position', new Float32BufferAttribute(new Float32Array(12), 3));
  geometry.setAttribute('uv', new Float32BufferAttribute([0,1, 0,0, 1,0, 1,1], 2));
  geometry.setIndex([0,1,2, 0,2,3]);
  // rdx6f state5=2 restores the cached world fog state for alpha blending.
  // Hero and pickup shadows therefore participate in scene fog as well.
  const material = applyNativeColorModulation(new MeshBasicMaterial({ map: texture, color, transparent: true, depthWrite: false, side: DoubleSide, fog: true }));
  material.forceSinglePass = true;
  const mesh = new Mesh(geometry, material); mesh.frustumCulled = false; mesh.visible = false; mesh.renderOrder = 10;
  return mesh;
}
/** The smallest sphere around a quad's corners that is centred on their mean. */
export function sphereOfQuad(positions, sphere) {
  const x = (positions[0] + positions[3] + positions[6] + positions[9]) / 4, y = (positions[1] + positions[4] + positions[7] + positions[10]) / 4, z = (positions[2] + positions[5] + positions[8] + positions[11]) / 4;
  let squared = 0;
  for (let i = 0; i < 12; i += 3) squared = Math.max(squared, (positions[i] - x) ** 2 + (positions[i + 1] - y) ** 2 + (positions[i + 2] - z) ** 2);
  sphere.center.set(x, y, z); sphere.radius = Math.sqrt(squared);
  return sphere;
}
function writeVertices(mesh, positions, visible) {
  mesh.visible = Boolean(positions && visible);
  if (positions) { mesh.geometry.getAttribute('position').array.set(positions); mesh.geometry.getAttribute('position').needsUpdate = true; }
}
/** Shared original textures, per-caster geometry. Callers supply floor
 * planes/hits; this module never substitutes an invented flat floor. */
export async function createNativeShadows(loadTexture, descriptors = {}) {
  const [heroTexture, pickupTexture] = await Promise.all([
    loadTexture(descriptors.hero?.url || '/assets/images/misc/shadow/denis8b.tga.alpha.png'),
    loadTexture(descriptors.pickup?.url || '/assets/images/misc/shadow/bonus.tga.png'),
  ]);
  const object = new Group(); object.name = 'original-shadows';
  const meshes = [];
  return {
    object,
    hero() {
      // 46cf70 draws after pass 1 under its strict ZFUNC5 (GREATER).
      const mesh = shadowMesh(heroTexture, 0x000000); mesh.material.depthFunc = LessDepth; mesh.layers.set(NATIVE_RENDER_LAYERS.shadows); meshes.push(mesh); object.add(mesh);
      return { mesh, update({ position, plane, scale = 1, visible = true }) { writeVertices(mesh, plane ? heroShadowVertices(position, plane, scale * 24) : null, visible); } };
    },
    pickup(type) {
      const mesh = shadowMesh(pickupTexture, 0xffffff); meshes.push(mesh); object.add(mesh);
      // Pickup source UV differs by a quarter-turn from hero; bitmap is nearly
      // radial but retain its original orientation and original border pixels.
      mesh.geometry.getAttribute('uv').array.set([0,1, 1,1, 1,0, 0,0]);
      //PD107/PD108: a pickup shadow's quad is static between floor changes, so it
      //is uploaded only when it changes and culled by its own exact bounds.
      mesh.frustumCulled = true; mesh.boundingSphere = new Sphere();
      return { mesh, update({ floorPosition, visible = true }) {
        const positions = floorPosition ? pickupShadowVertices(floorPosition, type) : null, array = mesh.geometry.getAttribute('position').array;
        if (positions && positions.every((value, i) => array[i] === Math.fround(value))) { mesh.visible = Boolean(visible); return; }
        writeVertices(mesh, positions, visible);
        if (positions) sphereOfQuad(positions, mesh.boundingSphere);
      } };
    },
    dispose() { for (const mesh of meshes) { mesh.geometry.dispose(); mesh.material.dispose(); } },
  };
}
