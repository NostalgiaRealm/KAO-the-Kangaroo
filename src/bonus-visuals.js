import * as THREE from 'three';
import { textureFrameAtNativeTick } from './texture-animation.js';
import { NativePickupShadowCache, sphereOfQuad } from './shadows.js';
import { poseModel } from './animation.js';
import { RenderCull } from './render-cull.js';
import { nativeBonusModelFrame } from './game/pickup-popups.js';
import { pickupPopupBillboardVertices } from './pickup-popup-visuals.js';
import { nativeParticleViewFromPreparedMatrix } from './particle-visibility.js';
import {applyNativeColorModulation} from './model-lighting.js';

/** PD132: quads from `sources` (index order, the visible ones) drawn as one mesh with
 * their material; the sources themselves leave the render list. `watch` rewrites the
 * buffer only when a source's quad or visibility changed. */
class QuadBatch {
  constructor(scene, material, sources, { kind, parent = scene.scene, watch = false }) {
    this.sources = sources; this.watch = watch; this.versions = new Array(sources.length).fill(-1); this.shown = new Array(sources.length).fill(false);
    const geometry = scene.own(new THREE.BufferGeometry()), count = sources.length;
    this.position = new THREE.BufferAttribute(new Float32Array(count * 12), 3); this.position.setUsage(THREE.DynamicDrawUsage);
    const sourceUv = sources[0].geometry.getAttribute('uv').array, uv = new Float32Array(count * 8), index = new Uint32Array(count * 6);
    for (let q = 0; q < count; q++) { uv.set(sourceUv, q * 8); const v = q * 4; index.set([v, v + 1, v + 2, v, v + 2, v + 3], q * 6); }
    geometry.setAttribute('position', this.position); geometry.setAttribute('uv', new THREE.BufferAttribute(uv, 2)); geometry.setIndex(new THREE.BufferAttribute(index, 1));
    this.mesh = new THREE.Mesh(geometry, material); this.mesh.frustumCulled = false; this.mesh.name = `pickup-batch-${kind}`; this.mesh.renderOrder = sources[0].renderOrder;
    scene.worldOwner?.(this.mesh, { kind, sourceIndex: 0 }); parent.add(this.mesh);
    for (const source of sources) { source.layers.mask = 0; scene.freezeMatrices?.(source); } //PD152: a source is not drawn
  }
  update() {
    const { sources, watch, versions, shown } = this, output = this.position.array;
    if (watch) {
      let same = true;
      for (let i = 0; i < sources.length; i++) { const source = sources[i], version = source.geometry.getAttribute('position').version; if (shown[i] !== source.visible || versions[i] !== version) { shown[i] = source.visible; versions[i] = version; same = false; } }
      if (same) return;
    }
    let quads = 0;
    for (let i = 0; i < sources.length; i++) if (sources[i].visible) { output.set(sources[i].geometry.getAttribute('position').array, quads * 12); quads++; }
    this.position.needsUpdate = true; this.mesh.geometry.setDrawRange(0, quads * 6); this.mesh.visible = quads > 0;
  }
}
/** PD107: a sphere around every animation frame of a pickup model, in model space. */
function modelCullSphere(data) {
  const box = new THREE.Box3(), point = new THREE.Vector3(), motion = data.motions?.[0], output = new Float32Array(data.mesh.sourcePositions.length);
  const add = vertices => { for (let i = 0; i < vertices.length; i += 3) box.expandByPoint(point.fromArray(vertices, i)); };
  add(data.mesh.sourcePositions);
  for (let frame = 0; frame < (motion?.frameCount ?? 0); frame++) { poseModel(data, motion, frame, output); add(output); }
  return box.getBoundingSphere(new THREE.Sphere());
}
/** Original 00419260 pickup display table. Collection is separate from
 * display; an inspection scene never awards inventory or unlocks content. */
