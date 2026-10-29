import test from'node:test';import assert from'node:assert/strict';import*as THREE from'three';
import{createNativeSeaVisuals,nativeSeaRenderData}from'../src/sea-visuals.js';
import{nativeSeaDescriptor,nativeSeaGrid,nativeSeaQuads,nativeSeaWave}from'../src/game/sea.js';
const props={'sea.enable':'1','sea.point1':'10,20,30','sea.point2':'4106,20,30','sea.texname':'722'};
function owner(load){const texture=new THREE.Texture({width:16,height:16});texture.colorSpace=THREE.SRGBColorSpace;
 return{props,sea:{enabled:true,active:true},scene:new THREE.Scene(),texture:load??(async()=>texture),manifest:{seaTextures:{722:{procedural:{supported:true,mode:1,width:16,height:16,amplitude:[2,2],frequency:[1,1],speed:25,scroll:[0,0],baseUrl:'original-water.png'}}}},sourceTexture:texture};}
async function canvas(run){const old=globalThis.document;globalThis.document={createElement(){return{getContext(){return{drawImage(){},getImageData(){return{data:new Uint8Array(16*16*4).fill(255)};}};}};}};try{await run();}finally{if(old===undefined)delete globalThis.document;else globalThis.document=old;}}
test('Sea converts source quads once, with reflected positions and original per-vertex color/alpha',()=>{
 const d=nativeSeaDescriptor(props),grid=nativeSeaGrid(d),quad=nativeSeaQuads(grid,d)[0],render=nativeSeaRenderData(d);
 assert.deepEqual(render.positions.slice(0,3),[...grid.vertices[quad[0].index].position.slice(0,2),-grid.vertices[quad[0].index].position[2]]);
 assert.deepEqual(render.uvs.slice(0,2),[quad[0].uv[0],1-quad[0].uv[1]]);assert.equal(render.colors[7],(quad[1].color>>>24)/255);
 assert.equal(render.indices.length,nativeSeaQuads(grid,d).length*6);
});
test('Sea shares enable state, phase and layer; retirement frees generated resources exactly once',async()=>canvas(async()=>{
 const scene=owner(),v=await createNativeSeaVisuals(scene),mesh=v.mesh,map=mesh.material.uniforms.uMap.value;let geometry=0,material=0,generated=0,original=0;
 mesh.geometry.addEventListener('dispose',()=>geometry++);mesh.material.addEventListener('dispose',()=>material++);map.addEventListener('dispose',()=>generated++);scene.sourceTexture.addEventListener('dispose',()=>original++);
 assert.equal(mesh.layers.mask,4);assert.equal(mesh.material.depthWrite,false);assert.equal(mesh.material.fog,false);assert.equal(mesh.material.blendSrc,THREE.SrcAlphaFactor);assert.equal(mesh.material.blendDst,THREE.OneMinusSrcAlphaFactor);
 v.updateNativeTicks(125);assert.equal(v.object.position.y,nativeSeaWave(125));const version=map.version;
 scene.sea.active=false;v.updateNativeTicks(128);assert.equal(v.object.visible,false);assert.equal(map.version,version);
 scene.sea.active=true;v.updateNativeTicks(128);assert.equal(v.object.visible,true);assert.ok(map.version>version);
 scene.sea.enabled=false;v.updateNativeTicks(132);assert.equal(v.object.visible,false);
 v.dispose();v.dispose();assert.equal(scene.scene.children.length,0);assert.deepEqual([geometry,material,generated,original],[1,1,1,0]);
}));
test('Cancellation while water PNG loads releases generated mesh/material/texture and never attaches',async t=>canvas(async()=>{
 const controller=new AbortController();let ready;const pending=new Promise(resolve=>ready=resolve),scene=owner(()=>pending);let geometry=0,material=0,textures=0;
 t.mock.method(THREE.BufferGeometry.prototype,'dispose',()=>geometry++);t.mock.method(THREE.Material.prototype,'dispose',()=>material++);t.mock.method(THREE.Texture.prototype,'dispose',()=>textures++);
 const loading=createNativeSeaVisuals(scene,{signal:controller.signal});controller.abort();ready(scene.sourceTexture);
 await assert.rejects(loading,{name:'AbortError'});assert.equal(scene.scene.children.length,0);assert.deepEqual([geometry,material,textures],[1,1,1]);
}));
test('Disabled sea needs no texture and missing authored procedural data is an explicit failure',async()=>{
 const scene=owner();scene.props={'sea.enable':'0'};delete scene.manifest.seaTextures;const v=await createNativeSeaVisuals(scene);assert.equal(v.mesh,null);v.dispose();
 scene.props=props;await assert.rejects(createNativeSeaVisuals(scene),/Missing original procedural sea texture722|Missing original procedural sea texture 722/);assert.equal(scene.scene.children.length,0);
});
