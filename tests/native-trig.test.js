import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import crypto from 'node:crypto';
import {nativeSin,nativeCos} from '../src/game/native-trig.js';
const captured=fs.readFileSync(new URL('../evidence/reference/native-sine-table.bin',import.meta.url));
test('native trig matches every captured original table value including its copied cosine quarter',()=>{
 assert.equal(captured.length,10240*4);
 assert.equal(crypto.createHash('sha256').update(captured).digest('hex'),'9b7e3d537cafbc7e5e13d1484e337bcd9395f797c9069363d311e854f1ba3703');
 for(let q=0;q<10240;q++)assert.equal(nativeSin(q*8),captured.readFloatLE(q*4),`sine index${q}`);
 for(let q=0;q<8192;q++)assert.equal(nativeCos(q*8),captured.readFloatLE((q+2048)*4),`cosine index${q}`);
});
test('all16-bit input angles retain exact cardinal values and original low-three-bit quantization',()=>{
 for(let units=0;units<65536;units++){
  const q=units>>>3;assert.equal(nativeSin(units),captured.readFloatLE(q*4));assert.equal(nativeCos(units),captured.readFloatLE((q+2048)*4));
 }
 assert.equal(nativeCos(16384),0);assert.equal(nativeSin(32768),0);
 assert.equal(nativeSin(-16384),-1);assert.equal(nativeCos(65536),1);
});
