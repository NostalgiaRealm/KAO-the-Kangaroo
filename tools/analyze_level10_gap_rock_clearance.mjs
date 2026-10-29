/** Retained-route geometry analysis only, no world stepping or browser control. */
import fs from 'node:fs';import crypto from 'node:crypto';
import {Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial,Box3} from 'three';
import {ModelAnimation} from '../evidence/browser/build-CRP2wjzP/src/animation.js';
import {applyNativeProxyRotation} from '../evidence/browser/build-CRP2wjzP/src/proxy-transform.js';
const base='.local/reference/validated-CRP2wjzP-site/assets',sceneFile=base+'/scenes/level.10.json',scene=JSON.parse(fs.readFileSync(sceneFile));
const placement=scene.proxies.find(p=>p.sourceOffset===374930);if(!placement)throw Error('Observed fatal rock missing');
const modelFile=`${base}/models/objects/${placement.model.toLowerCase()}/output.bin.json`,model=JSON.parse(fs.readFileSync(modelFile)),g=new BufferGeometry();g.setAttribute('position',new Float32BufferAttribute(model.mesh.positions,3));const mesh=new Mesh(g,new MeshBasicMaterial());mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);new ModelAnimation(model,mesh).apply();mesh.updateMatrixWorld(true);const b=new Box3().setFromObject(mesh,true),bounds={min:b.min.toArray(),max:b.max.toArray()};
const distance=p=>Math.hypot(Math.max(bounds.min[0]-p.x,0,p.x-bounds.max[0]),Math.max(bounds.min[2]-p.z,0,p.z-bounds.max[2]));
const old='evidence/browser/level10-continuation-course1-crp-retry2-second-pickup-retry2-first-gap-approach-CRP2wjzP.json',revised='evidence/browser/level10-continuation-course1-crp-retry2-second-pickup-gap-approach-clearance-preparation-CRP2wjzP.json',actual='evidence/browser/earned-level10-course1-crp-retry2-second-pickup-retry2-first-gap-approach-vehicle-route.json';
const rows=[old,revised,actual].map(file=>{const d=JSON.parse(fs.readFileSync(file)),samples=d.samples.map(s=>({tick:s.tick,position:s.position??s.state}));let nearest=null;for(const s of samples){const n=distance(s.position);if(!nearest||n<nearest.distanceXZ)nearest={tick:s.tick,position:s.position,distanceXZ:n};}return{file,nearest};});
const inputs=[sceneFile,modelFile,old,revised,actual,'tools/analyze_level10_gap_rock_clearance.mjs'];
const out={scope:'Read-only sampled horizontal distance to observed fatal rock374930 initialized posed AABB. Conservative box clearance is not exact swept triangle clearance and does not certify other obstacles. Revised route is old-context preparation only.',bounds,rows,sources:Object.fromEntries(inputs.map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')]))};
fs.writeFileSync('evidence/browser/level10-gap-approach-rock-clearance-analysis.json',JSON.stringify(out,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({bounds,rows},null,2));
