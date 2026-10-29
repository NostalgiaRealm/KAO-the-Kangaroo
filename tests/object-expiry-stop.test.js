import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeObjectStates} from '../src/object-state.js';
//4aac79-4aacae: (T-activated)*rate > 500 hides, clears activation and stops.
test('activation expiry reports the expiring owner once',()=>{
  const o=new NativeObjectStates({objectStates:[{id:3,object:'m',name:'m',kind:'moving',flags:0x8202}]});
  assert.equal(o.activate(3,{tick:100}),true);
  assert.deepEqual(o.update(600),[]);
  assert.deepEqual(o.update(604).map(s=>s.id),[3]);assert.equal(o.get(3).activatedTick,-1);
  assert.deepEqual(o.update(608),[]);
});
test('scene update stops expired owners and skips difficulty-excluded owners',()=>{
  const s=fs.readFileSync(new URL('../src/scene-events.js',import.meta.url),'utf8');
  assert.match(s,/if\(owner\)owner\.playing=false;/);
  assert.match(s,/if\(object\.flags&this\.scene\.difficulty\) object\.motion\.step\(tick\)/);
  assert.match(s,/actor\.playing&&!\(actor\.flags&0x2000\)&&\(actor\.flags&this\.scene\.difficulty\)/);
});
