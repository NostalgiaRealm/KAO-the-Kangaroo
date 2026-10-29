/** Current source carry/vertex arithmetic versus bounded original instructions. */
import fs from 'node:fs';
import crypto from 'node:crypto';
import {Matrix4,Vector3} from 'three';
import {TriangleWorld} from '../src/game/collision.js';
const input=process.argv[2]??'evidence/native/level12-platform-carry.json',output=process.argv[3]??'evidence/native/level12-platform-carry-comparison.json';
if(fs.existsSync(output))throw Error('Fresh output required');
const fixture=JSON.parse(fs.readFileSync(input)),sha=b=>crypto.createHash('sha256').update(b).digest('hex');
for(const [file,hash]of Object.entries(fixture.sources))if(sha(fs.readFileSync(file))!==hash)throw Error('Fixture source changed');
const sceneFile=Object.keys(fixture.sources).find(p=>p.endsWith('/scenes/level.12.json')),scene=JSON.parse(fs.readFileSync(sceneFile));
const cases=fixture.cases.map(c=>{
 const object=scene.motionObjects.find(m=>m.name===c.object),part=scene.collisions.find(p=>p.motionId===object.id),world=new TriangleWorld([part]);
 const matrix=new Matrix4().makeTranslation(...c.translation),previousMatrix=new Matrix4().makeTranslation(...c.previousTranslation);
 const records=new Map([[object.id,{flags:object.flags,matrix,previousMatrix}]]);world.setMotionTransforms(records);
 const p=new Vector3(...c.start),result=world.move(p,p,{grounded:true,groundMotion:object.id},{noGravity:true,noCollision:true});
 const port=[result.position.x,result.position.y,result.position.z],error=port.map((v,i)=>v-c.nativePosition[i]);
 const previousVertices=c.localTriangle.map(v=>new Vector3(...v).applyMatrix4(previousMatrix).toArray());
 const vertexError=previousVertices.flatMap((v,j)=>v.map((n,i)=>n-c.nativeWorldTriangle[j][i]));
 return{...c,port,error,roundedError:port.map((v,i)=>Math.fround(v)-c.nativePosition[i]),maximumVertexError:Math.max(...vertexError.map(Math.abs)),maximumRoundedVertexError:Math.max(...previousVertices.flatMap((v,j)=>v.map((n,i)=>Math.abs(Math.fround(n)-c.nativeWorldTriangle[j][i]))))};
});
const authored=cases.filter(c=>c.kind!=='synthetic-cutoff-control');
const result={scope:'Isolated current TriangleWorld carry formula with floor/body callbacks disabled, versus original carry routines on prepared Level12 translations and top triangles. Synthetic cutoff controls are separate from authored motion. Vertex comparison uses same prior translation. No live route or complete player-update equivalence.',cases:cases.length,
 authored:{cases:authored.length,roundedCarryMismatches:authored.filter(c=>c.roundedError.some(v=>v!==0)).length},cutoffControls:cases.filter(c=>c.kind==='synthetic-cutoff-control').map(c=>({delta:c.syntheticDisplacement,nativeDelta:c.nativePosition.map((v,i)=>v-c.start[i]),portDelta:c.port.map((v,i)=>v-c.start[i])})),
 carryMismatches:cases.filter(c=>c.error.some(v=>v!==0)).length,roundedCarryMismatches:cases.filter(c=>c.roundedError.some(v=>v!==0)).length,maximumCarryError:Math.max(...cases.flatMap(c=>c.error.map(Math.abs))),
 vertexMismatches:cases.filter(c=>c.maximumVertexError!==0).length,maximumVertexError:Math.max(...cases.map(c=>c.maximumVertexError)),maximumRoundedVertexError:Math.max(...cases.map(c=>c.maximumRoundedVertexError)),
 sources:Object.fromEntries([input,'src/game/collision.js','src/scene-events.js','tools/compare_level12_carry.mjs'].map(p=>[p,sha(fs.readFileSync(p))])),results:cases};
fs.writeFileSync(output,JSON.stringify(result,null,2)+'\n',{flag:'wx'});console.log(JSON.stringify({...result,sources:undefined,results:undefined}));
