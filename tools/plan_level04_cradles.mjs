/** Offline cradle-pose clearance inventory; never changes an owned game state. */
import fs from 'node:fs';
import {Object3D} from 'three';
import {poseModel} from '../src/animation.js';
import {NativeProxyCollision} from '../src/proxy-collision.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
import {nativePlayerCollision} from '../src/game/native-player-collision.js';
const base='.local/reference/earned-level04-course2-site/assets/';
const data=JSON.parse(fs.readFileSync(base+'scenes/level.04.json'));
const model=JSON.parse(fs.readFileSync(base+'models/objects/kolyska/output.bin.json'));
const terrain=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
const positions=new Float32Array(model.mesh.sourcePositions.length),rows=[];
for(const placement of data.proxies.filter(p=>p.model==='KOLYSKA')){
 const transform=new Object3D();transform.position.fromArray(placement.position);transform.scale.setScalar(placement.scale);applyNativeProxyRotation(transform,placement.rotationRaw);transform.updateMatrixWorld();
 const collider=new NativeProxyCollision(model,placement),frames=[];
 const world=new TriangleWorld(data.collisions,256,{objectStates:new NativeObjectStates(data)});
 for(let frame=0;frame<model.motions[0].frameCount;frame++){
  poseModel(model,model.motions[0],frame,positions);collider.update(positions,transform.matrixWorld);world.updateDynamicPart(collider.part);
  const probes=[];
  for(const z of [-250,-200,-150,-100,-50,0,50,100,150,200]){
   const x=placement.position[0],floor=terrain.floorAt({x,y:2200,z},{above:0,objectMask:9});if(!floor){probes.push({z,floor:null});continue;}
   const p={x,y:floor.y,z},hit=nativePlayerCollision(world,p,p);probes.push({z,floor:floor.y,displacement:Math.hypot(hit.position.x-x,hit.position.y-p.y,hit.position.z-z)});
  }
  frames.push({frame,bounds:structuredClone(collider.part.bounds),probes});
 }
 rows.push({name:placement.name,sourceOffset:placement.sourceOffset,position:placement.position,flags:placement.flags,damage:placement.damage,frames});
}
const report={scope:'Offline source mesh poses and static-ground capsule clearance at each cradle center. Does not include actor activation, live animation phase, approach sweep, enemies or damage callbacks. Candidates require ordinary-input validation. FrozenCY6 assets with current source math; no runtime writes.',rows};
fs.writeFileSync('evidence/browser/level04-cradle-clearance-planning.json',JSON.stringify(report,null,2)+'\n');
console.log(rows.map(r=>({name:r.name,damage:r.damage,probes:r.frames[0].probes.map(p=>({z:p.z,floor:p.floor,clearFrames:r.frames.filter(f=>f.probes.find(q=>q.z===p.z).displacement<1).map(f=>f.frame)}))})));