export async function createBonusVisuals(scene, items, { difficulty = 2, signal } = {}) {
  const sprites = new Map(), models = new Map(), objects = [];
  for (const type of new Set(items.filter(i => i.difficulty & difficulty).map(i => i.type))) {
    signal?.throwIfAborted();
    const descriptor = scene.manifest.pickupTextures?.[type];
    if (descriptor) {
      const frames = await Promise.all(descriptor.frames.map(f => scene.texture(f.url)));
      const material = scene.own(applyNativeColorModulation(new THREE.MeshBasicMaterial({ map: frames[0], alphaTest: 0.5, side: THREE.DoubleSide, fog: true })));
      sprites.set(type, { descriptor, frames, material, last: -1 });
    } else {
      const model = await scene.model(`bonus/${type}-avail/output.bin`, signal);
      model.mesh.scale.setScalar(type === 9 || type === 10 ? 0.25 : 0.5);
      models.set(type, model);
      model.cullSphere = modelCullSphere(model.data);
    }
  }
  for (let index = 0; index < items.length; index++) {
    const item = items[index]; if (!(item.difficulty & difficulty)) { objects.push(null); continue; }
    const sprite = sprites.get(item.type);
    let object;
    if (sprite) {
      const geometry=scene.own(new THREE.BufferGeometry());geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(12),3));
      geometry.setAttribute('uv',new THREE.Float32BufferAttribute([0,1,1,1,1,0,0,0],2));geometry.setIndex([0,1,2,0,2,3]);
      object = new THREE.Mesh(geometry, sprite.material);object.matrixAutoUpdate=false;object.frustumCulled=true;object.boundingSphere=new THREE.Sphere();object.userData.pickupBillboard = true; //PD107
    } else {
      const model=models.get(item.type),source=model.mesh;object=source.clone();
      //419de0 shades each animated owner at its own world transform. Keep
      //the animated positions shared, but give each owner its own RGB buffer.
      const geometry=scene.own(new THREE.BufferGeometry());
      for(const [name,attribute]of Object.entries(source.geometry.attributes))if(name!=='color')geometry.setAttribute(name,attribute);
      geometry.setIndex(source.geometry.index);object.geometry=geometry;object.material=scene.own(source.material.clone());
      scene.lightModel?.({data:model.data,mesh:object});scene.cloneModelDraw?.(source,object);
      object.userData.nativeCullSphere=model.cullSphere;
    }
    object.position.fromArray(item.position); object.name = `bonus-${index}`; scene.scene.add(object); objects.push(object);
    if(!object.userData.pickupBillboard)scene.freezeMatrices?.(object); //PD125
    scene.worldOwner?.(object,{kind:'pickup',sourceIndex:index});
  }
  //PD132: pickups sharing a material and their shadows as one mesh each. Scenes with
  //reflections keep separate meshes: their mirror copies read each source mesh.
  let spriteBatches=null,shadowBatch=null;
  const batched=()=>scene.batchPickups&&!scene.reflections?.visuals;
  function updateBatches(){
    if(!batched())return;
    if(!spriteBatches){
      spriteBatches=[...sprites.entries()].map(([type,sprite])=>new QuadBatch(scene,sprite.material,objects.filter((object,index)=>object&&items[index].type===type),{kind:'pickup'}));
      for(const batch of spriteBatches)batch.mesh.matrixAutoUpdate=false;
    }
    for(const batch of spriteBatches){batch.mesh.matrix.copy(scene.camera.matrixWorld);batch.mesh.matrixWorldNeedsUpdate=true;batch.update();}
    if(shadowHandles&&!shadowBatch){const meshes=shadowHandles.filter(Boolean).map(handle=>handle.mesh);if(meshes.length)shadowBatch=new QuadBatch(scene,applyNativeColorModulation(meshes[0].material.clone()),meshes,{kind:'pickupShadow',parent:meshes[0].parent,watch:true});}
    shadowBatch?.update();
  }
  let shadowCache, shadowHandles;
  return {
    objects,
    attachShadows(shadows, world, { random = scene.events.random } = {}) {
      shadowCache = new NativePickupShadowCache(items, { difficulty, random,
        floorAt: (position, options) => {
          const hit = world.floorAt(position, options); if (!hit) return null;
          return { ...hit, visible: scene.objectStates.get(hit.object)?.visible !== false };
        },
      });
      shadowHandles = objects.map((object, i) => object ? shadows.pickup(items[i].type) : null);
      for(const [i,handle]of shadowHandles.entries())if(handle)scene.worldOwner?.(handle.mesh,{kind:'pickupShadow',sourceIndex:i});
      return shadowCache;
    },
    stepShadows(tick, state = items) { return shadowCache?.step(tick, state); },
    captureShadows() { return shadowCache?.capture(); },
    restoreShadows(snapshot) { shadowCache?.restore(snapshot); },
    updateNativeTicks(ticks, state = items) {
      //4441e0 transforms upright top/bottom world points first, expands viewX,
      //then rejects the entire quad if any corner is closer than16 units.
      scene.camera.updateWorldMatrix(true,false);
      const view=nativeParticleViewFromPreparedMatrix(scene.camera.matrixWorldInverse);
      //PD118: without reflections an offscreen sprite's visibility has no other reader.
      const cull=scene.reflections?.visuals?null:(scene.renderCull??=new RenderCull());cull?.begin(scene.camera);
      for (let index = 0; index < objects.length; index++) if (objects[index]) {
        const object=objects[index];object.visible = state[index]?.active !== false && !state[index]?.hidden;
        if (object.visible&&object.userData.pickupBillboard) {
          const d=sprites.get(items[index].type).descriptor,position=items[index].position;
          if(cull&&!cull.pointVisible(position,(d.width+d.height)*2)){object.visible=false;continue;}
          const vertices=pickupPopupBillboardVertices(position,d.width,d.height,view);
          object.visible=!!vertices;if(!vertices)continue;
          const positions=object.geometry.getAttribute('position');vertices.forEach((v,i)=>positions.setXYZ(i,v[0],v[1],-v[2]));positions.needsUpdate=true;
          sphereOfQuad(positions.array,object.boundingSphere);
          if(!spriteBatches){object.matrix.copy(scene.camera.matrixWorld);object.matrixWorldNeedsUpdate=true;} //PD142: a batched sprite is not drawn
        }
      }
      for (const track of sprites.values()) {
        const frame = textureFrameAtNativeTick(track.descriptor, ticks);
        if (frame !== track.last) { track.material.map = track.frames[frame]; track.last = frame; }
      }
      for (const model of models.values()) {
        const motion=model.data.motions[0];
        if(motion)model.animation.apply(nativeBonusModelFrame(ticks,motion.frameCount).sourceFrame);
      }
      if (shadowCache) for (const entry of shadowCache.visibleEntries(state)) shadowHandles[entry.index]?.update(entry);
      updateBatches();
    },
  };
}
