import { Vector3, Triangle, Box3, Ray, Plane, Matrix4, Quaternion } from 'three';
import { sampleTrackPosition, sampleTrackRotation } from '../object-motion.js';
import { nativeCameraSafe,nativeSphereQuery } from './native-camera-collision.js';
import { nativePlayerCollision } from './native-player-collision.js';
import { NativePolyhedronWorld } from './native-polyhedron-collision.js';
import {nativeSupportFromThree} from './player-support.js';
import {nativeProxyPlane} from '../proxy-collision-plane.js';
import {nativeProxyFloorHeight} from '../proxy-floor-query.js';
import {staticPolygonBox} from './static-polygon-box.js';
import {poseNativeProxyWorld} from '../proxy-world-pose.js';
import {hasNativeStaticMapFloor,nativeMapFloorHeight} from '../map-floor-query.js';

/** Native0x444990 XZ containment; the source plane supplies height so
 * triangulating a source quad does not change its height through rounding. */
export function nativeFloorHit(item, position, maximumY, minimumNormal = 1e-5) {
  const { triangle: t, normal: n, type = 0 } = item;
  if ((type & 0x4000) || !(n.y > Math.max(1e-5, minimumNormal) || ((type & 0x80) && n.y < -Math.max(1e-5, minimumNormal)))) return null;
  let distance,y;
  if(item.nativeProxyPlane){
    distance=item.planeDistance??-n.dot(t.a);
    y=nativeProxyFloorHeight(t,n,distance,position,maximumY);
    if(y===null)return null;
  }else if(item.nativeStaticMapFloor){
    distance=item.planeDistance;
    y=nativeMapFloorHeight(item.polygon,n,distance,position,maximumY);
    if(y===null)return null;
  }else{
    const edge = (a, b) => (b.x-a.x)*(position.z-a.z)-(b.z-a.z)*(position.x-a.x);
    const sides = [edge(t.a,t.b), edge(t.b,t.c), edge(t.c,t.a)];
    if (!sides.every(v=>v>=0) && !sides.every(v=>v<=0)) return null;
    distance = item.planeDistance ?? -n.dot(t.a);
    y = Math.fround(-(n.x*position.x+n.z*position.z+distance)/n.y);
    if (y > maximumY) return null;
  }
  const sign = n.y < 0 ? -1 : 1;
  return { y, normalY: n.y*sign, plane: [n.x*sign,n.y*sign,n.z*sign,distance*sign] };
}

const cellKey = (x, z) => x * 67108864 + z, FLOOR_CELL = 64, byBucketOrder = (a, b) => a.order - b.order;
/** PD110: the triangles of one mover. `box` holds every triangle at the captured
 * matrix (the transformed box of all local corners, with room for rounding). */
class MotionGroup {
  constructor() { this.items = []; this.localBox = new Box3(); this.box = new Box3(); this.matrix = new Matrix4(); this.captured = false; this.stale = false; this.moving = false; this.ownerBox = new Box3(); this.ownerBoxSet = false; this.ownerBoxStale = false; this.queryStamp = 0; this.queryHit = false; }
  add(item) {
    this.items.push(item); item.motionGroup = this;
    for (const point of item.local) this.localBox.expandByPoint(point);
    for (const point of item.localPolygon) this.localBox.expandByPoint(point);
  }
  setEnabled(enabled) { const items = this.items; for (let i = 0; i < items.length; i++) items[i].enabled = enabled; }
  capture(matrix) {
    if (this.captured && this.matrix.equals(matrix)) return;
    this.captured = true; this.matrix.copy(matrix); this.box.copy(this.localBox).applyMatrix4(matrix); this.box.expandByScalar(.001); this.stale = true;
  }
  materialize() {
    if (this.ownerBoxStale) { const items = this.items; for (let i = 0; i < items.length; i++) { items[i].ownerBox.copy(this.ownerBox); items[i].nativeOwnerBoxSet = true; } this.ownerBoxStale = false; }
    if (!this.stale) return;
    this.stale = false;
    const matrix = this.matrix, items = this.items;
    for (let n = 0; n < items.length; n++) {
      const item = items[n], t = item.triangle, polygon = item.polygon, localPolygon = item.localPolygon, local = item.local;
      t.a.copy(local[0]).applyMatrix4(matrix); t.b.copy(local[1]).applyMatrix4(matrix); t.c.copy(local[2]).applyMatrix4(matrix);
      t.getNormal(item.normal); item.box.setFromPoints(item.corners ??= [t.a, t.b, t.c]);
      for (let i = 0; i < polygon.length; i++) polygon[i].copy(localPolygon[i]).applyMatrix4(matrix);
      if (!this.moving) item.ownerBox.copy(item.localOwnerBox).applyMatrix4(matrix);
      if (item.sourcePlane) { const plane = item.sourcePlane.clone().applyMatrix4(matrix); item.normal.copy(plane.normal); item.planeDistance = plane.constant; }
      else item.planeDistance = -item.normal.dot(item.triangle.a);
    }
  }
}

