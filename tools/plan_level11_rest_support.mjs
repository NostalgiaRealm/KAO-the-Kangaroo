/** Bounded detached floor survey on exact D7 source and actual Level11 objects. */
import fs from 'node:fs';
import {Matrix4} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const [assetRoot,observationFile,output,pointsFile]=process.argv.slice(2);
if(!assetRoot?.endsWith('/validated-D7-wt8RR-site/assets')||process.env.KAO_PLANNING_SOURCE_BUNDLE!=='index-D7-wt8RR.js')throw Error('Exact frozen D7 required');
if(!output||fs.existsSync(output))throw Error('Fresh output required');
const data=JSON.parse(fs.readFileSync(assetRoot+'/scenes/level.11.json')),observed=JSON.parse(fs.readFileSync(observationFile));
const objects=new NativeObjectStates(data);objects.restore(observed.objects);
const world=new TriangleWorld(data.collisions,256,{objectStates:objects});
world.setMotionTransforms(new Map(observed.moving.map(m=>[m.id,{...m,matrix:new Matrix4().fromArray(m.matrix),previousMatrix:new Matrix4().fromArray(m.previousMatrix)}])),2);world.setDynamicParts(observed.dynamicParts);
const points=[];
for(const [x,z,y] of JSON.parse(fs.readFileSync(pointsFile))){const floor=world.floorAt({x,y,z},{above:0,objectMask:9});points.push({x,z,queryY:y,floor:floor?{y:floor.y,normalY:floor.normalY,object:floor.object,material:(floor.surfaceFlags&60)>>2}:null});}
fs.writeFileSync(output,JSON.stringify({scope:'Point support survey only; no swept clearance or route-traversal claim.',bundle:process.env.KAO_PLANNING_SOURCE_BUNDLE,sourceManifest:process.env.KAO_PLANNING_MANIFEST,observationFile,tick:observed.tick,points},null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({output,points:points.length,supported:points.filter(p=>p.floor).length}));
