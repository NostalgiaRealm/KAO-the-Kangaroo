import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {createHash} from 'node:crypto';
import {Object3D} from 'three';
import {NativeProxySoundBounds} from '../src/proxy-sound.js';
import {applyNativeProxyRotation} from '../src/proxy-transform.js';
import {poseModel} from '../src/animation.js';

const read=p=>JSON.parse(fs.readFileSync(p));
const capture=read('evidence/native/proxy-pose-arithmetic-original-20261026.json'),sample=capture.cases[0];
const bits=v=>new Uint32Array(new Float32Array([v]).buffer)[0];
const midpoint=b=>b.min.map((v,i)=>Math.fround(Math.fround(v+b.max[i])*.5));
const bounds=vertices=>{const b={min:[Infinity,Infinity,Infinity],max:[-Infinity,-Infinity,-Infinity]};for(const[x,y,z]of vertices)for(const[a,v]of[x,y,-z].entries()){b.min[a]=Math.min(b.min[a],v);b.max[a]=Math.max(b.max[a],v);}return b;};
const sameBits=(a,b)=>{for(const key of ['min','max'])assert.deepEqual(a[key].map(bits),b[key].map(bits));};
const before=fs.readFileSync('evidence/native/PD022-before-20261026/src/proxy-sound.js','utf8');
assert.equal(createHash('sha256').update(before).digest('hex'),'494d03625d10598af5bbbd70ff1e138fd79aff52cced73fc22d070d2729b615d');
const Previous=Function('poseModel',before.replace(/^import .*\n/gm,'').replace('export class','class')+'\nreturn NativeProxySoundBounds;')(poseModel);
function setup(){
  const placement=structuredClone({...sample.placement,name:sample.name}),data=read(sample.modelPath),mesh=new Object3D();
  assert.equal(createHash('sha256').update(fs.readFileSync(sample.modelPath)).digest('hex'),capture.inputs[sample.modelPath]);
  mesh.position.fromArray(placement.position);mesh.scale.setScalar(placement.scale);applyNativeProxyRotation(mesh,placement.rotationRaw);
  const actor={mesh,data,sourceOffset:placement.sourceOffset,flags:placement.flags|0x100000,frame:0,reverse:false,playing:true,animation:{motion:data.motions[0],name:data.motions[0].name}};
  return {actor,placement,actors:new Map([[sample.name,actor]])};
}

test('sound-bearing original callback raw initial and reset bounds and midpoint are bit exact',()=>{
  assert.equal(sample.scene,'level.03');assert.equal(sample.name,'tasciag1');assert.equal(sample.selected.weight,0);
  const {actor,actors,placement}=setup();assert.equal(actor.data.soundEvents.length,1);assert.equal(actor.data.soundEvents[0].frame,1);
  const cache=new NativeProxySoundBounds(actors,{placements:[placement]}),expected=bounds(sample.nativeWorldVertices);
  sameBits(cache.current.get(sample.name),expected);sameBits(cache.frameBounds(actor,actor.animation.motion,0,false),expected);
  assert.deepEqual(cache.position(sample.name).map(bits),midpoint(expected).map(bits));
  const initial=cache.capture();cache.refresh(0);
  assert.deepEqual(cache.current.get(sample.name),{min:expected.min.map(Math.floor),max:expected.max.map(Math.ceil)});
  const rounded=cache.capture();assert.notDeepEqual(initial,rounded);
  cache.resetNative();assert.deepEqual(cache.capture(),initial);cache.restore(rounded);assert.deepEqual(cache.capture(),rounded);
  cache.restore(undefined);assert.deepEqual(cache.capture(),rounded);cache.resetNative();assert.deepEqual(cache.capture(),initial);
});

test('audio canonical endpoint uses copied original placement without fractional display transforms',()=>{
  const {actor,actors,placement}=setup(),cache=new NativeProxySoundBounds(actors,{placements:[placement]}),expected=bounds(sample.nativeWorldVertices);
  placement.position[0]+=999;placement.rotationRaw[1]=0;placement.scale=10;
  actor.mesh.position.x+=123;actor.mesh.rotation.y+=.2;actor.mesh.scale.setScalar(2);
  sameBits(cache.frameBounds(actor,actor.animation.motion,0,false),expected);
  actor.mesh.geometry={attributes:{position:{array:new Float32Array([999,999,999])}}};
  sameBits(cache.frameBounds(actor,actor.animation.motion,0,false),expected);
});

test('missing invalid original placement and unsupported motion retain the preserved audio fallback',()=>{
  const options=[undefined,{placements:null},{placements:[null]},{placements:[]},
    p=>({placements:[{...p,sourceOffset:-1}]}),p=>({placements:[{...p,position:[0,NaN,0]}]}),
    p=>({placements:[{...p,rotationRaw:[0,0]}]}),p=>({placements:[{...p,scale:NaN}]}),p=>({placements:[{...p,flags:p.flags|0x2000}]})];
  for(const option of options){
    const {actor,actors,placement}=setup(),cache=new NativeProxySoundBounds(actors,typeof option==='function'?option(placement):option),old=new Previous(actors);
    for(const frame of [0,1,40])sameBits(cache.frameBounds(actor,actor.animation.motion,frame,false),old.frameBounds(actor,actor.animation.motion,frame,false));
    actor.mesh.position.x+=.125;sameBits(cache.frameBounds(actor,actor.animation.motion,0,false),old.frameBounds(actor,actor.animation.motion,0,false));
  }
  const {actor,actors,placement}=setup(),cache=new NativeProxySoundBounds(actors,{placements:[placement]}),old=new Previous(actors),unregistered=structuredClone(actor.animation.motion);
  sameBits(cache.frameBounds(actor,unregistered,1,false),old.frameBounds(actor,unregistered,1,false));
  actor.flags|=0x2000;assert.deepEqual(new NativeProxySoundBounds(actors,{placements:[placement]}).capture(),[]);
});