/** PD088: a posed proxy's triangles, rebuilt every tick for every animated
 * proxy (109 in level.01), are only read by queries whose region overlaps the
 * owner box. The update captures the part's values (positions copied, since the
 * producer mutates them in place) and sets the owner box; `items` rebuilds the
 * triangles from that capture on first read. Storage is reused; every value is
 * written exactly as an immediate rebuild would write it. */
class DynamicBucket {
  constructor(count) { this.count = count; this.box = new Box3(); this.storage = []; this.pending = null; this.state = null; this.enabled = true; this.part = null; }
  get items() { this.boxes(); for (let i = 0; i < this.count; i++) this.finishItem(i); return this.storage; }
  capture(part) {
    const state = this.state ??= {}, pending = part.pendingPose;
    //PD092: a deferred proxy pose is captured, not computed; materialize poses it.
    state.pendingPose = pending ?? null;
    if (!pending) {
      const source = part.positions;
      state.positions = ArrayBuffer.isView(source) && state.positions?.constructor === source.constructor && state.positions.length === source.length
        ? (state.positions.set(source), state.positions) : source.slice();
    }
    state.indices = part.indices; state.polygons = part.polygons; state.faceIndices = part.faceIndices; state.types = part.types;
    state.supportParts = part.supportParts; state.damage = part.damage; state.name = part.name; state.kind = part.kind;
    state.id = part.sourceOffset; state.nativeProxyPlane = part.nativeProxyPlane; state.ownerBounds = !!(part.queryBounds ?? part.bounds);
    this.pending = state;
  }
  materialize() { void this.items; }
  /** PD117: corners and boxes of every triangle; `finishItem` adds the rest of a
   * triangle when something reads it. Every value is what one pass would write. */
  boxes() {
    const state = this.pending; if (!state) return this.storage; this.pending = null; this.generation = (this.generation || 0) + 1;
    if (state.pendingPose) {
      const pose = state.pendingPose; state.pendingPose = null;
      if (!(state.posed instanceof Float32Array) || state.posed.length !== pose.data.mesh.sourcePositions.length) state.posed = new Float32Array(pose.data.mesh.sourcePositions.length);
      poseNativeProxyWorld(pose.data, pose.source, pose.target, pose.selection, pose.ownerMatrix, state.posed);
      state.positions = state.posed;
    }
    this.finishing = state;
    const { positions, indices } = state, items = this.storage;
    while (items.length < this.count) { const triangle = new Triangle(); items.push({ triangle, corners: [triangle.a, triangle.b, triangle.c], normal: new Vector3(), box: new Box3(), polygon: [], finished: 0 }); }
    if (!state.ownerBounds) this.box.makeEmpty();
    //PD135: fromArray and Box3.setFromPoints, written out.
    const ownerBounds = state.ownerBounds;
    for (let i = 0, n = 0; i < this.count; i++) {
      const item = items[i], { a, b, c } = item.triangle, box = item.box, { min, max } = box;
      let at = indices[n++] * 3; const ax = positions[at], ay = positions[at + 1], az = positions[at + 2];
      at = indices[n++] * 3; const bx = positions[at], by = positions[at + 1], bz = positions[at + 2];
      at = indices[n++] * 3; const cx = positions[at], cy = positions[at + 1], cz = positions[at + 2];
      a.x = ax; a.y = ay; a.z = az; b.x = bx; b.y = by; b.z = bz; c.x = cx; c.y = cy; c.z = cz;
      min.x = ax < bx ? (ax < cx ? ax : cx) : (bx < cx ? bx : cx); max.x = ax > bx ? (ax > cx ? ax : cx) : (bx > cx ? bx : cx);
      min.y = ay < by ? (ay < cy ? ay : cy) : (by < cy ? by : cy); max.y = ay > by ? (ay > cy ? ay : cy) : (by > cy ? by : cy);
      min.z = az < bz ? (az < cz ? az : cz) : (bz < cz ? bz : cz); max.z = az > bz ? (az > cz ? az : cz) : (bz > cz ? bz : cz);
      if (!ownerBounds) this.box.union(box);
    }
    return items;
  }
  finishItem(i) {
    const item = this.storage[i]; if (item.finished === this.generation) return item;
    item.finished = this.generation;
    const state = this.finishing, { positions, indices, polygons, faceIndices, types, supportParts, id } = state, vertices = item.corners;
    //Buckets are reused when a producer changes kind/flags. Clear eligibility
    //on every update so a vehicle or unmarked part cannot inherit it.
    item.nativeProxyPlane=state.nativeProxyPlane===true;
    if(state.nativeProxyPlane){
      const plane=nativeProxyPlane(vertices[0],vertices[1],vertices[2]);
      item.normal.set(plane[0],plane[1],plane[2]);item.planeDistance=plane[3];
    }else{
      item.triangle.getNormal(item.normal);
      item.planeDistance=-item.normal.dot(item.triangle.a);
    }
    const source = polygons?.[faceIndices?.[i]], count = source ? source.length : 3, polygon = item.polygon;
    if (polygon.length !== count) { polygon.length = count; for (let k = 0; k < count; k++) polygon[k] ??= new Vector3(); }
    for (let k = 0; k < count; k++) polygon[k].fromArray(positions, (source ? source[k] : indices[i * 3 + k]) * 3);
    item.ownerBox = this.box;
    item.type = types?.[i]; item.damage = state.damage || 0; item.name = state.name; item.sourceOffset = id;
    item.faceIndex = faceIndices?.[i] ?? i; item.kind = state.kind || 'proxy';
    item.supportPart=supportParts?.[i]??-1;
    // Degenerate triangles can become valid after an animation key change.
    item.enabled = item.normal.lengthSq() >= .9;
    return item;
  }
}

