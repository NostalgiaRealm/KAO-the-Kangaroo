import fs from 'node:fs';
import { NativePolyhedronWorld,nativePolyhedronOverlap } from '../src/game/native-polyhedron-collision.js';
const data=JSON.parse(fs.readFileSync(new URL('../evidence/native/push-overlap-emulated.json',import.meta.url)));
const mismatches=[],order={static:0,moving:1,pushable:2};let maxVertexError=0,maxPlaneError=0;
for(const c of data.cases){
  const scratch=new Uint8Array(1024);scratch.set(c.scratch||[]);
  const result=nativePolyhedronOverlap(c.query,[...c.owners].sort((a,b)=>order[a.kind]-order[b.kind]),{objectMask:c.objectMask,scratch});
  if((result?.id??null)!==c.expected.owner || JSON.stringify([...scratch.slice(0,c.query.vertices.length)])!==JSON.stringify(c.expected.scratch))mismatches.push(c.id);
}
for(const c of data.translations){
  const world=new NativePolyhedronWorld([c.part]),owner=world.owner(world.parts[0],{offset:c.offset});
  owner.vertices.forEach((v,i)=>v.forEach((n,j)=>maxVertexError=Math.max(maxVertexError,Math.abs(n-c.expectedVertices[i][j]))));
  owner.faces.forEach((face,i)=>face.plane.forEach((n,j)=>maxPlaneError=Math.max(maxPlaneError,Math.abs(n-c.expectedPlanes[i][j]))));
}
const report={binarySha256:data.binarySha256,queryCases:data.cases.length,translatedShippedMeshCases:data.translations.length,ownerAndScratchMismatches:mismatches,maxVertexError,maxPlaneError,scope:data.scope};
fs.writeFileSync(new URL('../evidence/native/push-overlap-comparison.json',import.meta.url),JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));
if(mismatches.length||maxVertexError||maxPlaneError)process.exitCode=1;
