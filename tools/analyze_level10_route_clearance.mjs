/** Read-only clearance of retained modeled/observed samples to posed proxy boxes. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial,Box3} from 'three';
import {ModelAnimation} from '../evidence/browser/build-CRP2wjzP/src/animation.js';
import {applyNativeProxyRotation} from '../evidence/browser/build-CRP2wjzP/src/proxy-transform.js';
const [routeFile,output,...ids]=process.argv.slice(2);
if(!routeFile||!output||!ids.length||ids.some(id=>!/^\d+$/.test(id)))throw Error('Usage: route-report output sourceOffset...');
if(fs.existsSync(output))throw Error('Refusing to overwrite clearance evidence');
const base='.local/reference/validated-CRP2wjzP-site/assets',sceneFile=base+'/scenes/level.10.json';
const data=JSON.parse(fs.readFileSync(sceneFile)),route=JSON.parse(fs.readFileSync(routeFile));
const sources=new Set([sceneFile,routeFile,'tools/analyze_level10_route_clearance.mjs']);
const rows=ids.map(id=>{
 const placement=data.proxies.find(p=>p.sourceOffset===Number(id));if(!placement)throw Error(`Missing proxy ${id}`);
 const file=`${base}/models/objects/${placement.model.toLowerCase()}/output.bin.json`;sources.add(file);
 const model=JSON.parse(fs.readFileSync(file)),geometry=new BufferGeometry();
 geometry.setAttribute('position',new Float32BufferAttribute(model.mesh.positions,3));
 const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);
 applyNativeProxyRotation(mesh,placement.rotationRaw);new ModelAnimation(model,mesh).apply();mesh.updateMatrixWorld(true);
 const box=new Box3().setFromObject(mesh,true),bounds={min:box.min.toArray(),max:box.max.toArray()};
 let nearest=null;
 for(const sample of route.samples){
  const p=sample.position??sample.state;
  const distanceXZ=Math.hypot(Math.max(box.min.x-p.x,0,p.x-box.max.x),Math.max(box.min.z-p.z,0,p.z-box.max.z));
  if(!nearest||distanceXZ<nearest.distanceXZ)nearest={tick:sample.tick,position:p,distanceXZ};
 }
 return{sourceOffset:placement.sourceOffset,name:placement.name,bounds,nearest};
});
const report={scope:'Retained sampled horizontal distance to initialized posed proxy AABBs. Conservative box overlap is not exact swept collision; clearance is not a guarantee between samples or against other objects. No browser, world-step or save mutation.',rows,sources:Object.fromEntries([...sources].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))};
fs.writeFileSync(output,JSON.stringify(report,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify(rows,null,2));
