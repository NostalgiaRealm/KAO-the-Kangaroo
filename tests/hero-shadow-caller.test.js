import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {Texture} from 'three';
import {heroShadowState,createNativeShadows} from '../src/shadows.js';

const read=name=>JSON.parse(fs.readFileSync(new URL(`../evidence/native/${name}`,import.meta.url),'utf8'));
const leave=read('player-leave-emulated.json');
const rides=read('footprint-vehicle-hidden-entry-native-20261026-b.json');
const makePlayer=()=>({floorPlane:[0,1,0,-5],leave:{renderScale:1},vehicles:{active:null},
  get world(){throw new Error('The ordinary shadow must not query the world.');},
  get position(){throw new Error('The caller must retain the supplied displayed position.');}});
async function withHero(fn){
  const shadows=await createNativeShadows(async()=>new Texture());
  try{await fn(shadows.hero());}finally{shadows.dispose();}
}

test('ordinary shadow retains its cached plane and supplied displayed position without a floor query',()=>{
  const player=makePlayer(),position=[10,100,20],plane=player.floorPlane;
  const state=heroShadowState(player,{position,visible:true});
  assert.strictEqual(state.position,position);
  assert.strictEqual(state.plane,plane);
  assert.equal(state.scale,1);
  assert.equal(state.visible,true);
  // Look/body/angel visibility remains owned by the existing caller.
  assert.equal(heroShadowState(player,{position,visible:false}).visible,false);
  assert.strictEqual(player.floorPlane,plane);
});

test('supplied Level10 and EXTRA attached nonhidden controls suppress the hero shadow',async()=>{
  const selected=rides.cases.filter(c=>c.branch==='miss');
  assert.deepEqual(selected.map(c=>c.scene).sort(),['extra','level.10']);
  await withHero(hero=>{
    for(const c of selected){
      const native=c.rows[156].native;
      assert.equal(native.attached,true);assert.equal(native.bodyAlpha,255);assert.equal(native.deathMode,0);
      const player=makePlayer(),position=[10,100,20];
      player.vehicles.active={sourceOffset:c.selectedOwner.sourceOffset};
      const attached=heroShadowState(player,{position,visible:true});
      assert.equal(attached.visible,false,c.scene);hero.update(attached);assert.equal(hero.mesh.visible,false,c.scene);
      player.vehicles.active=null;
      const detached=heroShadowState(player,{position,visible:true});
      assert.equal(detached.visible,true,c.scene);hero.update(detached);assert.equal(hero.mesh.visible,true,c.scene);
    }
  });
});

test('retained original leave scales reach actual shadow geometry at radii24,12,0',async()=>{
  const half=leave.movement.find(c=>c.state===2&&c.duration===124&&c.elapsed===61);
  const end=leave.movement.find(c=>c.state===2&&c.duration===124&&c.elapsed===123);
  const ordinary=leave.movement.find(c=>c.state===0);
  assert.equal(ordinary.native.scale,1);assert.equal(half.native.scale,.5);assert.equal(end.native.scale,0);
  await withHero(hero=>{
    const player=makePlayer(),position=[10,100,20];
    for(const [sample,radius]of [[ordinary,24],[half,12],[end,0]]){
      player.leave.renderScale=sample.native.scale;
      const state=heroShadowState(player,{position,visible:true});
      assert.equal(state.scale,sample.native.scale);hero.update(state);
      const vertices=hero.mesh.geometry.getAttribute('position').array;
      assert.deepEqual([...vertices],[10+radius,6,20-radius,10+radius,6,20+radius,10-radius,6,20+radius,10-radius,6,20-radius]);
    }
  });
});

test('reset-null and zero NoGravity planes hide the retry-position draw until a valid cached plane exists',async()=>{
  await withHero(hero=>{
    const player=makePlayer(),retainedPosition=[400,500,600];
    player.retryPresentation={position:{x:400,y:500,z:600}};
    for(const plane of [null,undefined,[0,0,0,0]]){
      player.floorPlane=plane;
      const state=heroShadowState(player,{position:retainedPosition,visible:true});
      assert.strictEqual(state.position,retainedPosition);assert.strictEqual(state.plane,plane);
      hero.update(state);assert.equal(hero.mesh.visible,false);
    }
    player.floorPlane=[0,1,0,-5];hero.update(heroShadowState(player,{position:retainedPosition,visible:true}));
    assert.equal(hero.mesh.visible,true);
    assert.deepEqual([...hero.mesh.geometry.getAttribute('position').array],[424,6,576,424,6,624,376,6,624,376,6,576]);
  });
});
