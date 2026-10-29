import test from 'node:test';
import assert from 'node:assert/strict';
import {NativeCamera} from '../src/game/camera.js';
import {nativeSin,nativeCos} from '../src/game/native-trig.js';
import {nativeAdd} from '../src/game/native-float.js';
const f=Math.fround;
//4275e5-42761a: FLD table; FMUL distance; FADD/FSUBR player axis.
test('follow-camera candidates use the native table and PC24 product/sum',()=>{
  const candidate=NativeCamera.prototype.candidatePosition;
  for(const yaw of [0,7,1000,16384,20001,40000,65535])for(const distance of [f(228),f(301.25)]){
    const p={x:f(-5123.37),y:f(17.5),z:f(812.06)},c=candidate.call({},p,yaw,f(90),distance);
    assert.equal(c.x,nativeAdd(p.x,f(nativeSin(yaw)*distance)));assert.equal(c.z,nativeAdd(p.z,-f(nativeCos(yaw)*distance)));
  }
});
