import test from 'node:test';
import assert from 'node:assert/strict';
import { NativeObjectStates, nativeObjectFlags, strictBoundsOverlap } from '../src/object-state.js';
const box = { min: [0, 0, 0], max: [10, 10, 10] };
test('native source flags map separately from difficulty and visibility', () => {
  assert.equal(nativeObjectFlags(15), 0);
  assert.equal(nativeObjectFlags(2 | 0x20 | 0x1000 | 0x4000 | 0x2000), 23);
  assert.equal(nativeObjectFlags(1), 32);
  assert.equal(nativeObjectFlags(0x40 | 2), 0);
});
test('visible and collide queries preserve native independent fields', () => {
  const mesh = { visible: true }, states = new NativeObjectStates({ objectStates: [{ id: 10, object: 'x_rock', flags: 0x42, bounds: box }] }, { getMeshes: () => [mesh] });
  const run = (method, ...args) => states.resolve({ object: 'x_rock', method, args })();
  assert.equal(mesh.visible, false); assert.equal(run('bcollide'), true);
  run('vvisible', true); assert.equal(mesh.visible, true);
  run('vcollide', false); assert.equal(run('bcollide'), false); assert.equal(mesh.visible, true);
  const saved = states.capture(); run('vvisible', false); run('vcollide', true); states.restore(saved);
  assert.equal(mesh.visible, true); assert.equal(run('bcollide'), false);
  states.get(10).heroHit=true; const hitSaved=states.capture(); states.get(10).heroHit=false; states.restore(hitSaved); assert.equal(states.get(10).heroHit,true);
  states.restore(saved); assert.equal(states.get(10).heroHit,false);
});
test('zone overlap is strict; zone hide does not change bVisible or bCollide', () => {
  let enemies;
  const states = new NativeObjectStates({ zones: [{ name: 'room', ...box }], objectStates: [
    { id: 1, object: 'x_inside', flags: 2, bounds: box },
    { id: 2, object: 'x_touch', flags: 2, bounds: { min: [10, 0, 0], max: [20, 10, 10] } },
    { id: 3, object: 'a_hidden', flags: 0x42 },
  ] }, { getBounds: s => s.id === 3 ? box : s.bounds, enableEnemiesInZone: (z, value) => { enemies = [z.name, value]; } });
  states.resolve({ object: 'z_room', method: 'venableobjects', args: [0] })();
  assert.equal(states.isVisible(1), false); assert.equal(states.isCollidable(1), true); assert.equal(states.collisionEnabled(1), false);
  assert.equal(states.resolve({ object: 'x_inside', method: 'bvisible' })(), true);
  assert.equal(states.get(2).zoneHidden, false); assert.deepEqual(enemies, ['room', false]);
  states.enableZone(box, true); assert.equal(states.isVisible(1), true); assert.equal(states.isVisible(3), false);
  assert.equal(strictBoundsOverlap(box, { min: [10, 0, 0], max: [11, 1, 1] }), false);
});
test('hero stand latch survives disabled collision and is consumed only by a successful query', () => {
  const states = new NativeObjectStates({objectStates:[{id:1,object:'x_floor',flags:2,bounds:box}]});
  const state = states.get(1), stand = states.resolve({object:'x_floor',method:'bherostand'});
  states.markHeroStand(1); state.runtimeFlags|=1; assert.equal(stand(),false); assert.equal(state.heroStand,true);
  state.runtimeFlags&=~1; assert.equal(stand(),true); assert.equal(stand(),false);
  state.activatedTick=10; states.markHeroStand(1); assert.equal(stand(),false);
  state.activatedTick=-1; states.markHeroStand(1); const saved=states.capture(); stand(); states.restore(saved); assert.equal(stand(),true);
});
test('original attack/stand/script explosion gates, collision removal and scaled500tick expiry',()=>{
  const states=new NativeObjectStates({objectStates:[{id:1,object:'x_crate',kind:'static',flags:2|0x200|0x8000|0x400,bounds:box}]});const s=states.get(1);
  states.resolve({object:'x_crate',method:'venabledexplode',args:[false]})();assert.equal(states.activate(1,{flags:0x200,tick:10}),false);
  states.resolve({object:'x_crate',method:'venabledexplode',args:[true]})();assert.equal(states.activate(1,{flags:0x200,tick:12}),true);assert.equal(states.isCollidable(1),false);assert.equal(s.visible,true);assert.equal(s.activatedTick,12);
  const saved=states.capture();states.update(512);assert.equal(s.visible,true);states.update(516);assert.equal(s.visible,false);states.restore(saved);assert.equal(s.activatedTick,12);assert.equal(s.visible,true);
  assert.equal(states.activate(1,{flags:0x400,tick:20}),false);states.restore([[1,{activatedTick:-1,visible:true,runtimeFlags:0}]]);states.update(1000);
  states.resolve({object:'x_crate',method:'vexplode',args:[100100,200050]})();assert.equal(s.explosion.rate,.5);assert.equal(s.explosion.gravity,Math.fround(.2));states.update(2000);assert.equal(s.visible,true);states.update(2004);assert.equal(s.visible,false);
});

test('explosion completion latch appears only after500ticks and once-query consumes without reviving geometry',()=>{
  const s=new NativeObjectStates({objectStates:[{id:1,object:'x_box',name:'box',kind:'static',flags:2,bounds:{min:[0,0,0],max:[1,1,1]}}]});
  const query=method=>s.resolve({object:'x_box',method,args:[]})();
  s.activate(1,{tick:0});assert.equal(query('bexplode'),true);assert.equal(query('bexploded'),false);
  s.update(500);assert.equal(query('bexplode'),true);s.update(504);assert.equal(query('bexplode'),false);assert.equal(query('bexploded'),true);
  const saved=s.capture();assert.equal(query('bexplodedonce'),true);assert.equal(query('bexplodedonce'),false);assert.equal(s.get(1).visible,false);
  s.restore(saved);assert.equal(query('bexplodedonce'),true);
});
