import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {NativeProxySoundBounds} from '../src/proxy-sound.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {SceneEvents} from '../src/scene-events.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/proxy-sound-center-emulated.json',import.meta.url)));
function setup(c){
 const p=c.proxy,data=JSON.parse(fs.readFileSync(new URL(`../public/assets/models/objects/${p.model.toLowerCase()}/output.bin.json`,import.meta.url))),mesh=new THREE.Object3D();
 mesh.name=p.name;mesh.position.fromArray(p.position);mesh.scale.setScalar(p.scale);applyNativeProxyRotation(mesh,p.rotationRaw);
 const actor={mesh,data,flags:p.flags,frame:0,reverse:false,playing:true,animation:{motion:data.motions[c.motionIndex],name:c.motion}};
 return {actor,actors:new Map([[p.name,actor]])};
}
const nativeBox=b=>({min:[b[0],b[1],-b[5]],max:[b[3],b[4],-b[2]]});
test('four shipped proxy motions reproduce354 original integer world AABBs and128 prior-bound selections',()=>{
 for(const c of fixture.cases){const {actor,actors}=setup(c),cache=new NativeProxySoundBounds(actors);
  for(const [frame,b]of c.bounds.entries())assert.deepEqual(cache.frameBounds(actor,actor.animation.motion,frame),nativeBox(b.short),c.scene+' '+frame);
  for(const s of c.selections){actor.frame=s.frame;actor.reverse=s.reverse;actor.flags=(c.proxy.flags&~0x200000)|(s.wrapBounds?0x200000:0);cache.refresh(s.priorPhase);
   assert.deepEqual(cache.current.get(c.proxy.name),nativeBox(s.selectedBounds));
   assert.deepEqual(cache.position(c.proxy.name),s.nativePosition.map((v,i)=>i===2?-v:v));
  }
 }
});
test('fresh/reset bounds remain raw; replay restores prior cache; native archive leaves it alone',()=>{
 const c=fixture.cases[0],{actor,actors}=setup(c),cache=new NativeProxySoundBounds(actors),fresh=cache.capture();
 const expected=nativeBox(c.bounds[0].raw),got=cache.current.get(c.proxy.name);
 for(const k of['min','max'])for(let i=0;i<3;i++)assert(Math.abs(got[k][i]-expected[k][i])<.001,'original raw initial bound');
 actor.frame=10;cache.refresh(3);const saved=cache.capture();assert.notDeepEqual(saved,fresh);
 actor.frame=22;cache.refresh(0);cache.restore(saved);assert.deepEqual(cache.capture(),saved);
 cache.restore(undefined);assert.deepEqual(cache.capture(),saved,'archive without bound fields leaves existing cache');
 cache.resetNative();assert.deepEqual(cache.capture(),fresh);
});
test('proxy sound runs on playing quartertick before scripts using previous bounds, even hidden',()=>{
 const c=fixture.cases[0],{actor,actors}=setup(c),cache=new NativeProxySoundBounds(actors),calls=[];
 actor.mesh.visible=false;actor.frame=8;cache.refresh(3);const prior=cache.position(c.proxy.name);
 const receiver={player:null,scene:{difficulty:2,sounds:{proxyAnimation:(id,model,state,tick)=>calls.push({id,state,tick})}},actors,moving:new Map(),proxySoundBounds:cache,
  pickupPopups:{update(){}},events:{update(){actor.frame=21;}},render(){}};
 SceneEvents.prototype.update.call(receiver,4,null);assert.equal(calls.length,1);assert.equal(calls[0].state.sourceFrame,9);assert.deepEqual(calls[0].state.position,prior);
 assert.notDeepEqual(cache.position(c.proxy.name),prior,'post-script bounds refresh');
 SceneEvents.prototype.update.call(receiver,5,null);assert.equal(calls.length,1,'subframe no cue');
 SceneEvents.prototype.update.call(receiver,8,null,{suspended:true});assert.equal(calls.length,1,'suspended no cue');
 actor.playing=false;SceneEvents.prototype.update.call(receiver,12,null);assert.equal(calls.length,1,'stopped no cue');
 actor.playing=true;actor.flags&=~2;SceneEvents.prototype.update.call(receiver,16,null);assert.equal(calls.length,1,'difficulty excluded no cue');
});
