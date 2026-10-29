import { Vector3 } from 'three';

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

/** Native0x422060/0x4222c0 finite segment, not a swept camera sphere. */
export function nativeSegmentIntersection(world, from, to, { objectMask = 3 } = {}) {
  const start = v3(from), end = v3(to), midpoint = start.clone().add(end).multiplyScalar(.5);
  let nearest = null, fraction = 2;
  for (const item of world.nearby(midpoint, start.distanceTo(end) * .5, { objectMask })) {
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
  if (item.ownerBox && ['x','y','z'].some(axis => !(item.ownerBox.min[axis] < center[axis]+radius && center[axis]-radius < item.ownerBox.max[axis]))) return false;
  const n = item.normal, distance = Math.fround(n.dot(center) + planeDistance(item));
  if (Math.abs(distance) > radius) return false;
  const polygon = polygonOf(item);
  for (const axis of ['x','y','z'])
    if (polygon.every(p => p[axis] < center[axis]-radius) || polygon.every(p => p[axis] > center[axis]+radius)) return false;
  const projected = center.clone().addScaledVector(n, -distance), circleRadius = Math.fround(Math.sqrt(radius*radius-distance*distance));
  for (let i = 0; i < polygon.length; i++) {
    const a = polygon[i], b = polygon[(i + 1) % polygon.length];
    const outward = new Vector3().crossVectors(n, a.clone().sub(b)).normalize();
    const edgeDistance = projected.clone().sub(a).dot(outward);
    if (circleRadius <= edgeDistance) return false;
    if (edgeDistance > 0 && !nativeEdgeCircleIntersects(a, b, projected, circleRadius)) return false;
  }
  return true;
}

/** 00425240 visits static, moving, pushable, then model-proxy records, in
 * source order. Display triangles belonging to one source quad count once. */
export function nativeSphereQuery(world,position,radius,{objectMask=1,ignoreOwner,limit=Infinity}={}) {
  const center=v3(position),seen=new Set(),result=[];
  const category={static:0,moving:1,pushable:2,proxy:3};
  const candidates=[...world.nearby(center,radius,{objectMask})].sort((a,b)=>
    (category[a.kind]??0)-(category[b.kind]??0)||(a.sourceOffset??0)-(b.sourceOffset??0)||(a.faceIndex??0)-(b.faceIndex??0));
  for(const item of candidates) {
    if(ignoreOwner!==undefined&&item.sourceOffset===ignoreOwner)continue;
    const key=item.sourceOffset!==undefined&&item.faceIndex!==undefined?`${item.sourceOffset}:${item.faceIndex}`:item;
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
  for (const item of world.nearby(point, radius, { objectMask: 3 }))
    if (nativeSphereIntersectsPolygon(item, point, radius)) return false;
  return !nativeSegmentIntersection(world, target, candidate);
}
