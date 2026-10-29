/** Detached support survey, never a claim of traversal or dynamic safety. */
import fs from 'node:fs';
import {Matrix4} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';
const [observation,routeFile]=process.argv.slice(2);
const d=JSON.parse(fs.readFileSync('public/assets/scenes/level.11.json'));
const label=process.env.KAO_LEVEL11_RUN_LABEL??'earned-level11-course1-crp';
if(!/^earned-level11-[a-zA-Z0-9_-]+$/.test(label))throw Error('Invalid earned run label');
const actual=JSON.parse(fs.readFileSync(`evidence/browser/${label.replace(/^earned-/,'')}-${observation}-state.json`));
const objects=new NativeObjectStates(d);objects.restore(actual.objects);
const world=new TriangleWorld(d.collisions,256,{objectStates:objects});
world.setMotionTransforms(new Map(actual.moving.map(m=>[m.id,{...m,matrix:new Matrix4().fromArray(m.matrix),previousMatrix:new Matrix4().fromArray(m.previousMatrix)}])),2);
world.setDynamicParts(actual.dynamicParts);
const points=JSON.parse(fs.readFileSync(routeFile));
const result=points.map(([x,z,y=-250])=>{const f=world.floorAt({x,y,z},{above:0,objectMask:9});return {x,z,floor:f?{y:f.y,normalY:f.normalY,object:f.object,category:f.category,material:(f.surfaceFlags&60)>>2}:null};});
const output=`evidence/browser/${label.replace(/^earned-/,'')}-support-${observation}.json`;
if(fs.existsSync(output))throw Error('Refusing to overwrite support survey');
fs.writeFileSync(output,JSON.stringify({bundle:process.env.KAO_PLANNING_SOURCE_BUNDLE,label,scope:'Frozen named-build collision implementation with actual paused dynamic geometry and object flags. Point queries do not establish swept-player clearance, future moving-object support or enemy safety.',sourceManifest:process.env.KAO_PLANNING_MANIFEST,tick:actual.tick,result},null,2)+'\n');console.log(JSON.stringify({output,result},null,2));
