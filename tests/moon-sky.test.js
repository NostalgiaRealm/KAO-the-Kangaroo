import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import * as THREE from 'three';
import {nativeMoonDescriptors,nativeMoonData,projectNativeMoon,createNativeMoons} from '../src/moon-sky.js';
import {createNativeSky} from '../src/sky.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/moon-sky-emulated.json',import.meta.url)));

test('Windows flare pass executes only its thunk and RET with no memory writes',()=>{
 assert.deepEqual(fixture.flares,{entryThunk:'0x40222a',function:'0x444630',bytes:'c3',executed:['0x40222a','0x444630'],memoryWrites:[],eax:0x12345678});
});
test('all25 shipped sky sprites and54 boundaries reproduce original vertices, intensity and UVs exactly',()=>{
 assert.equal(fixture.shippedRecords,25);assert.equal(fixture.cases.length,79);
 for(const c of fixture.cases){const data=nativeMoonData(c.record);assert.deepEqual(data.vertices,c.vertices);assert.deepEqual(data.rgba,c.rgba[0]);assert.deepEqual(data.u,c.u);assert.deepEqual(data.v,c.v);}
 const scenes=new Map();for(const c of fixture.cases.filter(c=>c.scene!=='boundary')){if(!scenes.has(c.scene)){const d=JSON.parse(fs.readFileSync(`public/assets/scenes/${c.scene}.json`));scenes.set(c.scene,nativeMoonDescriptors(d.config));}assert.deepEqual(scenes.get(c.scene).find(r=>r.index===c.record.index),c.record);}
 assert.equal(scenes.size,20);
});
test('all1580 original projected vertices match fixed projection, camera rotation and near-plane decisions',()=>{
 let count=0;for(const c of fixture.cases){for(const p of c.projections)for(let i=0;i<4;i++){assert.deepEqual(projectNativeMoon(c.vertices[i],p.matrix),p.vertices[i]);count++;}}assert.equal(count,1580);
});
test('native draw consumes duplicated fourth UV; narrow correction restores only that corner',()=>{
 assert.equal(fixture.nativeDraws.length,1);assert.equal(fixture.nativeDraws[0].count,4);
 assert.deepEqual(fixture.nativeDraws[0].uvs,[[0,0],[255/256,0],[255/256,255/256],[255/256,0]]);
 const record=fixture.cases[0].record,original=nativeMoonData(record),corrected=nativeMoonData(record,{correctTextureCorner:true});
 assert.deepEqual(corrected.vertices,original.vertices);assert.deepEqual(corrected.rgba,original.rgba);assert.deepEqual(corrected.uvs.slice(0,6),original.uvs.slice(0,6));assert.deepEqual(corrected.uvs.slice(6),[0,1-255/256]);
 const area=(data,a,b,c)=>(data.u[b]-data.u[a])*(data.v[c]-data.v[a])-(data.u[c]-data.u[a])*(data.v[b]-data.v[a]);
 assert.equal(area(original,0,2,3),-65025);assert.equal(area(corrected,0,2,3),area(corrected,0,1,2));
});
test('sky sprites use full-color original PNGs, additive background ordering and cache-owned textures',async()=>{
 assert.equal(fixture.textures.length,5);assert.ok(fixture.textures.every(t=>t.rgbaPixelsIdentical));
 const data=JSON.parse(fs.readFileSync('public/assets/scenes/level.23.json')),urls=[],textures=[],disposed=[];
 const moons=await createNativeMoons(data.config,async url=>{assert.ok(fs.existsSync(`public${url}`));urls.push(url);const texture=new THREE.Texture();texture.addEventListener('dispose',()=>disposed.push('texture'));textures.push(texture);return texture;});
 assert.equal(moons.object.children.length,4);assert.deepEqual(urls.map(u=>u.split('/').at(-1)),['moon1.bmp.png','moon2.bmp.png','moon3.bmp.png','mglawica.bmp.png']);
 for(const mesh of moons.object.children){const m=mesh.material;assert.equal(m.blendSrc,THREE.OneFactor);assert.equal(m.blendDst,THREE.OneFactor);assert.equal(m.depthWrite,false);assert.equal(m.depthTest,false);assert.equal(m.fog,false);assert.equal(m.transparent,false);assert.equal(m.toneMapped,false);assert.ok(mesh.renderOrder<-9900);assert.match(m.vertexShader,/64\.0-depth/);mesh.geometry.addEventListener('dispose',()=>disposed.push('geometry'));m.addEventListener('dispose',()=>disposed.push('material'));}
 moons.aspect(16/9);for(const m of moons.object.children)assert.deepEqual(m.material.uniforms.uAspect.value,[.75,1]);moons.dispose();assert.equal(disposed.filter(v=>v==='geometry').length,4);assert.equal(disposed.filter(v=>v==='material').length,4);assert.equal(disposed.includes('texture'),false);
});
test('native sky includes sprites after background layers, and disabled sky does not draw a moon',async()=>{
 const p={'sky.type':'1','moon.enable':'TRUE','moon.texture':'sun'},urls=[],load=async u=>{urls.push(u);return new THREE.Texture();};
 const sky=await createNativeSky(p,{},load);assert.equal(sky.object.children.length,1);assert.equal(sky.object.children[0].children[0].name,'native-moon');sky.aspect(2/3);assert.deepEqual(sky.object.children[0].children[0].material.uniforms.uAspect.value,[1,.5]);sky.dispose();
 const off=await createNativeSky({...p,'sky.type':'0'},{},()=>{throw Error('disabled sky loaded texture');});assert.equal(off.object.children.length,0);off.dispose();
});
