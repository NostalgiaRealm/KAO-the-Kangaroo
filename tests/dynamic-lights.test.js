import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial } from 'three';
import { NativeDynamicLights,nativePointLightColor,nativeElectricityLights } from '../src/dynamic-lights.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/dynamic-lights-emulated.json',import.meta.url)));
const precision=JSON.parse(fs.readFileSync(new URL('../evidence/native/dynamic-light-precision-probes-20261026.json',import.meta.url)));
for(const fixture of precision.cases)test(`original PC24 light byte boundaries: ${fixture.name}`,()=>{
  const actual=fixture.vertices.map(v=>nativePointLightColor(v.rgb,{x:v.position[0],y:v.position[1],z:v.position[2]},fixture.lights));
  assert.deepEqual(actual,fixture.nativeRGB);
});
for(const fixture of evidence.cases)test(`original x86 point lighting: ${fixture.name}`,()=>{
  const lights=fixture.lights.map(l=>({...l,position:{x:l.position[0],y:l.position[1],z:l.position[2]}}));
  if(!(fixture.flags&128)&&!fixture.bounds)
    assert.deepEqual(fixture.vertices.map(v=>nativePointLightColor(v.rgb,{x:v.position[0],y:v.position[1],z:v.position[2]},lights)),fixture.nativeRGB);
  const geometry=new BufferGeometry();
  geometry.setAttribute('position',new Float32BufferAttribute(fixture.vertices.flatMap(v=>v.position),3));
  geometry.setAttribute('color',new Float32BufferAttribute(fixture.vertices.flatMap(v=>v.rgb.map(c=>c/255)),3));
  const system=new NativeDynamicLights();system.register(new Mesh(geometry,new MeshBasicMaterial()),{flags:fixture.flags});system.update(lights);
  const values=Array.from(geometry.getAttribute('color').array,c=>Math.round(c*255));
  assert.deepEqual(fixture.vertices.map((v,i)=>values.slice(i*3,i*3+3)),fixture.nativeRGB);
});
test('electricity light uses prior target and source mode, byte RGB and radius',()=>{
  const beam={active:true,light:50,lightIntensity:72.5,color:0x646eff,origin:{x:0,y:0,z:0},target:{x:900,y:900,z:900},renderTarget:{x:100,y:20,z:-50},mode:0};
  assert.deepEqual(nativeElectricityLights([beam]),[{position:{x:50,y:10,z:-25},radius:72.5,color:[100,110,255]}]);
  assert.deepEqual(nativeElectricityLights([{...beam,mode:1}])[0].position,beam.renderTarget);
  assert.deepEqual(nativeElectricityLights([{...beam,lightIntensity:undefined}]),[]);
});
test('world lighting restores baked bytes after removal, follows transforms and honors source flag80',()=>{
  const g=new BufferGeometry();g.setAttribute('position',new Float32BufferAttribute([0,0,0,1,0,0,0,1,0],3));
  g.setAttribute('color',new Float32BufferAttribute(Array(3).fill([20/255,40/255,60/255]).flat(),3));
  const mesh=new Mesh(g,new MeshBasicMaterial()),system=new NativeDynamicLights();
  assert.equal(system.register(mesh,{flags:128}),null);system.register(mesh);
  const values=()=>Array.from(g.getAttribute('color').array.slice(0,3),c=>Math.round(c*255));
  const light={position:{x:0,y:0,z:0},radius:100,color:[240,120,60]};
  system.update([light]);assert.deepEqual(values(),[255,160,120]);
  system.update([light]);assert.deepEqual(values(),[255,160,120],'lighting cannot accumulate between frames');
  mesh.position.x=50;system.update([light]);assert.deepEqual(values(),[140,100,90]);
  system.update([]);assert.deepEqual(values(),[20,40,60]);system.dispose();assert.equal(system.records.length,0);
});
