import * as THREE from 'three';
import { textureFrameAtNativeTick } from './texture-animation.js';
import { NativePickupShadowCache } from './shadows.js';
import { nativeBonusModelFrame } from './game/pickup-popups.js';
import { pickupPopupBillboardVertices } from './pickup-popup-visuals.js';
import { nativeParticleViewFromPreparedMatrix } from './particle-visibility.js';
import {applyNativeColorModulation} from './model-lighting.js';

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
    }
  }
  for (let index = 0; index < items.length; index++) {
    const item = items[index]; if (!(item.difficulty & difficulty)) { objects.push(null); continue; }
    const sprite = sprites.get(item.type);
    let object;
    if (sprite) {
      const geometry=scene.own(new THREE.BufferGeometry());geometry.setAttribute('position',new THREE.Float32BufferAttribute(new Float32Array(12),3));
      geometry.setAttribute('uv',new THREE.Float32BufferAttribute([0,1,1,1,1,0,0,0],2));geometry.setIndex([0,1,2,0,2,3]);
      object = new THREE.Mesh(geometry, sprite.material);object.matrixAutoUpdate=false;object.frustumCulled=false;object.userData.pickupBillboard = true;
    } else {
      const model=models.get(item.type),source=model.mesh;object=source.clone();
      //419de0 shades each animated owner at its own world transform. Keep
      //the animated positions shared, but give each owner its own RGB buffer.
      const geometry=scene.own(new THREE.BufferGeometry());
      for(const [name,attribute]of Object.entries(source.geometry.attributes))if(name!=='color')geometry.setAttribute(name,attribute);
      geometry.setIndex(source.geometry.index);object.geometry=geometry;object.material=scene.own(source.material.clone());
      scene.lightModel?.({data:model.data,mesh:object});scene.cloneModelDraw?.(source,object);
    }
    object.position.fromArray(item.position); object.name = `bonus-${index}`; scene.scene.add(object); objects.push(object);
    scene.worldOwner?.(object,{kind:'pickup',sourceIndex:index});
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
      for (let index = 0; index < objects.length; index++) if (objects[index]) {
        const object=objects[index];object.visible = state[index]?.active !== false && !state[index]?.hidden;
        if (object.visible&&object.userData.pickupBillboard) {
          const d=sprites.get(items[index].type).descriptor,vertices=pickupPopupBillboardVertices(items[index].position,d.width,d.height,view);
          object.visible=!!vertices;if(!vertices)continue;
          const positions=object.geometry.getAttribute('position');vertices.forEach((v,i)=>positions.setXYZ(i,v[0],v[1],-v[2]));positions.needsUpdate=true;
          object.matrix.copy(scene.camera.matrixWorld);object.matrixWorldNeedsUpdate=true;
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
    },
  };
}
