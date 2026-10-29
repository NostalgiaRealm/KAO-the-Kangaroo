import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeCamera,nativeCameraHoleHeight} from '../src/game/camera.js';
import {nativeZoneRecord} from '../src/game/zone-types.js';

const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/camera-hole-zones-emulated.json',import.meta.url)));
const point=a=>({x:a[0],y:a[1],z:a[2]});
const reflect=z=>({...z,min:[z.min[0],z.min[1],-z.max[2]],max:[z.max[0],z.max[1],-z.min[2]]});

test('hole height matches original426eb0/4a6260 boundary, overlap and authored cases in both Z conventions',()=>{
  const rows=[...evidence.cases.filter(c=>!c.falling&&!c.tracking&&!c.disabled),...evidence.authored];
  assert.equal(rows.length,81);
  for(const c of rows) {
    assert.equal(nativeCameraHoleHeight(point(c.hero),c.endpoint[1],c.zones),c.native.endpoint[1],c.name);
    assert.equal(nativeCameraHoleHeight({...point(c.hero),z:-c.hero[2]},c.endpoint[1],c.zones.map(reflect)),c.native.endpoint[1],`${c.name} reflected`);
  }
});

test('every authored hole receives the original loader bit from its actual scene name',()=>{
  for(const c of evidence.authored) {
    const data=JSON.parse(fs.readFileSync(new URL(`../${c.zoneSource}`,import.meta.url)));
    const raw=data.zones.find(z=>z.name===c.zones[0].name);
    assert.ok(raw,c.name);assert.deepEqual(raw.min,c.zones[0].min);assert.deepEqual(raw.max,c.zones[0].max);
    const zone=nativeZoneRecord(raw);
    assert.equal(zone.type,c.zones[0].type,c.name);
    assert.equal(nativeCameraHoleHeight(point(c.hero),c.endpoint[1],[zone]),c.native.endpoint[1],c.name);
  }
});

function camera(zone,position={x:0,y:1000,z:0}) {
  const player={position,yawUnits:0,tick:1,lookEligible:true};
  const view=new NativeCamera(player,{'cma.origin':0,'cma.target':0},{zones:[zone],smoothing:false,isSafe:()=>true});
  return {player,view};
}
const hole={name:'ZoNe_HoLe_test',type:0,enabled:false,min:[-10,-20,-10],max:[10,1400,10]};

test('actual camera update normalizes raw named holes and raises the endpoint outside their Y range',()=>{
  const raw={...hole,max:[10,400,10]};
  const {player,view}=camera(raw,{x:0,y:-1000,z:0});
  view.update({held:new Set()},player);
  assert.equal(view.zones[0].type,0x100);assert.equal(view.endpoint.y,400);assert.equal(view.position.y,400);
  assert.equal(raw.type,0,'loader normalization must not mutate prepared metadata');
});

test('nonmatching names clear raw hole bits and leave the camera endpoint unchanged',()=>{
  const {player,view}=camera({...hole,name:'ordinary',type:0x100});
  view.update({held:new Set()},player);
  assert.equal(view.zones[0].type,0);assert.equal(view.endpoint.y,1000);
});

test('original fall and scripted-tracking branches keep the hole clamp inactive',()=>{
  const fall=evidence.cases.find(c=>c.falling),tracking=evidence.cases.find(c=>c.tracking);
  for(const c of [fall,tracking]) {
    const {player,view}=camera({...c.zones[0],name:'zone_hole'},point(c.hero));
    view.endpoint=point(c.endpoint);view.smooth=point(c.endpoint);
    if(c.falling)player.fallTicks=4;
    if(c.tracking){view.scripted.active='fixture';view.scripted.update=()=>({endpoint:point(c.endpoint)});}
    view.update({held:new Set()},player);
    assert.equal(view.endpoint.y,c.native.endpoint[1],c.name);
  }
});
