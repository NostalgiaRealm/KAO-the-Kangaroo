import test from 'node:test';import assert from 'node:assert/strict';import fs from 'node:fs';
import {NativeEnvironmentEffects} from '../src/game/environment-effects.js';
const fixtures=JSON.parse(fs.readFileSync(new URL('../evidence/native/environment-emulated.json',import.meta.url)));
for(const c of fixtures.cases)test(`original environment x86: ${c.name}`,()=>{
 const manager=new NativeEnvironmentEffects({coordinateZ:1}),id=manager.spawnEmitter(c);
 if(c.classId===29){assert.deepEqual(Object.values(manager.wind),c.native);return;}
 const group=manager.groups.get(id);
 for(let i=0;i<c.native.length;i++){manager.update(i*4+3);const n=c.native[i];assert.equal(group.age,n.age);assert.equal(group.radius,n.radius);assert.deepEqual(group.color,n.color);assert.equal(!manager.groups.has(id),n.removed);}
 const snapshot=manager.capture();manager.update(c.native.length*4+3);const after=manager.capture();manager.restore(snapshot);manager.update(c.native.length*4+3);assert.deepEqual(manager.capture(),after);
});
