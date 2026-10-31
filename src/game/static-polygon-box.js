import { Box3 } from 'three';

/** PD109: the source polygon's box of a static triangle, which never moves. */
export function staticPolygonBox(item) {
  if (item.polygonBox) return item.polygonBox;
  const box = new Box3(); for (const point of item.polygon || [item.triangle.a, item.triangle.b, item.triangle.c]) box.expandByPoint(point);
  return item.polygonBox = box;
}
