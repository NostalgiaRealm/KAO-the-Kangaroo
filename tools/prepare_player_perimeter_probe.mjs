import fs from 'node:fs';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {Vector3} from 'three';
import {TriangleWorld,nativeFloorHit} from '../src/game/collision.js';
import {nativePlayerCollision} from '../src/game/native-player-collision.js';
import {nativeSphereQuery} from '../src/game/native-camera-collision.js';

const hash=p=>crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex'),f=Math.fround;
const scenePath='public/assets/scenes/level.01.json',scene=JSON.parse(fs.readFileSync(scenePath));
const parts=scene.collisions.filter(p=>p.kind==='static'),world=new TriangleWorld(parts);
const array=p=>[p.x,p.y,p.z],native=p=>[p[0],p[1],-p[2]],selected=[],cases=[];
const owners=new Set();
for(const item of world.triangles){
  if(owners.has(item.sourceOffset)||item.normal.y<f(.8)||(item.type&0x4080))continue;
  const vertices=item.polygon,center=vertices.reduce((s,p)=>s.add(p),new Vector3()).multiplyScalar(1/vertices.length);
  const edges=[];
  for(let i=0;i<vertices.length;i++){
    const a=vertices[i],b=vertices[(i+1)%vertices.length],dx=b.x-a.x,dz=b.z-a.z,length=Math.hypot(dx,dz);
    if(length<35||Math.abs(dx)<1||Math.abs(dz)<1)continue;
    const mid=new Vector3().addVectors(a,b).multiplyScalar(.5),out=new Vector3(-dz/length,0,dx/length);
    if(out.dot(mid.clone().sub(center))<0)out.negate();
    edges.push({edge:i,mid:array(mid),out:array(out),length});
  }
  if(edges.length<2)continue;
  const part=parts.find(p=>p.sourceOffset===item.sourceOffset);
  const face={sourceOffset:item.sourceOffset,faceIndex:item.faceIndex,name:part.name,plane:[...array(item.normal),item.planeDistance],type:item.type,
    polygon:vertices.map(array),originalPolygon:nativePolygon(vertices),edges:edges.slice(0,2)};
  function nativePolygon(vertices){return [...vertices].reverse().map(p=>native(array(p)));}
  selected.push(face);owners.add(item.sourceOffset);
  const isolated={nearby:()=>[item]};
  for(const edge of face.edges)for(const distance of[5,10]){
    const p=edge.mid.map((n,k)=>f(n+edge.out[k]*distance));
    // Controlled body origin below a supplied ledge: the outside XZ point
    // should not be admitted by this face's pre-body floor query.
    p[1]=f(edge.mid[1]-30);
    const previous=edge.mid.map((n,k)=>f(n+edge.out[k]*20));previous[1]=p[1];
    const current={x:p[0],y:p[1],z:p[2]},prior={x:previous[0],y:previous[1],z:previous[2]};
    const sphere=new Vector3(...p);sphere.y=f(p[1]+60);
    const candidates=nativeSphereQuery(isolated,sphere,65,{objectMask:9});
    const out=nativePlayerCollision(isolated,current,prior),floor=nativeFloorHit(item,current,f(p[1]+50));
    cases.push({name:`owner${item.sourceOffset}-face${item.faceIndex}-edge${edge.edge}-outside${distance}`,
      sourceOffset:item.sourceOffset,faceIndex:item.faceIndex,edge:edge.edge,outside:distance,preparedCurrent:p,preparedPrevious:previous,
      nativeCurrent:native(p),nativePrevious:native(previous),sphereCandidateCount:candidates.length,
      selectedFaceFloorHit:floor,production:{success:out.success,offset:array(out.offset),contacts:out.contacts.map(c=>({direction:c.direction?array(c.direction):null,mode:c.mode,distance:c.distance}))}});
  }
  if(selected.length===4)break;
}
assert.equal(selected.length,4);assert.equal(cases.length,16);
const admissionFailures=cases.filter(c=>c.sphereCandidateCount!==1||c.selectedFaceFloorHit!==null).map(c=>({name:c.name,sphereCandidateCount:c.sphereCandidateCount,selectedFaceFloorHit:c.selectedFaceFloorHit}));
const paths=[scenePath,'extracted/world/level.01/map-win.bin','tools/prepare_player_perimeter_probe.mjs','src/game/collision.js','src/game/native-player-collision.js','src/game/native-camera-collision.js'];
const report={schema:1,scope:'Deterministic source-only intake for16 controlled single-face body contacts on four supplied Level1 owners. Not a full-world query or live input trace.',
  selection:'First four distinct static owners in prepared source order with positive normalY>=f32(.8), no face0x4080, and at least two non-axis edges of length>=35. First two qualifying edges, outside distances5/10, origin30 below edge midpoint, previous20 outside.',
  shape:[25,100,40,20],objectMask:9,admissionFailures,selected,cases,inputs:Object.fromEntries(paths.map(p=>[p,hash(p)]))};
const output=process.argv[2];assert(output);fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});
console.log(JSON.stringify({output,sha256:hash(output),faces:selected.map(p=>[p.sourceOffset,p.faceIndex]),cases:cases.length,contactCases:cases.filter(c=>c.production.contacts.length).length,admissionFailures},null,2));
assert.equal(admissionFailures.length,0,'Selected single-face intake admission did not match proposed boundary; retain report and diagnose before native execution.');
