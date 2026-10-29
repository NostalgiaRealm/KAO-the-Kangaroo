import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
import {NativeObjectStates} from '../src/object-state.js';

const read=p=>JSON.parse(fs.readFileSync(p));
const hash=p=>createHash('sha256').update(fs.readFileSync(p)).digest('hex');
const native=read('evidence/native/floor-dispatch-maximum-original-20261026-b.json');
const scenePath='public/assets/scenes/level.01.json',scene=read(scenePath);
function world(){return new TriangleWorld(scene.collisions.filter(p=>p.kind==='static'),256,{objectStates:new NativeObjectStates(scene,{difficulty:2})});}
const prepared=q=>({x:q.nativePosition[0],y:q.nativePosition[1],z:-q.nativePosition[2]});

test('PD023 complete static Level1 floor query matches all four original dispatcher controls',()=>{
 for(const path of[scenePath,'extracted/world/level.01/map-win.bin','recovered-source/inputs/installed-kao.exe/kao.exe'])assert.equal(hash(path),native.inputs[path]);
 const actual=world();assert.equal(native.owners.length,137);assert.equal(scene.collisions.filter(p=>p.kind==='static').reduce((n,p)=>n+p.polygons.length,0),2539);
 for(const owner of native.owners){assert.equal(actual.objectStates.get(owner.sourceOffset).runtimeFlags,owner.runtimeFlags);assert.ok(owner.preparedBoundsEqual);}
 for(const q of native.cases){
  const hit=actual.floorAt(prepared(q),{above:q.above,objectMask:q.objectMask});
  assert.equal(!!hit,q.accepted,q.name);
  if(hit){assert.equal(hit.y,q.height,q.name);assert.equal(hit.object,q.selected.owner,q.name);assert.equal(hit.category,q.category,q.name);assert.equal(hit.support,null);}
 }
});

test('PD023 caller controls retain masks, ignored owners, slope, below range and infinite maximum',()=>{
 const actual=world(),q=native.cases.find(c=>c.name==='candidate-below-one-ulp'),p=prepared(q),options={above:50,objectMask:9};
 const hit=actual.floorAt(p,options);assert.equal(hit.object,4850);
 assert.equal(actual.floorAt(p,{...options,ignoreOwner:4850}),null);
 const state=actual.objectStates.get(4850);state.runtimeFlags|=1;assert.equal(actual.floorAt(p,options),null);state.runtimeFlags&=~1;
 assert.equal(actual.floorAt(p,{...options,minimumNormal:1}),null);
 assert.equal(actual.floorAt({...p,y:hit.y+2},{...options,below:1}),null);
 assert.equal(actual.floorAt(p,{...options,above:Infinity}).object,4850);
 //ABI-derived float argument conversion, separate from the four native cases.
 //These perturbations round back to the exact retained float32 call inputs.
 assert.equal(actual.floorAt({...p,y:p.y+1e-8},{...options,above:50+1e-8}).y,hit.y);
});
