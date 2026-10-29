import test from'node:test';import assert from'node:assert/strict';import fs from'node:fs';
import{prepareNativeCameraPath,parseNativeCameraPaths,sampleNativeCameraPath,NativeScriptedCamera,nativeCameraOriginPosition}from'../src/game/scripted-camera.js';import{NativeCamera}from'../src/game/camera.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/scripted-camera-emulated.json',import.meta.url))),point=a=>Object.fromEntries(['x','y','z'].map((k,i)=>[k,a[i]]));
const player=(position=[0,0,0])=>({position:point(position),yawUnits:0,tick:0,health:100,lookEligible:true,cameraInvertY:0});
test('all4 shipped camera paths reproduce original tangent construction and36 key samples exactly',()=>{
 for(const c of fixture.paths){const path=prepareNativeCameraPath(c.name,c.keys);assert.deepEqual(path.nodes.map(n=>[...n.position,...n.incoming,...n.outgoing]),c.nativeKeys);for(const s of c.samples)assert.deepEqual(sampleNativeCameraPath(path,s.time),s.position);
 const parsed=parseNativeCameraPaths(fs.readFileSync(c.source,'utf8')).find(p=>p.name===c.name.toLowerCase());assert.deepEqual(parsed,path);}
});
test('160 original path-follow samples preserve attach half-key, saved time0.1, distance search, yaw and path-end detachment',()=>{
 let active=0;for(const c of fixture.paths){const path=prepareNativeCameraPath(c.name,c.keys),camera=new NativeScriptedCamera([path]);camera.attach(null,point(c.heroAtAttach));assert.equal(camera.time,c.attached.time);assert.equal(camera.distance,c.attached.distance);assert.deepEqual(camera.point,c.attached.point);let yaw=0;
 for(const s of c.steps){const output=camera.update(point(s.hero),point(s.hero),yaw);if(output)yaw=output.endpointYaw;assert.equal(camera.active!==null,s.native.active);assert.equal(camera.time,s.native.time);assert.deepEqual(camera.point,s.native.point);assert.equal(yaw,s.native.endpointYaw);if(s.native.active)active++;}}
 assert.equal(active,113);
});
test('9 original origin-position resets preserve native trigonometry, current distance+16 and origin height',()=>{
 for(const c of fixture.origins){const state=nativeCameraOriginPosition(point(c.hero),point(c.point),point(c.base),c.distance);assert.deepEqual(Object.values(state.endpoint),c.native.endpoint);for(const key of['currentYaw','endpointYaw','smoothYaw','currentHeight','currentDistance','currentAngle'])assert.equal(state[key],c.native[key]);assert.equal(state.configAngle,c.native.targetAngle);}
});
test('12 original script-control cases match follow-angle compensation, conditional invertY and Home latch',()=>{
 for(const c of fixture.controls){const p=player(),camera=new NativeCamera(p,{}, {cameraRelativeControls:!!c.relative});p.yawUnits=c.yaw;camera.follow=!!c.follow;camera.currentAngle=10000;camera.configAngle=15000;
 for(const[method,args]of[['vcamerafollowangle',[!c.follow]],['vcamerainverty',[true]],['vforcecamerahome',[]]])camera.resolve({method,args})();
 assert.deepEqual({follow:Number(camera.follow),currentAngle:camera.currentAngle,targetAngle:camera.configAngle,invertY:p.cameraInvertY,forceHome:Number(camera.forceHome)},c.native);}
});
test('scripted camera uses native path without collision search, reflects once and preserves checkpoint/replay path state',()=>{
 const c=fixture.paths.find(p=>p.source.includes('level.06')),p=player(c.heroAtAttach.map((v,i)=>i===2?-v:v)),camera=new NativeCamera(p,{}, {coordinateZ:-1,paths:fs.readFileSync(c.source,'utf8'),isSafe:()=>{throw Error('ordinary search during path');}});
 camera.resolve({method:'vcameraattachpath1',args:[c.name]})();p.position=point(c.steps[0].hero.map((v,i)=>i===2?-v:v));camera.update({},p,{tick:0});assert.deepEqual(Object.values(camera.endpoint),c.steps[0].native.endpoint);assert.equal(camera.smoothYaw,c.steps[0].native.endpointYaw);assert.equal(camera.position.z,-camera.smooth.z);
 const saved=camera.snapshot();camera.resolve({method:'vcameradetachpath',args:[]})();assert.equal(camera.scripted.active,null);camera.restore(saved);assert.deepEqual(camera.snapshot(),saved);
 p.fallTicks=1;camera.update({},p,{tick:1});assert.equal(camera.scripted.active,null);
});
test('zone OriginPos references use prepared AABB center and copy source endpoint into smoothing',()=>{
 const p=player([100,20,-200]),camera=new NativeCamera(p,{}, {coordinateZ:-1,zones:[{name:'area',min:[300,40,-500],max:[500,100,-300]}]});const expected=nativeCameraOriginPosition(camera.toNative(p.position),{x:400,y:70,z:400},camera.originBase,camera.distance);
 assert.equal(camera.resolve({method:'vcameraoriginpos',args:[{reference:'z_area'}]})(),true);assert.deepEqual(camera.endpoint,expected.endpoint);assert.deepEqual(camera.smooth,expected.endpoint);assert.equal(camera.currentAngle,0);assert.equal(camera.configAngle,0);
});
