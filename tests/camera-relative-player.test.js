import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {nativeCameraRelativeAdapter} from '../src/game/camera-relative-controls.js';

// PD097 integration: the original adapter drives the ordinary player tick.
const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8');
const model=JSON.parse(read('public/assets/models/charact/denis.win/output.bin.json')),definition=read('decoded/charact/denis.win/anim3.def');
const floor={move:(_from,to)=>({position:{...to,y:0},floorHeight:0})};
function run(p,ticks,held=[],{axes={x:0,y:0},cameraYaw=0}={}){
 p.cameraYaw=()=>cameraYaw;const input={held:new Set(held),pressed:new Set(),released:new Set(),axes};
 for(let i=0;i<ticks;i++)p.update(input,floor);return p;
}
const make=relative=>new NativePlayer(model,definition,{position:{x:0,y:0,z:0},yawUnits:0x3000,initialAnimation:'stop',coordinateZ:-1,cameraRelativeControls:relative});
const angle=(a,b)=>Math.abs((((a-b)&65535)<<16)>>16);

test('PD097: Up runs away from the camera; Right runs to camera-right; tank mode keeps turning semantics',()=>{
 for(const [held,axes,expected] of [[['forward'],{x:0,y:0},(0x8000-0x2000)&65535],[['turnRight'],{x:0,y:0},(0x8000+0x4000-0x2000)&65535],[[],{x:-1000,y:0},(0x8000-0x4000-0x2000)&65535]]){
  const p=make(true),start={...p.position};run(p,400,held,{axes,cameraYaw:0x2000});
  assert.equal(p.cameraRelativeActive,true);
  assert.ok(angle(p.yawUnits,expected)<=10,`${held} ${JSON.stringify(axes)} yaw ${p.yawUnits} expected ${expected}`);
  assert.ok(Math.hypot(p.position.x-start.x,p.position.z-start.z)>100,'Kao runs in the camera-relative direction');
  assert.equal(p.cachedControls.turn,0);assert.equal(p.cachedControls.strafe,0);
 }
 const tank=make(false);run(tank,400,['turnRight'],{cameraYaw:0x2000});
 assert.equal(tank.cameraRelativeActive,false);
 assert.ok(Math.hypot(tank.position.x,tank.position.z)<1,'tank TRNR turns in place');assert.notEqual(tank.yawUnits,0x3000);
});

test('PD097: steering is deterministic; Look bypasses it; reset clears the mode state',()=>{
 const p=make(true);run(p,8,['forward'],{cameraYaw:0x9000});
 const q=make(true);run(q,8,['forward'],{cameraYaw:0x9000});
 assert.equal(q.yawUnits,p.yawUnits);assert.notEqual(p.yawUnits,0x3000);
 const look=make(true),start={...look.position};run(look,80,['forward','look'],{cameraYaw:0x9000});
 assert.equal(look.yawUnits,0x3000,'Look bypasses the adapter');assert.equal(look.cameraRelativeMagnitude,0);
 look.reset({x:0,y:0,z:0});assert.equal(look.cameraRelativeIdleSamples,0);assert.equal(look.cameraRelativeActive,false);
 const one=nativeCameraRelativeAdapter(2,{cameraYaw:0x9000,yaw:0x3000,forwardSpeed:.0023});assert.equal(one.bits,2);assert.ok(one.yaw!==0x3000);
});

test('PD097: ice inertia and vehicles fall back to the original controls; idle samples gate camera follow',()=>{
 const p=make(true);p.iceInertiaActive=true;run(p,1,['forward']);assert.equal(p.cameraRelativeActive,false);
 const idle=make(true);run(idle,4*22);assert.ok(idle.cameraRelativeIdleSamples>20);
 run(idle,4,['forward']);assert.equal(idle.cameraRelativeIdleSamples,0);
});
