/** Focused CPU checks for detached passive push geometry. No live runtime. */
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Matrix4} from 'three';
import {NativePushables} from '../src/game/pushables.js';
import {NativeObjectStates} from '../src/object-state.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativePlayerContacts} from '../src/game/player-contacts.js';
import {captureCampaignPushContext,validateCampaignPushContext,restoreCampaignPushContext,campaignPushTransforms} from './campaign_push_context.mjs';
const data=JSON.parse(fs.readFileSync('.local/reference/validated-D7-wt8RR-site/assets/scenes/level.12.json'));
function setup(){const objects=new NativeObjectStates(data),world=new TriangleWorld(data.collisions,256,{objectStates:objects});const scene={data,collisionWorld:world};scene.pushables=new NativePushables(data,{isCollidable:r=>objects.collisionEnabled(r.id),isBlocked:r=>world.pushableBlocked(r)});return{scene,world,objects};}
const source=setup(),r=[...source.scene.pushables.records.values()][0],checks=[];
r.offset=[37,0,-11];r.offset=r.offset.map(Math.fround);source.scene.pushables.apply(r);
r.offset[0]=Math.fround(37.00005);assert.equal(source.scene.pushables.apply(r),false); // Below native regeneration threshold.
source.world.polyhedra.scratch.set([4,1,4,0,1]);
const snap=captureCampaignPushContext(source.scene),copy=setup();restoreCampaignPushContext(copy.scene,snap);
assert.deepEqual(captureCampaignPushContext(copy.scene),snap);checks.push('exact offsets/appliedOffset/previousMatrix/scratch restoration');
const clone=copy.scene.pushables.records.get(r.id);assert.notDeepEqual(clone.offset,clone.appliedOffset);checks.push('subthreshold pending translation retained');
assert.deepEqual(validateCampaignPushContext(data,snap),[]);
for(const [field,value]of [['polyhedronScratch',[]],['records',[]]]){const bad=structuredClone(snap);bad[field]=value;assert(validateCampaignPushContext(data,bad).length);}
checks.push('incomplete scratch and missing authored record refused');
const moving=new Map([[123,{matrix:new Matrix4(),previousMatrix:new Matrix4(),flags:2}]]),before=clone.previousMatrix.toArray();
const warm=campaignPushTransforms(moving,copy.scene.pushables,{advancePrevious:false});assert.deepEqual(clone.previousMatrix.toArray(),before);assert(warm.has(123));
const tick=campaignPushTransforms(moving,copy.scene.pushables);assert.deepEqual(tick.get(r.id).previousMatrix.toArray(),before);assert.deepEqual(clone.previousMatrix.toArray(),clone.matrix.toArray());assert.notEqual(tick.get(r.id).previousMatrix,clone.previousMatrix);checks.push('warmup preserves carry; tick merge copies previous before advancing');
copy.world.setMotionTransforms(tick,2);const faces=copy.world.dynamic.filter(t=>t.sourceOffset===r.id);assert(faces.length>0&&faces.every(t=>t.enabled));checks.push('authored pushable triangles remain enabled');
const bound=copy.scene.pushables.records.get(r.id).bounds,center={x:(bound.min[0]+bound.max[0])/2,y:bound.max[1]+10,z:(bound.min[2]+bound.max[2])/2};
const support=copy.world.floorAt(center,{above:20});assert.equal(support?.object,r.id);checks.push('translated box remains a usable floor support');
// The generic planner deliberately does NOT pass its push controller into
// player contacts yet. Real face acquisition must retain the stop diagnostic.
const p={position:{x:20,y:0,z:0},yawUnits:16384,coordinateZ:1,tick:10,phase:1,grounded:true,sampledFlags:new Set(['FORW'])};
const contacts=new NativePlayerContacts(p,{objects:new Map([[5,{flags:15}]])});
const wall={sourceOffset:5,kind:'pushable',normal:{x:1,y:0,z:0},polygon:[{x:0,y:0,z:-50},{x:0,y:100,z:-50},{x:0,y:100,z:50},{x:0,y:0,z:50}],type:0x40};
contacts.process([{item:wall,mode:1,direction:{x:1,y:0,z:0}}]);assert(contacts.pending.has('push acquisition adapter'));checks.push('first face acquisition still stops instead of silently modeling a push');
console.log(JSON.stringify({scope:'Focused CPU-only detached passive-push checks; no earned movement, active push integration or native runtime claim.',checks},null,2));
