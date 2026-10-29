import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Mesh,BufferGeometry,Float32BufferAttribute,MeshBasicMaterial} from 'three';
import {ModelAnimation,poseBlendedModel,flushPendingPoses} from '../src/animation.js';

// PD093: proxy display poses are deferred until read or drawn. Results, and the
// geometry version used for change detection, must equal an immediate pose.
const data=JSON.parse(fs.readFileSync('public/assets/models/objects/tasciag/output.bin.json'));
const make=()=>{const g=new BufferGeometry();g.setAttribute('position',new Float32BufferAttribute(new Float32Array(data.mesh.sourceIndices.length*3),3));const mesh=new Mesh(g,new MeshBasicMaterial());return {mesh,animation:new ModelAnimation(data,mesh)};};
const immediate=(motion,s,t,w)=>{const v=new Float32Array(data.objects.reduce((n,o)=>n+o.vertexCount*3,0));poseBlendedModel(data,motion,s,motion,t,w,v);
  const out=new Float32Array(data.mesh.sourceIndices.length*3);data.mesh.sourceIndices.forEach((x,i)=>{out[i*3]=v[x*3];out[i*3+1]=v[x*3+1];out[i*3+2]=v[x*3+2];});return {v,out};};
const position=m=>m.geometry.getAttribute('position');

test('PD093: deferred proxy poses equal immediate poses when read, and keep the version count',()=>{
 const {mesh,animation}=make(),motion=animation.motion,count=motion.frameCount;assert.ok(count>1);
 const poses=[[0,1,0],[0,1,.25],[0,1,.5],[1,(2%count),.75],[1,(2%count),.75]];
 let version=position(mesh).version;
 for(const[s,t,w]of poses){animation.poseFrames(s,t,w);}
 // Four distinct poses bump the version four times; the repeated one does not.
 assert.equal(position(mesh).version,version+4);
 const last=immediate(motion,1,2%count,.75);
 assert.deepEqual(Array.from(animation.vertices),Array.from(last.v),'vertices getter computes the latest pose');
 assert.deepEqual(Array.from(position(mesh).array),Array.from(last.out),'and writes the geometry');
 assert.equal(position(mesh).version,version+4,'flushing does not bump again');
 // flushPendingPoses resolves every pending animation before drawing.
 const other=make();other.animation.poseFrames(0,1,.5);flushPendingPoses();
 assert.deepEqual(Array.from(position(other.mesh).array),Array.from(immediate(other.animation.motion,0,1,.5).out));
 assert.equal(other.animation.pendingPose,null);
});

test('PD093: apply and blend overwrite a pending pose; set keeps it',()=>{
 const a=make();a.animation.poseFrames(0,1,.5);const before=position(a.mesh).version;a.animation.apply(1);
 const posed=new Float32Array(a.animation.vertices.length);poseBlendedModel(data,a.animation.motion,1,a.animation.motion,1,0,posed);
 assert.deepEqual(Array.from(a.animation.vertices),Array.from(posed));assert.equal(position(a.mesh).version,before+1);
 const b=make(),name=b.animation.motion.name;b.animation.poseFrames(0,1,.5);b.animation.set(name,0);
 assert.deepEqual(Array.from(b.animation.vertices),Array.from(immediate(b.animation.motion,0,1,.5).v),'set() keeps the posed vertices, as before');
});
