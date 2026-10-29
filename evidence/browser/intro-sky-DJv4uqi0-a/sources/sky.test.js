import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeDomeData,nativePanoramaData,nativeSkyProject,nativeSkyScroll,nativeSkyAspect,createNativeSky} from '../src/sky.js';
test('native dome has49 quads, original height, tiling and axis conversion',()=>{
  const d=nativeDomeData({'sky.type':'1','sky.height':'256','sky.urepeat':'4'});
  assert.equal(d.positions.length,64*3);assert.equal(d.indices.length,49*6);
  assert.deepEqual(d.positions.slice(0,3),[-10240,-640,10240]);assert.deepEqual(d.uvs.slice(-2),[4,-3]);
});
test('500px panorama has96 quads, padded halves and alpha fade bands',()=>{
  const d=nativePanoramaData({'sky.urepeat':'1'});
  assert.equal(d.positions.length,96*4*3);assert.equal(d.indices.length,96*6);
  assert.deepEqual(d.uvs.slice(0,2),[3/256,1-126/256]);
  const halfway=16*4*2;assert.deepEqual(d.uvs.slice(halfway,halfway+2),[3/256,1-254/256]);
  assert.deepEqual(d.alphas.slice(0,4),[0,0,1,1]);assert.deepEqual(d.alphas.slice(-4),[1,1,0,0]);
});
test('fixed original sky projection and clock do not depend on camera FOV or redraws',()=>{
  assert.deepEqual(nativeSkyProject([0,0,0]),[0,0,460]);
  assert.equal(nativeSkyScroll(3),0);assert.equal(nativeSkyScroll(4),0.14/256);assert.equal(nativeSkyScroll(7),nativeSkyScroll(4));
});
test('dome movement follows original quad V fields while panorama stays fixed',async()=>{
  //004a1fc0 assigns quad+16..28 to U and quad+32..44 to V.004a2b70
  //moves only the latter; the prepared dome has already reflected its V.
  const sky=await createNativeSky({'sky.type':'4','sky.tex1name':'fixture','sky.tex2name':'fixture'},
    {fixture:{url:'/fixture',width:256,height:128}},async()=>null);
  const[dome,panorama]=sky.object.children;
  sky.updateNativeTicks(3160);
  assert.equal(dome.material.uniforms.uScroll.value,nativeSkyScroll(3160));
  assert.equal(panorama.material.uniforms.uScroll.value,0);
  assert.match(dome.material.vertexShader,/vUv=uv\+vec2\(0\.0,-uScroll\)/);
  assert.doesNotMatch(dome.material.vertexShader,/vec2\(uScroll,0\.0\)/);
  sky.dispose();
});
test('sky type zero requests no textures',async()=>{
  const sky=await createNativeSky({'sky.type':'0'}, {},()=>{throw new Error('Unexpected texture load');});
  assert.equal(sky.object.children.length,0);sky.dispose();
});
test('viewport adaptation preserves4:3 and expands view without stretching',()=>{
  assert.deepEqual(nativeSkyAspect(4/3),[1,1]);assert.deepEqual(nativeSkyAspect(16/9),[0.75,1]);assert.deepEqual(nativeSkyAspect(2/3),[1,0.5]);assert.throws(()=>nativeSkyAspect(0));
});
test('Dome fog is quantized at the vertex using source sky coefficient; panorama remains fog-free',async()=>{
 for(const type of[1,3]){
  const sky=await createNativeSky({'sky.type':String(type),'sky.tex1name':'fixture','fog.enable':'1','sky.fogcoef':'.6'}, {fixture:{url:'/fixture',width:256,height:128}},async()=>null);
  const material=sky.object.children[0].material;
  assert.match(material.vertexShader,/vFogAmount=uFogEnabled\*kaoFogAmount\(depth\*uFogCoefficient/);
  assert.match(material.fragmentShader,/mix\(encoded,uFogColor,vFogAmount\)/);assert.doesNotMatch(material.fragmentShader,/vDepth|smoothstep/);
  assert.equal(material.uniforms.uFogEnabled.value,type===1?1:0);assert.deepEqual(material.uniforms.uFogRange.value,[1024,2048]);assert.equal(material.uniforms.uFogCoefficient.value,.6);
  sky.dispose();
 }
});

test('Live fog color/range and restored state reach dome uniforms without fogging panorama or moons',async()=>{
 const THREE=await import('three'),sky=await createNativeSky({'sky.type':'4','sky.tex1name':'fixture','sky.tex2name':'fixture','fog.enable':'1','moon.enable':'1','moon.texture':'sun'}, {fixture:{url:'/fixture',width:256,height:128}},async()=>null);
 const dome=sky.object.children[0].material,panorama=sky.object.children[1].material,moon=sky.object.children[2].children[0].material;
 const fog=new THREE.Fog(0x1020f0,0,4096);sky.updateFog(fog);
 assert.deepEqual(dome.uniforms.uFogRange.value,[0,4096]);assert.ok(Math.abs(dome.uniforms.uFogColor.value[0]-16/255)<1e-5);assert.equal(panorama.uniforms.uFogEnabled.value,0);assert.equal(moon.fog,false);
 fog.color.setHex(0xbebebe);fog.near=1024;fog.far=2048;sky.updateFog(fog);assert.deepEqual(dome.uniforms.uFogRange.value,[1024,2048]);assert.ok(Math.abs(dome.uniforms.uFogColor.value[0]-190/255)<1e-5);
 sky.updateFog(null);assert.equal(dome.uniforms.uFogEnabled.value,0);sky.dispose();
});
