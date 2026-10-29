import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';
import {TriangleWorld} from '../src/game/collision.js';
import {captureNativePlayerArchive, restoreNativePlayerArchive} from '../src/game/player-archive.js';

const read=p=>fs.readFileSync(new URL(`../${p}`,import.meta.url),'utf8');
const json=p=>JSON.parse(read(p));
const model=json('public/assets/models/charact/denis.win/output.bin.json');
const definition=read('public/assets/text/charact/denis.win/anim3.def');
const original=json('evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json');
const controls=json('evidence/native/footprint-hidden-entry-controls-20261026.json');
const scalarProof=json('evidence/native/player-reset-control-residual-source-review-20261026.json');
const expectedForward=scalarProof.initialForwardScalar.sourceProductFloat32;
const keys=['sourceAnimation','sourceFrame','animation','targetFrame','blendFrames','blendProgress'];
const selected=p=>Object.fromEntries(keys.map(k=>[k,p[k]]));

function player(position={x:0,y:100,z:0}) {
  return new NativePlayer(model,definition,{position,coordinateZ:-1,yawUnits:0});
}

for(const mode of ['constructor','reset','archive']) {
  test(`PD029 ${mode} clears the cache and restores source-defined directional scalars`,()=>{
    const p=player();
    if(mode!=='constructor') {
      const saved=captureNativePlayerArchive(p);
      // Dirty transient state only before the actual reset/archive operation.
      p.cachedControls={turn:317,forward:1.15,strafe:-.8};
      p.multipliers=[7,8,9,10];p.rootScale=11;
      if(mode==='archive')restoreNativePlayerArchive(p,saved);
      else p.reset(p.position,0,'enter');
    }
    assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0});
    assert.equal(p.rootScale,1);
    assert.equal(p.phase,0);
    // Exercise the existing cache API, rather than asserting its initializer
    // literal. No native held-turn runtime outcome is claimed by this check.
    const cases=[
      {flags:[],forward:0},
      {flags:['FORW'],forward:expectedForward},
      {flags:[],forward:0},
      {flags:['BACK','STRR','TRNR'],forward:0},
      {flags:['FORW','STRL','TRNL'],forward:expectedForward},
    ];
    for(const c of cases) {
      p.sampledFlags=new Set(c.flags);
      const cache=p.refreshControlCache();
      assert.equal(cache.forward,c.forward,`${mode}: ${c.flags}`);
      assert.ok(cache.turn===0,`${mode}: initial turn is numerically zero`);
      assert.ok(cache.strafe===0,`${mode}: initial strafe is numerically zero`);
      assert.equal(p.phase,0,'sampling a cache does not advance local phase');
    }
  });
}

function finiteFloor(position) {
  const {x,y,z}=position,r=2048;
  return {sourceOffset:1,name:'controlled finite ordinary floor',kind:'static',
    positions:[x-r,y,z-r,x+r,y,z-r,x+r,y,z+r,x-r,y,z+r],
    indices:[0,2,1,0,3,2],polygons:[[0,3,2,1]],faceIndices:[0,0],types:[0,0],
    planes:[[0,1,0,-y],[0,1,0,-y]]};
}

for(const [scene,mode] of [['level.10','constructor'],['extra','reset']]) {
  test(`PD029 ${scene} ${mode} matches all156 saved original pre-admission positions and selector rows`,()=>{
    const source=original.cases.find(c=>c.scene===scene&&c.branch==='miss');
    const trace=controls.cases.find(c=>c.scene===scene&&c.branch==='miss');
    assert.equal(source.status,'complete');assert.equal(trace.status,'complete');
    const [x,y,z]=trace.initial.state.position,position={x,y,z};
    const world=new TriangleWorld([finiteFloor(position)]);
    const p=player(position);p.world=world;
    const effects=new NativePlayerEffects(p,{difficulty:2});
    if(mode==='reset') {
      p.cachedControls={turn:317,forward:1.15,strafe:-.8};p.multipliers=[7,8,9,10];p.rootScale=11;
      p.reset(position,0,'enter');
    }
    assert.deepEqual(p.cachedControls,{turn:0,forward:0,strafe:0});
    assert.equal(p.rootScale,1);
    for(const row of source.rows.filter(r=>r.tick<controls.admissionTick)) {
      assert.equal(p.tick,row.tick);
      const control=controls.controls[row.tick];assert.equal(control.tick,row.tick);
      // No vehicle/contact injection and no player writes after initialization.
      p.update({held:new Set(control.held)},{move:(from,to,actor,context)=>world.move(from,to,actor,{
        ...context,beforeFloorTail:(point,surface)=>{
          effects.applySurface({...surface,position:point});
          context.beforeFloorTail?.(point,surface);
        },
      })});
      const n=row.native,label=`${scene} ${mode} tick${row.tick}`;
      assert.deepEqual([p.position.x,p.position.y,-p.position.z],n.positionNative,`${label}: XYZ`);
      assert.deepEqual(selected(p),selected(n),`${label}: live selectors`);
      assert.deepEqual(selected(p.completedDraw),n.completedDraw,`${label}: retained selectors`);
      assert.deepEqual([p.phase,p.drawPhase,p.health,p.yawUnits],
        [n.phase,n.drawPhase,n.health,n.yawUnits],`${label}: phase/health/yaw`);
      assert.deepEqual([p.completedDraw.position.x,p.completedDraw.position.y,-p.completedDraw.position.z],
        n.retainedBodyPlacement.positionNative,`${label}: retained body position`);
      assert.equal(p.tick,row.tick+1);
    }
    assert.equal(p.tick,156);
  });
}
