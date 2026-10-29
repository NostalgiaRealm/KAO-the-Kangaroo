import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeObjectStates} from '../src/object-state.js';

const states=()=>new NativeObjectStates({objectStates:[{id:7,object:'box',name:'box',kind:'proxy',flags:0x8202}]});
//004abf20 omits +0x88/+0x1b4/+0x1b8; 004a8310 sets them to 0/1/1.
test('native-world restore returns non-archived object fields to their reset values',()=>{
  const o=states(),s=o.get(7);s.heroStand=true;s.enableAExplode=false;s.enableDExplode=false;s.activatedTick=12;
  const snapshot=o.capture();
  o.restore(snapshot,{nativeWorld:true});
  assert.deepEqual([s.heroStand,s.enableAExplode,s.enableDExplode,s.activatedTick],[false,true,true,12]);
  s.enableAExplode=false;o.restore(snapshot);assert.deepEqual([s.heroStand,s.enableAExplode],[true,false]);
});
test('native-world restore leaves animated and moving objects unreversed',()=>{
  const source=fs.readFileSync(new URL('../src/scene-events.js',import.meta.url),'utf8');
  assert.match(source,/if\(nativeWorld\)actor\.reverse=false;/);assert.match(source,/if\(nativeWorld\)object\.motion\.reverse=false;/);
});
