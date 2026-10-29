/** Bounded detached floor survey on exact frozen source and actual Bonus11 objects. */
import fs from 'node:fs';
import {Matrix4} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const [assetRoot,observationFile,output]=process.argv.slice(2);
const bundle=process.env.KAO_PLANNING_SOURCE_BUNDLE;
if(!['index-D7-wt8RR.js','index-CcNev4b6.js'].includes(bundle)||!process.env.KAO_PLANNING_MANIFEST||!assetRoot?.endsWith(`/validated-${bundle.slice(6,-3)}-site/assets`))throw Error('Matching admitted frozen Bonus11 source and assets required');
if(!output||fs.existsSync(output))throw Error('Fresh output required');
const data=JSON.parse(fs.readFileSync(assetRoot+'/scenes/bonus.11.json')),observed=JSON.parse(fs.readFileSync(observationFile));
const objects=new NativeObjectStates(data);objects.restore(observed.objects);
const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
world.setMotionTransforms(new Map(observed.moving.map(m=>[m.id,{...m,matrix:new Matrix4().fromArray(m.matrix),previousMatrix:new Matrix4().fromArray(m.previousMatrix)}])),2);world.setDynamicParts(observed.dynamicParts);
const points=[];
for(let z=-2000;z>=-4000;z-=100)for(let x=0;x<=2200;x+=100){const floor=world.floorAt({x,y:-1200,z},{above:0,objectMask:9});points.push({x,z,floor:floor?{y:floor.y,normalY:floor.normalY,object:floor.object,material:(floor.surfaceFlags&60)>>2}:null});}
fs.writeFileSync(output,JSON.stringify({scope:'Point support survey only; no swept clearance or route-traversal claim.',bundle:process.env.KAO_PLANNING_SOURCE_BUNDLE,sourceManifest:process.env.KAO_PLANNING_MANIFEST,observationFile,tick:observed.tick,points},null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,points:points.length,supported:points.filter(p=>p.floor).length}));
