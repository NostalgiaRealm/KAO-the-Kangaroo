import { Vector3, Triangle, Box3, Ray, Plane } from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/node_modules/three/build/three.module.js';
import { nativeCameraSafe,nativeSphereQuery } from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/game/native-camera-collision.js';
import { nativePlayerCollision } from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/game/native-player-collision.js';
import { NativePolyhedronWorld } from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/game/native-polyhedron-collision.js';
import {nativeSupportFromThree} from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/game/player-support.js';
import {nativeProxyPlane} from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/proxy-collision-plane.js';
import {nativeProxyFloorHeight} from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/proxy-floor-query.js';
import {hasNativeStaticMapFloor,nativeMapFloorHeight} from 'file:///home/rick/Documents/Rebuilds/KAO%20the%20Kangaroo/src/map-floor-query.js';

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

/** Original collision geometry, source floor planes and the recovered ordinary
 * player/camera narrowphase. The spatial grid is a browser broadphase; moving
 * contact/carry, callback side effects and edge grabs need wider native traces. */
export class TriangleWorld {
  constructor(parts, cellSize = 256, { objectStates } = {}) {
    this.cellSize = cellSize; this.cells = new Map(); this.large = []; this.triangles = []; this.dynamic = []; this.motions = new Map();
    // Posed models have world-space vertices and their own broadphase bounds.
    // They must never be inserted into the immutable map grid.
    this.dynamicParts = new Map();
    this.objectStates = objectStates;
    this.polyhedra = new NativePolyhedronWorld(parts);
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
        if (motionId !== undefined) { item.local = v.map(p => p.clone()); item.localPolygon = item.polygon.map(p => p.clone()); item.localOwnerBox = ownerBox.clone(); this.dynamic.push(item); continue; }
        if(item.nativeStaticMapFloor)item.nativeStaticFloorOrder=this.triangles.length;
        const index = this.triangles.push(item) - 1;
        const loX = Math.floor(box.min.x / cellSize), hiX = Math.floor(box.max.x / cellSize);
        const loZ = Math.floor(box.min.z / cellSize), hiZ = Math.floor(box.max.z / cellSize);
        if ((hiX - loX + 1) * (hiZ - loZ + 1) > 500) { this.large.push(index); continue; }
        for (let x = loX; x <= hiX; x++) for (let z = loZ; z <= hiZ; z++) {
          const key = `${x},${z}`; if (!this.cells.has(key)) this.cells.set(key, []); this.cells.get(key).push(index);
        }
      }
    }
  }
  /** Replace the set of posed world-space model parts, retaining allocations. */
  setDynamicParts(parts) {
    const ids = new Set();
    for (const part of parts) { ids.add(part.sourceOffset); this.updateDynamicPart(part); }
    for (const id of this.dynamicParts.keys()) if (!ids.has(id)) this.dynamicParts.delete(id);
  }
  updateDynamicPart(part, { enabled = true } = {}) {
    const id = part.sourceOffset;
    if (id === undefined) throw new Error('Dynamic collision part requires sourceOffset');
    let bucket = this.dynamicParts.get(id);
    if (!bucket || bucket.items.length * 3 !== part.indices.length) {
      bucket = { box: new Box3(), items: [] };
      for (let i = 0; i < part.indices.length; i += 3) bucket.items.push({ triangle: new Triangle(), normal: new Vector3(), box: new Box3() });
      this.dynamicParts.set(id, bucket);
    }
    bucket.enabled = enabled; bucket.box.makeEmpty(); bucket.part = part;
    for (let i = 0; i < bucket.items.length; i++) {
      const item = bucket.items[i], vertices = [item.triangle.a, item.triangle.b, item.triangle.c];
      //Buckets are reused when a producer changes kind/flags. Clear eligibility
      //on every update so a vehicle or unmarked part cannot inherit it.
      item.nativeProxyPlane=part.nativeProxyPlane===true;
      for (let j = 0; j < 3; j++) vertices[j].fromArray(part.positions, part.indices[i * 3 + j] * 3);
      if(part.nativeProxyPlane){
        const plane=nativeProxyPlane(...vertices);
        item.normal.set(plane[0],plane[1],plane[2]);item.planeDistance=plane[3];
      }else{
        item.triangle.getNormal(item.normal);
        item.planeDistance=-item.normal.dot(item.triangle.a);
      }
      item.box.setFromPoints(vertices); bucket.box.union(item.box);
      item.polygon = (part.polygons?.[part.faceIndices?.[i]] || part.indices.slice(i*3,i*3+3)).map(index => new Vector3().fromArray(part.positions, index*3));
      item.ownerBox = bucket.box;
      item.type = part.types?.[i]; item.damage = part.damage || 0; item.name = part.name; item.sourceOffset = id;
      item.faceIndex = part.faceIndices?.[i] ?? i; item.kind = part.kind || 'proxy';
      item.supportPart=part.supportParts?.[i]??-1;
      // Degenerate triangles can become valid after an animation key change.
      item.enabled = item.normal.lengthSq() >= .9;
    }
    const ownerBounds=part.queryBounds??part.bounds;
    if (ownerBounds) bucket.box.set(new Vector3(...ownerBounds.min), new Vector3(...ownerBounds.max));
    return bucket;
  }
  setMotionTransforms(records, difficulty = 2) {
    this.motions = records;
    for (const item of this.dynamic) {
      const record = records.get(item.motionId);
      item.enabled = !!record && Boolean(record.flags & difficulty);
      if (!item.enabled) continue;
      const vertices = [item.triangle.a, item.triangle.b, item.triangle.c];
      for (let i = 0; i < 3; i++) vertices[i].copy(item.local[i]).applyMatrix4(record.matrix);
      item.triangle.getNormal(item.normal); item.box.setFromPoints(vertices);
      item.polygon.forEach((p,i) => p.copy(item.localPolygon[i]).applyMatrix4(record.matrix));
      item.ownerBox.copy(item.localOwnerBox).applyMatrix4(record.matrix);
      if (item.sourcePlane) { const plane = item.sourcePlane.clone().applyMatrix4(record.matrix); item.normal.copy(plane.normal); item.planeDistance = plane.constant; }
      else item.planeDistance = -item.normal.dot(item.triangle.a);
    }
  }
  nearby(position, radius = 26, { objectMask = 1, ignoreOwner } = {}) {
    const indices = new Set(this.large), c = this.cellSize;
    for (let x = Math.floor((position.x - radius) / c); x <= Math.floor((position.x + radius) / c); x++)
      for (let z = Math.floor((position.z - radius) / c); z <= Math.floor((position.z + radius) / c); z++)
        for (const i of this.cells.get(`${x},${z}`) || []) indices.add(i);
    const overlaps = box => box.min.x <= position.x + radius && box.max.x >= position.x - radius && box.min.z <= position.z + radius && box.max.z >= position.z - radius;
    const dynamic = this.dynamic.filter(t => t.enabled && overlaps(t.box));
    for (const bucket of this.dynamicParts.values()) if (bucket.enabled && overlaps(bucket.box))
      for (const item of bucket.items) if (item.enabled && overlaps(item.box)) dynamic.push(item);
    return [...indices].map(i => this.triangles[i]).concat(dynamic).filter(t => {
      if (ignoreOwner !== undefined && t.sourceOffset === ignoreOwner) return false;
      if (!this.objectStates || t.sourceOffset === undefined) return true;
      const state = this.objectStates.get(t.sourceOffset);
      return state && !(state.runtimeFlags & (objectMask | 0x60));
    });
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
    for (const item of this.nearby(position, 0, { objectMask, ignoreOwner })) {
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
      if(!bucket.enabled)return null;
      const item=bucket.items.find(item=>item.faceIndex===face);if(!item?.enabled)return null;
      const matrix=bucket.part.supportMatrix?.(part);return matrix?{matrix,normalY:item.normal.y}:null;
    }
    const item=this.dynamic.find(item=>item.sourceOffset===owner&&item.faceIndex===face&&item.enabled);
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
    const floor = context.noGravity ? null : this.floorAt(floorOrigin, { above: 50, objectMask: 9 });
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
    const collision = !bodyCollisionRan ? {position:{x:p.x,y:p.y,z:p.z},contacts:[],success:true,ceiling:false} : nativePlayerCollision(this, p, from);
    return { position: collision.position, floorHeight, floorQueryFound:!!floor, grounded, ceiling: collision.ceiling, groundNormalY, groundObject,
      groundNormal:floor?.normal, floorPlane:floor?.plane, surfaceFlags, objectDamage, contacts: collision.contacts, collisionSucceeded: collision.success, bodyCollisionRan, floorProbePosition: floorOrigin,
      floorTailResolved:floorState.floorTailResolved,floorTailHeight:floorState.floorTailHeight,floorTailStartY:floorState.floorTailStartY };
  }
}
