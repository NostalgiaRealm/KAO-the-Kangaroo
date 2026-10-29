import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeLasers} from '../src/game/lasers.js';
import {nativeLaserVertices,nativeLaserUVs} from '../src/laser-visuals.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/lasers-emulated.json',import.meta.url)));
for(const c of fixture.cases)test(`original laser x86 geometry, phase and contact: ${c.name}`,()=>{
 const lasers=new NativeLasers({coordinateZ:1,random:{range:()=>c.age}});lasers.spawnEmitter({name:c.name,min:c.origin,max:c.target,flags:Number(c.rotating),param2:0});
 const p={position:Object.fromEntries(['x','y','z'].map((k,i)=>[k,(c.player||[10000,10000,10000])[i]])),health:100,config:{},yawUnits:0};
 const b=[...lasers.beams.values()][0];for(let i=0;i<c.native.length;i++){
   lasers.update(i*4+3,p);const n=c.native[i];assert.equal(b.phase,n.phase);assert.equal(b.age,n.age);
   nativeLaserVertices(b.origin,b.renderTarget,1).forEach((v,k)=>assert.ok(Math.abs(v-n.vertices.flat()[k])<.0002,`batch${i},component${k}: ${v} vs ${n.vertices.flat()[k]}`));
   assert.equal(lasers.events.filter(e=>e.type==='laser-contact').length,n.damage.length,`damage batch${i}`);
   if(n.faces.length){const order=[0,2,1,2,3,1,4,6,5,6,7,5],uv=[];
     for(let face=0;face<4;face++)for(let j=0;j<3;j++){const row=n.faces.find(row=>row[0]===face),index=order[face*3+j],offset=[row[1],row[4],row[7]].indexOf(index)*3+2;uv.push(row[offset]/256,1-row[offset+1]/256);}
     assert.deepEqual(nativeLaserUVs(b.uvPhase),uv);
   }
 }
});
test('laser state survives restore and destroys only source-destroyable enemy records',()=>{
 const l=new NativeLasers({coordinateZ:1});l.spawnEmitter({min:[-100,64,0],max:[100,64,0],param2:1,flags:0,name:'beam'});
 const actors=[{position:{x:0,y:32,z:0},state:1,destroyable:1},{position:{x:0,y:32,z:0},state:1,destroyable:0}];l.update(3,null,{actors});assert.equal(actors[0].state,5);assert.equal(actors[0].noRespawn,true);assert.equal(actors[1].state,1);
 const snapshot=l.capture();l.update(7);const expected=l.capture();l.restore(snapshot);l.update(7);assert.deepEqual(l.capture(),expected);
});
