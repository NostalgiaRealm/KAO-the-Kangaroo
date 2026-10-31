import { Vector3 } from 'three';
import { nativeAdd as add, nativeDivide as div } from './native-float.js';

const v3 = p => new Vector3(p.x, p.y, p.z);
const polygonOf = item => item.polygon || [item.triangle.a, item.triangle.b, item.triangle.c];
const planeDistance = item => item.planeDistance ?? -item.normal.dot(item.triangle.a);

/** 0x422630 projects to the two axes perpendicular to the dominant normal.
 * Source triangle/quad OUTER edges are strict. A split quad's diagonal is not
 * an edge, so the original polygon must accompany its broadphase triangles. */
export function nativePolygonContains(item, point) {
  const n = item.normal, polygon = polygonOf(item), abs = [Math.abs(n.x), Math.abs(n.y), Math.abs(n.z)];
  let major = 0;
  if (abs[0] < abs[1] || abs[0] < abs[2]) major = abs[1] < abs[2] || abs[1] < abs[0] ? 2 : 1;
  const axes = [['y','z'],['x','z'],['x','y']][major], [u,v] = axes;
  let positive = true, negative = true;
  for (let i = 0; i < polygon.length; i++) {
    const a = polygon[i], b = polygon[(i + 1) % polygon.length];
    const edge = (b[u]-a[u])*(point[v]-a[v])-(b[v]-a[v])*(point[u]-a[u]);
    positive &&= edge > 0; negative &&= edge < 0;
  }
  return positive || negative;
}

const f = Math.fround;
const outcode = (p, b) => (p.x < b.min.x ? 2 : 0) | (p.x > b.max.x ? 1 : 0) | (p.y < b.min.y ? 8 : 0) | (p.y > b.max.y ? 4 : 0) | (p.z < b.min.z ? 0x10 : 0) | (p.z > b.max.z ? 0x20 : 0);
/** 0x421c00 as shipped: a Cohen-Sutherland variant against the owner box
 * (obj+4) that is the only effective object prefilter in0x4222c0 (its output
 * is always the start point, so the0x5238e8 distance test never rejects).
 * B's code is never recomputed; each branch moves P to the plane named below
 * but interpolates the other axes toward fixed box corners; a lone x<min code
 * accepts. PC24: FSUB/FMUL/FADD and the FDIVR reciprocal each round. */
export function nativeSegmentBoxClip(a, b, box) {
  let c0 = outcode(a, box); if (!c0) return true;
  const c1 = outcode(b, box), min = box.min, max = box.max, P = { x: f(a.x), y: f(a.y), z: f(a.z) };
  const toward = (target, value, s) => add(f(add(target, -value) * s), value);
  for (;;) {
    if (!c0) return true;
    if (c0 & c1) return false;
    let s;
    if (c0 & 1) { s = div(1, add(b.x, -P.x)); P.x = min.x; P.y = toward(min.y, P.y, s); P.z = toward(min.z, P.z, s);
      c0 = (P.y < min.y ? 8 : 0) | (P.y > max.y ? 4 : 0) | (P.z < min.z ? 0x10 : 0) | (P.z > max.z ? 0x20 : 0); }
    else if (c0 & 8) { s = div(1, add(b.y, -P.y)); P.y = min.y; P.x = toward(min.x, P.x, s); P.z = toward(max.z, P.z, s);
      c0 = (P.x < min.x ? 2 : 0) | (P.x > max.x ? 1 : 0) | (P.z < min.z ? 0x10 : 0) | (P.z > max.z ? 0x20 : 0); }
    else if (c0 & 4) { s = div(1, add(b.y, -P.y)); P.y = max.y; P.x = toward(max.x, P.x, s); P.z = toward(max.z, P.z, s);
      c0 = (P.x < min.x ? 2 : 0) | (P.x > max.x ? 1 : 0) | (P.z < min.z ? 0x10 : 0) | (P.z > max.z ? 0x20 : 0); }
    else if (c0 & 0x10) { s = div(1, add(b.z, -P.z)); P.z = min.z; P.x = toward(min.x, P.x, s); P.y = toward(min.y, P.y, s);
      c0 = (P.x < min.x ? 2 : 0) | (P.x > max.x ? 1 : 0) | (P.y < min.y ? 8 : 0) | (P.y > max.y ? 4 : 0); }
    else if (c0 & 0x20) { s = div(1, add(b.z, -P.z)); P.z = max.z; P.x = toward(max.x, P.x, s); P.y = toward(max.y, P.y, s);
      c0 = (P.x < min.x ? 2 : 0) | (P.x > max.x ? 1 : 0) | (P.y < min.y ? 8 : 0) | (P.y > max.y ? 4 : 0); }
    else return true;
  }
}

