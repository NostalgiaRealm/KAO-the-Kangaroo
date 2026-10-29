import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeCameraRelativeAdapter,nativeCameraRelativeDisplacement,flagsToNativeBits,applyNativeBits,cameraRelativeAllowsFollow,nativeAxis} from '../src/game/camera-relative-controls.js';

const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/camera-relative-adapter-emulated.json',import.meta.url)));
const SENTINEL=0x55;
test('PD097: 0046ba60 matches every original Unicorn call (bits, yaw, magnitude, sideways flag, latches)',()=>{
 let calls=0;
 for(const c of fixture.cases){
  let yaw=c.yaw??0,magnitude=-7,latches={FORW:SENTINEL,BACK:SENTINEL,TRNL:SENTINEL,TRNR:SENTINEL};
  for(const want of c.native){
   const r=nativeCameraRelativeAdapter(c.bits,{enabled:!!(c.enabled??1),x:c.x??0,y:c.y??0,invertY:!!c.invertY,cameraYaw:c.cameraYaw??0,yaw,look:!!c.look,
    anchored:[fixture.animations.push,fixture.animations.edgeHang].includes(c.animation),forwardSpeed:Math.fround(c.forwardSpeed??.0023),backwardSpeed:Math.fround(c.backwardSpeed??0),turnSpeed:Math.fround(c.turnSpeed??0)});
   yaw=r.yaw;if(r.magnitude!==null)magnitude=r.magnitude;if(r.latches)latches=r.latches;
   assert.equal(r.bits>>>0,want.bits>>>0,`${c.name} bits`);assert.equal(yaw,want.yaw,`${c.name} yaw`);
   assert.equal(magnitude,Math.fround(want.magnitude),`${c.name} magnitude`);
   assert.equal(r.strongSideways,want.strongSideways,`${c.name} strongSideways`);
   assert.deepEqual(latches,want.latches,`${c.name} latches`);
   if(want.displacement){const d=nativeCameraRelativeDisplacement(Math.fround(c.forwardSpeed),magnitude);assert.equal(d.turn,want.displacement.turn);assert.equal(d.forward,Math.fround(want.displacement.forward));assert.equal(d.strafe,Math.fround(want.displacement.strafe));}
   calls++;
  }
 }
 assert.equal(calls,2149);
});
test('PD097: bit and flag conversions, follow gate and axis scaling',()=>{
 const flags=new Set(['FORW','TRNL','JUMP','STOP']);assert.equal(flagsToNativeBits(flags),0x43);
 applyNativeBits(flags,0x04);assert.deepEqual([...flags].sort(),['BACK','JUMP','STOP']);
 assert.equal(cameraRelativeAllowsFollow({active:true,follow:true,idleSamples:20,strongSideways:0}),false);
 assert.equal(cameraRelativeAllowsFollow({active:true,follow:true,idleSamples:21,strongSideways:0}),true);
 assert.equal(cameraRelativeAllowsFollow({active:true,follow:true,idleSamples:0,strongSideways:1}),true);
 assert.equal(cameraRelativeAllowsFollow({active:false,follow:true,idleSamples:0,strongSideways:0}),true);
 assert.equal(nativeAxis(.1,.2),0);assert.equal(nativeAxis(.6,.2),500);assert.equal(nativeAxis(-1,.2),-1000);assert.equal(nativeAxis(NaN,.2),0);
});