/** Original collision geometry, source floor planes and the recovered ordinary
 * player/camera narrowphase. The spatial grid is a browser broadphase; moving
 * contact/carry, callback side effects and edge grabs need wider native traces. */
export class TriangleWorld {
  constructor(parts, cellSize = 256, { objectStates } = {}) {
    this.cellSize = cellSize; this.cells = new Map(); this.large = []; this.triangles = []; this.dynamic = []; this.motions = new Map(); this.motionGroups = new Map();
    this.queryStamp = 0; this.triangleStamps = null; this.bucketIndexFor = -1;
    // Posed models have world-space vertices and their own broadphase bounds.
    // They must never be inserted into the immutable map grid.
    this.dynamicParts = new Map();
    this.objectStates = objectStates;
    //004ad250 caches each mover's obj+4 box per track frame (local vertices).
    this.movingVertices = new Map(); this.movingOwnerBoxes = new Map();
    for (const part of parts) if (part.motionId !== undefined && part.kind !== 'pushable') {
      if (!this.movingVertices.has(part.motionId)) this.movingVertices.set(part.motionId, []);
      this.movingVertices.get(part.motionId).push(part.positions);
    }
    this.polyhedra = new NativePolyhedronWorld(parts); this.floorCells = null;
    for (const part of parts) {
      const ownerBox = part.bounds ? new Box3(new Vector3(...part.bounds.min), new Vector3(...part.bounds.max)) : new Box3().setFromArray(part.positions);
      for (let i = 0; i < part.indices.length; i += 3) {
        const v = part.indices.slice(i, i + 3).map(index => new Vector3().fromArray(part.positions, index * 3));
        const triangle = new Triangle(...v), normal = triangle.getNormal(new Vector3());
        if (normal.lengthSq() < 0.9) continue;
        const motionId = part.motionId ?? (part.kind === 'pushable' ? part.sourceOffset : undefined);
        const box = new Box3().setFromPoints(v), item = { triangle, normal, box, type: part.types?.[i / 3], damage: part.damage || 0, name: part.name, motionId, sourceOffset: part.sourceOffset };
        const polygon = part.polygons?.[part.faceIndices?.[i / 3]];
        item.faceIndex = part.faceIndices?.[i / 3] ?? i / 3; item.kind = part.kind;
        item.polygon = polygon ? polygon.map(index => new Vector3().fromArray(part.positions, index * 3)) : v.map(p => p.clone());
        item.ownerBox = ownerBox.clone();
        const plane = part.planes?.[i / 3];
        if (plane) { item.sourcePlane = new Plane(new Vector3(...plane.slice(0,3)), plane[3]); normal.copy(item.sourcePlane.normal); item.planeDistance = plane[3]; }
        item.nativeStaticMapFloor=hasNativeStaticMapFloor(part,i/3);
        if (motionId !== undefined) { item.local = v.map(p => p.clone()); item.localPolygon = item.polygon.map(p => p.clone()); item.localOwnerBox = ownerBox.clone(); this.dynamic.push(item); this.motionGroup(motionId).add(item); continue; }
        if(item.nativeStaticMapFloor)item.nativeStaticFloorOrder=this.triangles.length;
        const index = this.triangles.push(item) - 1;
        const loX = Math.floor(box.min.x / cellSize), hiX = Math.floor(box.max.x / cellSize);
        const loZ = Math.floor(box.min.z / cellSize), hiZ = Math.floor(box.max.z / cellSize);
        if ((hiX - loX + 1) * (hiZ - loZ + 1) > 500) { this.large.push(index); continue; }
        for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) {
          const key = cellKey(x, z); if (!this.cells.has(key)) this.cells.set(key, []); this.cells.get(key).push(index);
        }
      }
    }
  }
  /** Replace the set of posed world-space model parts, retaining allocations. */
  setDynamicParts(parts) {
    const ids = new Set();
    for (const part of parts) { ids.add(part.sourceOffset); this.updateDynamicPart(part); }
    for (const id of this.dynamicParts.keys()) if (!ids.has(id)) { this.dynamicParts.delete(id); this.bucketIndexFor = -1; }
  }
  updateDynamicPart(part, { enabled = true } = {}) {
    const id = part.sourceOffset;
    if (id === undefined) throw new Error('Dynamic collision part requires sourceOffset');
    let bucket = this.dynamicParts.get(id);
    if (!bucket || bucket.count * 3 !== part.indices.length) {
      bucket = new DynamicBucket(part.indices.length / 3);
      this.dynamicParts.set(id, bucket); this.bucketIndexFor = -1;
    }
    bucket.enabled = enabled; bucket.part = part;
    bucket.capture(part);
    const ownerBounds=part.queryBounds??part.bounds;
    if (ownerBounds) { bucket.box.min.fromArray(ownerBounds.min); bucket.box.max.fromArray(ownerBounds.max); }
    else bucket.materialize();
    return bucket;
  }
  /**004ad250/004a7cf0: the AABB of the mover's vertices at a track frame's
   * endpoint pose (quarter 0), stored as floor(min)/ceil(max) integers. */
  nativeMovingOwnerBox(motionId, motion) {
    const key = `${motionId}:${motion.track}:${motion.frame}`;
    let box = this.movingOwnerBoxes.get(key);
    if (!box) {
      const track = motion.tracks[motion.track], matrix = new Matrix4().compose(new Vector3(...sampleTrackPosition(track, motion.frame, 0)), new Quaternion(...sampleTrackRotation(track, motion.frame)), new Vector3(1, 1, 1));
      box = new Box3(); const point = new Vector3();
      for (const positions of this.movingVertices.get(motionId)) for (let i = 0; i < positions.length; i += 3) box.expandByPoint(point.fromArray(positions, i).applyMatrix4(matrix));
      box.min.set(Math.floor(box.min.x), Math.floor(box.min.y), Math.floor(box.min.z)); box.max.set(Math.ceil(box.max.x), Math.ceil(box.max.y), Math.ceil(box.max.z));
      this.movingOwnerBoxes.set(key, box);
    }
    return box;
  }
  /** PD124: the proxies a query's 256-unit cells can reach, in `dynamicParts` order.
   * Those without an all-frames box (vehicles, fallbacks) are always listed. */
  bucketsNear(loX, hiX, loZ, hiZ, stamp) {
    if (this.bucketIndexFor !== this.dynamicParts.size) this.buildBucketIndex();
    const single = loX === hiX && loZ === hiZ, c = this.bucketCells;
    if (single) return c.get(cellKey(loX, loZ)) ?? this.bucketAlways;
    const out = this.bucketScratch; out.length = 0;
    for (let i = 0; i < this.bucketAlways.length; i++) { const bucket = this.bucketAlways[i]; bucket.queryStamp = stamp; out.push(bucket); }
    for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) { const list = c.get(cellKey(x, z)); if (list) for (let i = 0; i < list.length; i++) { const bucket = list[i]; if (bucket.queryStamp !== stamp) { bucket.queryStamp = stamp; out.push(bucket); } } }
    return out.sort(byBucketOrder);
  }
  buildBucketIndex() {
    const size = this.cellSize, cells = this.bucketCells = new Map(), always = this.bucketAlways = []; this.bucketScratch ??= [];
    let order = 0; const placed = [];
    for (const bucket of this.dynamicParts.values()) { bucket.order = order++; if (bucket.maxBox) placed.push(bucket); else always.push(bucket); }
    for (const bucket of placed) {
      const { min, max } = bucket.maxBox, loX = Math.floor(min.x / size), hiX = Math.floor(max.x / size), loZ = Math.floor(min.z / size), hiZ = Math.floor(max.z / size);
      for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) { const key = cellKey(x, z); let list = cells.get(key); if (!list) cells.set(key, list = [...always]); list.push(bucket); }
    }
    for (const list of cells.values()) list.sort(byBucketOrder);
    this.bucketIndexFor = this.dynamicParts.size;
  }
  /** PD122: static triangles by the 64-unit cells their source polygon's box (with
   * floorAt's rounding room) touches, ascending, as the 256-unit grid holds them. */
  buildFloorCells() {
    const cells = this.floorCells = new Map(), size = FLOOR_CELL;
    for (let index = 0; index < this.triangles.length; index++) {
      const box = staticPolygonBox(this.triangles[index]);
      const loX = Math.floor((box.min.x - 2) / size), hiX = Math.floor((box.max.x + 2) / size), loZ = Math.floor((box.min.z - 2) / size), hiZ = Math.floor((box.max.z + 2) / size);
      if ((hiX - loX + 1) * (hiZ - loZ + 1) > 4096) { (this.floorWide ??= []).push(index); continue; }
      for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) { const key = cellKey(x, z); let list = cells.get(key); if (!list) cells.set(key, list = []); list.push(index); }
    }
    return cells;
  }
  /** Bring every mover's triangles up to date, for readers of `dynamic` itself. */
  syncMotions() { for (const group of this.motionGroups.values()) group.materialize(); }
  motionGroup(motionId) {
    let group = this.motionGroups.get(motionId);
    if (!group) this.motionGroups.set(motionId, group = new MotionGroup());
    return group;
  }
  /** PD110: enabling and the owner-box selection stay per tick; a mover's triangles
   * follow from the captured matrix when a query first overlaps its box. */
  setMotionTransforms(records, difficulty = 2, tick) {
    this.motions = records;
    for (const [motionId, group] of this.motionGroups) {
      const record = records.get(motionId), enabled = !!record && Boolean(record.flags & difficulty);
      group.setEnabled(enabled);
      if (!enabled) continue;
      //4aab00 -> 4aa890 refreshes a mover's obj+4 only on quarter0 with the cached
      //frame box and holds it through quarters1-3. Pushables recompute (4acfd0).
      group.moving = Boolean(record.motion?.tracks && this.movingVertices.has(motionId));
      if (group.moving && (tick === undefined || !(tick & 3) || !group.ownerBoxSet)) {
        group.ownerBox.copy(this.nativeMovingOwnerBox(motionId, record.motion)); group.ownerBoxSet = true; group.ownerBoxStale = true;
      }
      group.capture(record.matrix);
    }
  }
  admit(item, result, ignoreOwner, mask) {
    if (ignoreOwner !== undefined && item.sourceOffset === ignoreOwner) return;
    const states = this.objectStates;
    if (states && item.sourceOffset !== undefined) { const state = states.get(item.sourceOffset); if (!state || (state.runtimeFlags & mask)) return; }
    result.push(item);
  }
  considerStatic(list, stamps, stamp, low, high, acceptStatic, result, ignoreOwner, mask) {
    const triangles = this.triangles;
    for (let i = 0; i < list.length; i++) {
      const index = list[i]; if (stamps[index] === stamp) continue;
      stamps[index] = stamp; const item = triangles[index];
      if (low) { const { min, max } = item.polygonBox ?? staticPolygonBox(item); if (max.x < low[0] || min.x > high[0] || max.y < low[1] || min.y > high[1] || max.z < low[2] || min.z > high[2]) continue; }
      if (!acceptStatic || acceptStatic(item)) this.admit(item, result, ignoreOwner, mask);
    }
  }
  /** PD109/PD117: `acceptStatic` and `acceptOwner` drop a static triangle or a whole
   * proxy that the caller would reject anyway, before any further work. Result order is unchanged: large triangles,
   * grid cells in insertion order, then movers and proxies, each once. */
  nearby(position, radius = 26, { objectMask = 1, ignoreOwner, acceptStatic, staticBounds, acceptOwner, floorPoint = false } = {}) {
    const c = this.cellSize, triangles = this.triangles, stamp = ++this.queryStamp, result = [];
    const stamps = this.triangleStamps?.length === triangles.length ? this.triangleStamps : (this.triangleStamps = new Uint32Array(triangles.length));
    const mask = objectMask | 0x60;
    //PD143/PD154: `staticBounds` is the polygon-box test as plain numbers; no per-call closures below.
    const low = staticBounds?.low, high = staticBounds?.high;
    const minX = position.x - radius, maxX = position.x + radius, minZ = position.z - radius, maxZ = position.z + radius;
    const loX = Math.floor(minX / c), hiX = Math.floor(maxX / c), loZ = Math.floor(minZ / c), hiZ = Math.floor(maxZ / c);
    if (floorPoint && !this.large.length && !this.floorWide) {
      //PD122: the triangles a point's floor query can accept, in the same order. The
      //256-unit grid's own rule still decides: the triangle's box must touch the cell.
      const list = (this.floorCells ?? this.buildFloorCells()).get(cellKey(Math.floor(position.x / FLOOR_CELL), Math.floor(position.z / FLOOR_CELL)));
      if (list) for (let i = 0; i < list.length; i++) {
        const item = triangles[list[i]], box = item.box;
        if (Math.floor(box.min.x / c) > loX || loX > Math.floor(box.max.x / c) || Math.floor(box.min.z / c) > loZ || loZ > Math.floor(box.max.z / c)) continue;
        const polygon = item.polygonBox; if (position.x < polygon.min.x - 2 || position.x > polygon.max.x + 2 || position.z < polygon.min.z - 2 || position.z > polygon.max.z + 2) continue;
        this.admit(item, result, ignoreOwner, mask);
      }
    } else if (low && !this.large.length && !this.floorWide) {
      //PD144: the finer grid over the query's box, for callers that sort or only test
      //for any hit. The 256-unit grid's rule still decides which triangles are candidates.
      const cells = this.floorCells ?? this.buildFloorCells();
      const fx0 = Math.floor(low[0] / FLOOR_CELL), fx1 = Math.floor(high[0] / FLOOR_CELL), fz0 = Math.floor(low[2] / FLOOR_CELL), fz1 = Math.floor(high[2] / FLOOR_CELL);
      for (let x = fx0; x <= fx1; x++) for (let z = fz0; z <= fz1; z++) {
        const list = cells.get(cellKey(x, z)); if (!list) continue;
        for (let i = 0; i < list.length; i++) {
          const index = list[i]; if (stamps[index] === stamp) continue;
          stamps[index] = stamp; const item = triangles[index], { min, max } = item.polygonBox;
          if (max.x < low[0] || min.x > high[0] || max.y < low[1] || min.y > high[1] || max.z < low[2] || min.z > high[2]) continue;
          const box = item.box;
          if (Math.floor(box.max.x / c) < loX || Math.floor(box.min.x / c) > hiX || Math.floor(box.max.z / c) < loZ || Math.floor(box.min.z / c) > hiZ) continue;
          this.admit(item, result, ignoreOwner, mask);
        }
      }
    } else {
      this.considerStatic(this.large, stamps, stamp, low, high, acceptStatic, result, ignoreOwner, mask);
      for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) { const list = this.cells.get(cellKey(x, z)); if (list) this.considerStatic(list, stamps, stamp, low, high, acceptStatic, result, ignoreOwner, mask); }
    }
    //PD124: a mover's triangles are tested only when its group's box is hit.
    let groupHit = false;
    for (const group of this.motionGroups.values()) {
      const box = group.box; group.queryHit = group.captured && box.min.x <= maxX && box.max.x >= minX && box.min.z <= maxZ && box.max.z >= minZ;
      if (group.queryHit) { groupHit = true; group.materialize(); }
    }
    if (groupHit) {
      const dynamic = this.dynamic;
      for (let i = 0; i < dynamic.length; i++) {
        const item = dynamic[i]; if (!item.enabled || !item.motionGroup.queryHit) continue;
        const box = item.box; if (box.min.x <= maxX && box.max.x >= minX && box.min.z <= maxZ && box.max.z >= minZ) this.admit(item, result, ignoreOwner, mask);
      }
    }
    const buckets = this.bucketsNear(loX, hiX, loZ, hiZ, stamp);
    for (let n = 0; n < buckets.length; n++) {
      const bucket = buckets[n];
      if (!bucket.enabled) continue;
      //PD116: every owner box this proxy can have lies inside `maxBox`.
      const reach = bucket.maxBox; if (reach && !(reach.min.x <= maxX && reach.max.x >= minX && reach.min.z <= maxZ && reach.max.z >= minZ)) continue;
      bucket.sync?.();
      const owner = bucket.box; if (!(owner.min.x <= maxX && owner.max.x >= minX && owner.min.z <= maxZ && owner.max.z >= minZ)) continue;
      if (acceptOwner && !acceptOwner(owner)) continue;
      const items = bucket.boxes();
      for (let i = 0; i < bucket.count; i++) { const box = items[i].box; if (box.min.x <= maxX && box.max.x >= minX && box.min.z <= maxZ && box.max.z >= minZ) { const item = bucket.finishItem(i); if (item.enabled) this.admit(item, result, ignoreOwner, mask); } }
    }
    return result;
  }
  sphereQuery(position,radius,options={}) { return nativeSphereQuery(this,position,radius,options); }
  sphereBlocked(position,radius,options={}) { return this.sphereQuery(position,radius,{...options,limit:1}).length!==0; }
  /** Original 00424840 mesh overlap in static/moving/pushable owner order. */
  pushableBlocked(record) {
    return this.polyhedra.query(record,this)!==null;
  }
  traceRay(from, to) {
    const start = new Vector3(from.x, from.y, from.z), end = new Vector3(to.x, to.y, to.z);
    const direction = end.clone().sub(start), length = direction.length(); if (!length) return true;
    const ray = new Ray(start, direction.divideScalar(length)), point = new Vector3(), midpoint = start.clone().add(end).multiplyScalar(.5);
    return !this.nearby(midpoint, length / 2).some(item => {
      const hit = ray.intersectTriangle(item.triangle.a, item.triangle.b, item.triangle.c, false, point);
      return hit && hit.distanceToSquared(start) < length * length;
    });
  }
  floorAt(position, { above = 100, below = Infinity, minimumNormal = 1e-5, objectMask = 1, ignoreOwner } = {}) {
    let result = null, selectedItem = null;
    //00444d82/85 adds float arguments and stores the caller limit as float32.
    const maximumY=Math.fround(Math.fround(position.y)+Math.fround(above));
    //PD109: containment fails well outside the source polygon, whatever the rounding.
    const margin = [position.x - 2, -Infinity, position.z - 2], reach = [position.x + 2, Infinity, position.z + 2];
    for (const item of this.nearby(position, 0, { objectMask, ignoreOwner, staticBounds: { low: margin, high: reach }, floorPoint: true })) {
      const hit = nativeFloorHit(item, position, maximumY, minimumNormal);
      //The large-triangle list precedes grid entries. Native static floor
      //ties retain source order without changing shared broadphase ordering.
      const earlierStaticTie=hit&&result&&hit.y===result.y&&item.nativeStaticMapFloor&&selectedItem.nativeStaticMapFloor&&item.nativeStaticFloorOrder<selectedItem.nativeStaticFloorOrder;
      if (!hit || hit.y < position.y - below || (result && hit.y <= result.y&&!earlierStaticTie)) continue;
      selectedItem=item;
      const support=(item.motionId!==undefined||item.kind==='proxy')?{owner:item.sourceOffset,part:item.supportPart??-1,face:item.faceIndex}:null;
      result = { ...hit, object: item.sourceOffset, category:['moving','proxy'].includes(item.kind)?1:0, motion: item.motionId, support, surfaceFlags: item.type || 0, objectDamage: item.damage, ownerFlags: this.objectStates?.get(item.sourceOffset)?.flags || 0, normal: { x: hit.plane[0], y: hit.plane[1], z: hit.plane[2] } };
    }
    return result;
  }
  supportPose({owner,part,face}){
    //4671c0 follows its retained face before this tick's floor admission.
    //Runtime owner masks only affect the later floor query, not this carry.
    const bucket=this.dynamicParts.get(owner);
    if(bucket){
      bucket.sync?.();
      if(!bucket.enabled)return null;
      const item=bucket.items.find(item=>item.faceIndex===face);if(!item?.enabled)return null;
      const matrix=bucket.part.supportMatrix?.(part);return matrix?{matrix,normalY:item.normal.y}:null;
    }
    const item=this.dynamic.find(item=>item.sourceOffset===owner&&item.faceIndex===face&&item.enabled);
    item?.motionGroup.materialize();
    const record=item&&this.motions.get(item.motionId);return record?{matrix:nativeSupportFromThree(record.matrix),normalY:item.normal.y}:null;
  }
  cameraSafe(candidate, target, radius = 28, heroOrigin) {
    return nativeCameraSafe(this, candidate, target, { radius, heroOrigin });
  }
  move(from, desired, player, context = {}) {
    const p = new Vector3(desired.x, desired.y, desired.z);
    const floorOrigin = new Vector3().copy(context.preGravityPosition || desired);
    const surface = player?.grounded && this.motions.get(player.groundMotion);
    if (surface&&!player?.support?.managed) {
      const origin = new Vector3(from.x, from.y, from.z);
      const moved = origin.clone().applyMatrix4(surface.previousMatrix.clone().invert()).applyMatrix4(surface.matrix).sub(origin);
      //004671c0 rejects carry beyond MovingObjMaxDelta without detaching the
      //support. Ordinary floor/contact resolution still runs on the old pose.
      if (moved.length() <= (player.config?.MovingObjMaxDelta ?? 100)) {
        p.add(moved); floorOrigin.add(moved);
      }
    }
    let floorHeight = -Infinity, groundNormalY = 0, groundMotion, groundObject, surfaceFlags = 0, objectDamage = 0;
    // 0045f4b0 queries BEFORE gravity with a +50 limit and caller mask9.
    // Contact classification (+10) and exact floor snap (+1) are separate.
    //45f5f1/45f62e and 46ad46/46ae4d exclude the damaging animated owner (565a2c)
    //through runtime bit8 around the floor query and the body solver only.
    const damageOwner = player?.damageOwner, excludeOwner = on => { if (damageOwner) damageOwner.runtimeFlags = on ? damageOwner.runtimeFlags | 8 : damageOwner.runtimeFlags & ~8; };
    excludeOwner(true);
    const floor = context.noGravity ? null : this.floorAt(floorOrigin, { above: 50, objectMask: 9 });
    excludeOwner(false);
    if (floor) { floorHeight = floor.y; groundNormalY = floor.normalY; groundMotion = floor.motion; groundObject = floor.object; surfaceFlags = floor.surfaceFlags; objectDamage = floor.objectDamage; }
    const grounded = Number.isFinite(floorHeight) && floorOrigin.y <= floorHeight + 10;
    if(player?.support?.managed){
      if(context.noGravity)player.support.changed=false;
      else player.support.select(grounded?floor:null);
    }
    if (Number.isFinite(floorHeight) && (floorOrigin.y <= floorHeight + 1 || p.y <= floorHeight)) p.y = floorHeight;
    if (player) { player.groundNormalY = groundNormalY; player.groundMotion = grounded ? groundMotion : undefined; player.groundObject = grounded ? groundObject : undefined; }
    const floorState={floorHeight,floorQueryFound:!!floor,normal:floor?.normal,plane:floor?.plane,surfaceFlags,objectDamage,grounded,
      groundObject:grounded?groundObject:undefined,groundCategory:grounded?(floor?.category??0):0,
      floorProbePosition:floorOrigin,preGravityPosition:floorOrigin};
    //The optional admission phase can attach a ride and redo the floor tail
    //on its copied pose. Water and vehicle displacement follow in afterFloor.
    context.beforeFloorTail?.(p,floorState);
    context.afterFloor?.(p,floorState);
    const bodyCollisionRan=!(context.noCollision || player?.health<=0 || player?.vehicles?.active);
    //46ad06 pushes out of enemy cylinders under the body-sweep gates.
    if(bodyCollisionRan)context.beforeBody?.(p);
    //469ed0 reads 578d24 during the body callbacks: the pre-solver position.
    const bodyStart = {x:p.x,y:p.y,z:p.z};
    if(bodyCollisionRan)excludeOwner(true);
    const collision = !bodyCollisionRan ? {position:{x:p.x,y:p.y,z:p.z},contacts:[],success:true,ceiling:false} : nativePlayerCollision(this, p, from);
    if(bodyCollisionRan)excludeOwner(false);
    return { position: collision.position, bodyStart, floorHeight, floorQueryFound:!!floor, grounded, ceiling: collision.ceiling, groundNormalY, groundObject,
      groundNormal:floor?.normal, floorPlane:context.noGravity?[0,0,0,0]:floor?floor.plane:[0,1,0,65536], surfaceFlags, objectDamage, contacts: collision.contacts, collisionSucceeded: collision.success, bodyCollisionRan, floorProbePosition: floorOrigin,
      floorTailResolved:floorState.floorTailResolved,floorTailHeight:floorState.floorTailHeight,floorTailStartY:floorState.floorTailStartY };
  }
}