const CATEGORY = { static: 0, moving: 1, pushable: 2, proxy: 3 };
/** Native0x422060/0x4222c0 finite segment, not a swept camera sphere. Owners
 * are visited in source record order and rejected whole by the0x421c00 clip. */
export function nativeSegmentIntersection(world, from, to, { objectMask = 3 } = {}) {
  const start = v3(from), end = v3(to), midpoint = start.clone().add(end).multiplyScalar(.5);
  let nearest = null, fraction = 2;
  const clipped = new Map();
  //PD109: a hit point lies on the segment and inside the polygon, so a polygon box
  //well clear of the segment's box cannot be hit, whatever the rounding.
  const lowX = Math.min(start.x, end.x) - 2, highX = Math.max(start.x, end.x) + 2, lowY = Math.min(start.y, end.y) - 2, highY = Math.max(start.y, end.y) + 2, lowZ = Math.min(start.z, end.z) - 2, highZ = Math.max(start.z, end.z) + 2;
  const candidates = world.nearby(midpoint, start.distanceTo(end) * .5, { objectMask, staticBounds: { low: [lowX, lowY, lowZ], high: [highX, highY, highZ] } }).sort((a, b) =>
    (CATEGORY[a.kind] ?? 0) - (CATEGORY[b.kind] ?? 0) || (a.sourceOffset ?? 0) - (b.sourceOffset ?? 0) || (a.faceIndex ?? 0) - (b.faceIndex ?? 0));
  for (const item of candidates) {
    if (item.ownerBox) {
      const key = item.sourceOffset ?? item.ownerBox;
      if (!clipped.has(key)) clipped.set(key, nativeSegmentBoxClip(start, end, item.ownerBox));
      if (!clipped.get(key)) continue;
    }
    if (item.type & 0x4000) continue;
    const d = planeDistance(item), a = Math.fround(item.normal.dot(start) + d), b = Math.fround(item.normal.dot(end) + d);
    if (!((a > 0 && b < 0) || (a < 0 && b > 0))) continue;
    const t = Math.fround(a / (a - b)); if (t >= fraction) continue;
    const point = end.clone().sub(start).multiplyScalar(t).add(start);
    point.set(Math.fround(point.x), Math.fround(point.y), Math.fround(point.z));
    if (!nativePolygonContains(item, point)) continue;
    fraction = t; nearest = { point, fraction: t, plane: [...item.normal.toArray(), d], item };
  }
  return nearest;
}

const sphereProjected = new Vector3(), sphereOutward = new Vector3(), sphereEdge = new Vector3(), sphereToPoint = new Vector3();
/** 0x4920f0 tests strict roots on a finite segment/circle intersection. */
export function nativeEdgeCircleIntersects(a, b, center, radius) {
  const edge = b.clone().sub(a), delta = a.clone().sub(center);
  const aa = edge.lengthSq(), bb = 2 * delta.dot(edge), cc = delta.lengthSq() - radius * radius;
  const discriminant = bb * bb - 4 * aa * cc;
  if (!(discriminant > 0) || !aa) return false;
  const root = Math.sqrt(discriminant), hi = (root - bb) / (2 * aa), lo = (-bb - root) / (2 * aa);
  return (hi > 0 && hi < 1) || (lo > 0 && lo < 1);
}

