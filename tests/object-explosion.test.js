import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import { BufferGeometry,Float32BufferAttribute,Mesh,MeshBasicMaterial,Scene } from 'three';
import { nativeExplodedTriangle,nativeProxyExplosionOrder,NativeObjectExplosionVisuals } from '../src/object-explosion.js';
const evidence=JSON.parse(fs.readFileSync(new URL('../evidence/native/object-explosion-emulated.json',import.meta.url)));
for(const fixture of evidence.cases)test(`original x86 object breakup: ${fixture.name}`,()=>{
  let ordinal=0;const result=[];
  for(const strip of fixture.strips)for(let i=2;i<strip.length;i++)result.push(...nativeExplodedTriangle(strip.slice(i-2,i+1).map(k=>fixture.vertices[k]),ordinal++,
    {min:fixture.bounds.slice(0,3),max:fixture.bounds.slice(3)},fixture.elapsed,Object.fromEntries(['speed','spread','gravity','rate'].map((key,i)=>[key,fixture.parameters[i]]))));
  const expected=fixture.nativeVertices.flat();
  result.flat().forEach((value,i)=>assert.ok(Math.abs(value-expected[i])<=Math.max(1e-5,Math.abs(expected[i])*3e-7),`component${i}: ${value} vs ${expected[i]}`));
});
test('proxy face ordinals follow native opaque/alpha and one/two-sided grouping',()=>{
  const command=(alpha,doubleSided,n)=>({alpha,doubleSided,vertices:Array(n).fill([0,0,0])});
  assert.deepEqual(nativeProxyExplosionOrder({commands:[command(128,false,3),command(255,false,4),command(128,true,3),command(255,true,3)]}),[3,0,1,4,2]);
});
test('exploded render clones preserve source pose, materials, visibility and restored checkpoint state',()=>{
  const geometry=new BufferGeometry();geometry.setAttribute('position',new Float32BufferAttribute([0,0,0,10,0,0,0,10,0],3));geometry.setIndex([0,1,2]);
  const mesh=new Mesh(geometry,new MeshBasicMaterial());mesh.position.set(20,0,30);
  const state={id:1,kind:'proxy',activatedTick:0,nativeFlags:0,explosion:{speed:.3,spread:1,gravity:.2,rate:1}};
  const scene={scene:new Scene(),objectStates:{get:()=>state,isVisible:()=>true},objectBounds:()=>({min:[20,0,30],max:[30,10,30]})};scene.scene.add(mesh);
  const adapter=new NativeObjectExplosionVisuals(scene),part=adapter.register(mesh,{id:1});
  const original=Array.from(geometry.getAttribute('position').array);
  adapter.beforeRender(4);assert.equal(mesh.visible,false);assert.equal(part.clone.visible,true);assert.equal(part.clone.material,mesh.material);
  assert.deepEqual(Array.from(geometry.getAttribute('position').array),original);
  adapter.afterRender();assert.equal(mesh.visible,true);
  state.activatedTick=-1;adapter.beforeRender(0);assert.equal(part.clone.visible,false);
  adapter.dispose();assert.equal(scene.scene.children.length,1);
});