/** Native0x4253d0/0x425820 sphere against convex source polygon. */
export function nativeSphereIntersectsPolygon(item, center, radius) {
  if (!(radius > 0) || (item.type & 0x4000)) return false;
  const owner = item.ownerBox;
  if (owner && !(owner.min.x < center.x+radius && center.x-radius < owner.max.x && owner.min.y < center.y+radius && center.y-radius < owner.max.y && owner.min.z < center.z+radius && center.z-radius < owner.max.z)) return false;
  const n = item.normal, distance = Math.fround(n.dot(center) + planeDistance(item));
  if (Math.abs(distance) > radius) return false;
  const polygon = polygonOf(item), count = polygon.length;
  //PD154: the three axis tests and the edge loop without closures or new vectors.
  let allLowX = true, allHighX = true, allLowY = true, allHighY = true, allLowZ = true, allHighZ = true;
  for (let i = 0; i < count; i++) {
    const p = polygon[i];
    if (!(p.x < center.x-radius)) allLowX = false; if (!(p.x > center.x+radius)) allHighX = false;
    if (!(p.y < center.y-radius)) allLowY = false; if (!(p.y > center.y+radius)) allHighY = false;
    if (!(p.z < center.z-radius)) allLowZ = false; if (!(p.z > center.z+radius)) allHighZ = false;
  }
  if (allLowX || allHighX || allLowY || allHighY || allLowZ || allHighZ) return false;
  const projected = sphereProjected.copy(center).addScaledVector(n, -distance), circleRadius = Math.fround(Math.sqrt(radius*radius-distance*distance));
  for (let i = 0; i < count; i++) {
    const a = polygon[i], b = polygon[(i + 1) % count];
    const outward = sphereOutward.crossVectors(n, sphereEdge.subVectors(a, b)).normalize();
    const edgeDistance = sphereToPoint.subVectors(projected, a).dot(outward);
    if (circleRadius <= edgeDistance) return false;
    if (edgeDistance > 0 && !nativeEdgeCircleIntersects(a, b, projected, circleRadius)) return false;
  }
  return true;
}

/** PD109/PD117: nativeSphereIntersectsPolygon's own first rejections, on the
 * polygon's box of a static triangle and on a proxy's shared owner box. */
function sphereFilters(center,radius){
  if(!(radius>0))return {};
  const lowX=center.x-radius,highX=center.x+radius,lowY=center.y-radius,highY=center.y+radius,lowZ=center.z-radius,highZ=center.z+radius;
  return {
    staticBounds:{low:[lowX,lowY,lowZ],high:[highX,highY,highZ]},
    acceptOwner:box=>box.min.x<highX&&lowX<box.max.x&&box.min.y<highY&&lowY<box.max.y&&box.min.z<highZ&&lowZ<box.max.z,
  };
}

/** 00425240 visits static, moving, pushable, then model-proxy records, in
 * source order. Display triangles belonging to one source quad count once. */
export function nativeSphereQuery(world,position,radius,{objectMask=1,ignoreOwner,limit=Infinity}={}) {
  const center=v3(position),seen=new Set(),result=[];
  const category={static:0,moving:1,pushable:2,proxy:3};
  const candidates=world.nearby(center,radius,{objectMask,...sphereFilters(center,radius)}).sort((a,b)=>
    (category[a.kind]??0)-(category[b.kind]??0)||(a.sourceOffset??0)-(b.sourceOffset??0)||(a.faceIndex??0)-(b.faceIndex??0));
  for(const item of candidates) {
    if(ignoreOwner!==undefined&&item.sourceOffset===ignoreOwner)continue;
    const key=item.sourceOffset!==undefined&&item.faceIndex!==undefined?item.sourceOffset*16777216+item.faceIndex:item;
    if(seen.has(key))continue;seen.add(key);
    if(nativeSphereIntersectsPolygon(item,center,radius))result.push(item);
    if(result.length>=limit)break;
  }
  return result;
}

/** CheckPosition0x4280b0: hero exclusion sphere, world endpoint sphere, then
 * target-to-camera line. Height restriction is also enforced by camera.js. */
export function nativeCameraSafe(world, candidate, target, { heroOrigin, radius = 28, maximumY = Infinity } = {}) {
  const point = v3(candidate);
  if (point.y > maximumY) return false;
  if (heroOrigin) {
    const hero = v3(heroOrigin); hero.y += 50;
    if (hero.distanceToSquared(point) <= (16 + radius) ** 2) return false;
  }
  for (const item of world.nearby(point, radius, { objectMask: 3, ...sphereFilters(point, radius) }))
    if (nativeSphereIntersectsPolygon(item, point, radius)) return false;
  return !nativeSegmentIntersection(world, target, candidate);
}
