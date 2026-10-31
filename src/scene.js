import * as THREE from 'three';
import {configureNativeTexture} from './native-texture.js';
import { assetURL, loadJSON, loadText, parseProperties } from './assets.js';
import { ModelAnimation, flushPendingPoses } from './animation.js';
import { RenderCull } from './render-cull.js';
import { selectNativeProxyPose } from './proxy-animation.js';
import { poseNativeProxyWorld, resetNativeProxyPoseBudget } from './proxy-world-pose.js';
import { NativeProxyBatches } from './proxy-batches.js';
import { applyNativeProjection,nativeProjection } from './projection.js';
import { prepareTextureAnimations } from './texture-animation.js';
import { prepareProceduralTextures,NativeProceduralTextureCollection } from './procedural-texture.js';
import { activateNativeProceduralWorld } from './procedural-activation.js';
import { createNativeSky } from './sky.js';
import { createBonusVisuals } from './bonus-visuals.js';
import { createPickupPopupVisuals } from './pickup-popup-visuals.js';
import { createSceneReflections } from './scene-reflections.js';
import { SceneEvents } from './scene-events.js';
import { NativeSoundEvents } from './game/sound-events.js';
import { NativeObjectStates } from './object-state.js';
import { NativeEnemies } from './game/enemies.js';
import {nativeEnemyGeometry} from './game/enemy-geometry.js';
import { applyNativeColorModulation, createNativeModelLighting } from './model-lighting.js';
import { NativeProxyCollision } from './proxy-collision.js';
import { NativeProxyDisplay } from './proxy-display.js';
import { applyNativeProxyRotation } from './proxy-transform.js';
import { NativePushables } from './game/pushables.js';
import { createElectricityVisuals } from './electricity-visuals.js';
import {createEnemyParticleVisuals} from './enemy-particle-visuals.js';
import {createAnvilParticleVisuals} from './anvil-particle-visuals.js';
import {createGloveSmokeVisuals} from './glove-smoke-visuals.js';
import {createSparkParticleVisuals} from './spark-particle-visuals.js';
import {createStunParticleVisuals} from './stun-particle-visuals.js';
import {createBossParticleVisuals} from './boss-particle-visuals.js';
import {createShieldParticleVisuals} from './shield-particle-visuals.js';
import {createNativeDisabledPlayerContext} from './game/disabled-player.js';
import {NativeCharacterParticleAttachments} from './game/character-particle-attachments.js';
import {createWaterEntryVisuals} from './water-entry-visuals.js';
import {NativeCharacterDistanceFade} from './game/character-distance-fade.js';
import {createNativeSeaVisuals} from './sea-visuals.js';
import {createNativeCharacterShadows} from './character-shadow-visuals.js';
import {renderNativeScenePasses,nativeBackgroundSplitFraction} from './render-passes.js';
import {prepareNativeFogMaterial} from './native-fog.js';
import {prepareNativeAdditiveMaterial} from './native-additive.js';
import {createNativeModelDrawViews,cloneNativeModelDrawViews} from './model-draw.js';
import {prepareNativeWorldRendering} from './world-rendering.js';
import {createAuthoredBillboardVisuals} from './authored-billboards.js';
import { createElectricHurtVisuals } from './electric-hurt-visuals.js';
import { NativeDynamicLights,adaptedLightPlanes } from './dynamic-lights.js';
import {nativeParticlePlanes,nativeParticleViewFromPreparedMatrix,adaptedParticlePlanes} from './particle-visibility.js';
import {NativeEnvironmentUVs} from './environment-uv.js';
import { NativeObjectExplosionVisuals,nativeProxyExplosionOrder } from './object-explosion.js';
import { createExplosionParticleVisuals } from './explosion-particle-visuals.js';
import { createLaserVisuals } from './laser-visuals.js';
import { createFlameVisuals } from './flame-visuals.js';
import { createWeatherVisuals } from './weather-visuals.js';
import { createBallisticHazardVisuals } from './ballistic-hazard-visuals.js';
import { createTeleportVisuals } from './teleport-visuals.js';
import { createAmbientParticleVisuals } from './ambient-particle-visuals.js';
import { createDenisSmokeVisuals } from './denis-smoke-visuals.js';
import { createPlayerParticleVisuals } from './player-particle-visuals.js';
import { createSnowboardParticleVisuals } from './snowboard-particle-visuals.js';
import { createVehicleWaterParticleVisuals } from './vehicle-water-particle-visuals.js';
import { createVehicleHovercraftParticleVisuals } from './vehicle-hovercraft-particle-visuals.js';
import { TriangleWorld } from './game/collision.js';

function geometry(source) {
  const g = new THREE.BufferGeometry();
  g.setAttribute('position', new THREE.Float32BufferAttribute(source.positions, 3));
  if (source.uvs?.length) g.setAttribute('uv', new THREE.Float32BufferAttribute(source.uvs, 2));
  if (source.colors?.length) {
    // Map470a50 replaces the diffuse alpha with each strip's byte. Actor
    // fade only selects the owner pass; it does not scale these vertex bytes.
    const rgba=source.alphaBytes?.length?source.alphaBytes.flatMap((alpha,i)=>[...source.colors.slice(i*3,i*3+3),alpha/255]):null;
    g.setAttribute('color', new THREE.Float32BufferAttribute(rgba||source.colors, rgba?4:3));
  }
  g.setIndex(source.indices); g.computeBoundingSphere(); return g;
}
const EMPTY_MESHES = Object.freeze([]);
/** PD125/PD131: an object that never moves keeps its world matrices. Its subtree is
 * computed once and then leaves three's per-frame walk; later children (repeated
 * draws) compute their own. */
export function freezeMatrices(object) {
  object.updateMatrix(); object.matrixAutoUpdate = false; object.updateMatrixWorld(true);
  object.updateMatrixWorld = FROZEN_MATRIX_WORLD;
}
const FROZEN_MATRIX_WORLD = () => {};
/** PD149: a visual with no entries and a manager with no groups has nothing to do. */
function updateParticleVisual(visual, manager) { if (visual && !(visual.entries?.size === 0 && manager?.groups?.size === 0)) visual.update(manager); }
/** One proxy's collision state from the inputs captured at this tick's usual points. */
function syncProxyEntry(entry, world, scene = entry.scene) {
  if (!entry.stale) return;
  entry.stale = false;
  const { actor, collider } = entry;
  if (entry.refreshPending) { entry.refreshPending = false; collider.refreshQueryBounds(entry.refreshState); }
  if (!entry.poseState) return;
  //PD096: only proxy actor matrices are read in-tick; other readers refresh their own.
  //PD111: a mesh whose placement is unchanged keeps its world matrix (only vehicles move).
  const mesh = actor.mesh, placed = entry.placed, { position: at, quaternion: turn, scale } = mesh;
  if (!placed || placed[0] !== at.x || placed[1] !== at.y || placed[2] !== at.z || placed[3] !== turn.x || placed[4] !== turn.y || placed[5] !== turn.z || placed[6] !== turn.w || placed[7] !== scale.x || placed[8] !== scale.y || placed[9] !== scale.z) {
    if (!mesh.matrixAutoUpdate) mesh.updateMatrix();
    mesh.updateWorldMatrix(true, false);
    for (const child of mesh.children) child.updateWorldMatrix(false, true);
    entry.placed = [at.x, at.y, at.z, turn.x, turn.y, turn.z, turn.w, scale.x, scale.y, scale.z];
    entry.moved = true;
  }
  const poseChanged = collider.setSupportPose(entry.poseState, mesh.matrixWorld);
  const version = mesh.geometry.getAttribute('position').version;
  const changed = poseChanged || version !== entry.version || (entry.moved && !entry.matrix.equals(mesh.matrixWorld));
  entry.moved = false;
  if (changed) {
    //PD092/PD093: deferred canonical pose; display vertices are read only off that path.
    collider.update(actor.animation.motion ? () => { scene?.events?.poseActor?.(actor); return actor.animation.vertices; } : actor.data.mesh.sourcePositions, mesh.matrixWorld, { defer: true });
    entry.version = version; entry.matrix.copy(mesh.matrixWorld);
  }
  if (changed || entry.queryBoundsVersion !== collider.queryBounds.version || !world.dynamicParts.has(collider.part.sourceOffset) || entry.world !== world) {
    const bucket = world.updateDynamicPart(collider.part); entry.queryBoundsVersion = collider.queryBounds.version;
    if (entry.lazy && (entry.bucket !== bucket || entry.world !== world)) { entry.bucket = bucket; bucket.maxBox = entry.maxBox; bucket.sync = () => syncProxyEntry(entry, world); world.bucketIndexFor = -1; }
    entry.world = world;
  }
}

export class OriginalScene {
  batchPickups = true; //PD132
  constructor(renderer, manifest,{gloveSmokeState,enemyHistory,attachSounds,proceduralCollection}={}) {
    this.renderer = renderer; this.manifest = manifest;this.gloveSmokeState=gloveSmokeState;this.enemyHistory=enemyHistory;this.attachSounds=attachSounds;
    this.scene = new THREE.Scene(); this.camera = new THREE.PerspectiveCamera(60, 4 / 3, 2, 40000);
    this.referenceFov = 0; this.textures = new Map(); this.resources = new Set(); this.animations = [];
    this.models = new Map(); this.named = new Map(); this.proxyActors = new Map(); this.disposed = false;
    this.modelDraws = new Map(); this.proxyDisplays = new Map();
    this.ownsProceduralCollection=!proceduralCollection;
    this.proceduralCollection=proceduralCollection??new NativeProceduralTextureCollection();
    this.proceduralWorldOwners=new Map();
    this.lighting = []; this.enemyRenderers = new Map(); this.proxyColliders = new Map();
    this.dynamicLights = new NativeDynamicLights();
    this.environmentUVs = new NativeEnvironmentUVs(this);
    this.objectExplosions = new NativeObjectExplosionVisuals(this);
    applyNativeProjection(this.camera, 0, 4 / 3);
  }
  own(resource) { this.resources.add(resource); return resource; }
  worldOwner(mesh,owner) {mesh.userData.nativeWorldOwner=owner;return mesh;}
  async texture(url) {
    if (!url) return null;
    if (!this.textures.has(url)) this.textures.set(url, new THREE.TextureLoader().loadAsync(assetURL(url)).then(t => {
      configureNativeTexture(t,{keyed:url.endsWith('.keyed.png')});
      this.own(t); if (this.disposed) t.dispose(); return t;
    }).catch(error=>{throw new Error(`Could not load game image: ${url}`,{cause:error});}));
    return this.textures.get(url);
  }
  async load(id, signal, { difficulty = 2, deferActivation = false, filmConfig } = {}) {
    this.id = id;
    this.difficulty = difficulty;
    const info = this.manifest.scenes?.find?.(s => s.id === id);
    this.data = await loadJSON(info?.url || `scenes/${id}.json`, signal);
    const data = this.data;
    //45c740 reads misc.def through451a30 for shot zero only. Later shots
    //load map/camera/emitter assets without replacing those process settings.
    this.props = filmConfig ? {...filmConfig} : data.config || parseProperties(data.misc || data.definitions?.misc || '');
    this.sea={enabled:!['0','false','f'].includes(String(this.props['sea.enable']??0).toLowerCase()),active:true,height:Math.fround(Number(String(this.props['sea.point1']||'0,0,0').split(',')[1]))};
    this.camera.far = this.props['fog.enable'] === '1' && this.props['fog.farclip'] !== '0' ? +(this.props['fog.max'] ?? 2048) : 32767;
    const rgb = (this.props['background.color1'] || '130,217,255').split(',').map(Number);
    this.scene.background = new THREE.Color().setRGB(rgb[0] / 255, rgb[1] / 255, rgb[2] / 255, THREE.SRGBColorSpace);
    //45b977 background.color2 (default0xff000000, black) is the lower clear for sky.type3/4.
    const lower = String(this.props['background.color2'] ?? '0,0,0').split(',').map(Number);
    this.backgroundColor2 = new THREE.Color().setRGB(lower[0] / 255, lower[1] / 255, lower[2] / 255, THREE.SRGBColorSpace);
    this.skyType = Number.parseFloat(this.props['sky.type'] ?? 0); this.backgroundPitch = null;
    if (this.props['fog.enable'] === '1') {
      const fc = (this.props['fog.color'] ?? '190,190,190').split(',').map(Number);
      const color = new THREE.Color().setRGB(fc[0] / 255, fc[1] / 255, fc[2] / 255, THREE.SRGBColorSpace);
      this.scene.fog = new THREE.Fog(color, Number(this.props['fog.min']??1024), Number(this.props['fog.max']??2048));
    }
    const configuredFov = +(this.props['cma.fov'] || 0);
    this.referenceFov = configuredFov ? Math.max(10, Math.min(170, configuredFov)) : 0;
    applyNativeProjection(this.camera, this.referenceFov, this.camera.aspect, { fill: this.fillPortrait });
    this.sky = await createNativeSky(this.props, this.manifest.skyTextures, path => this.texture(path));
    this.scene.add(this.sky.object);
    const maps = await Promise.all(data.textures.map(t => this.texture(t.url)));
    const materials = new Map();
    const bindings = data.textures.map(() => []);
    const sourceTopology = new Map(data.collisions.map(part=>[part.sourceOffset,part]));
    this.worldTextureBindings=bindings;
    for (const part of data.meshes) {
      if(data.textures[part.texture]?.procedural?.supported&&part.indices.length){
        if(!this.proceduralWorldOwners.has(part.sourceOffset))this.proceduralWorldOwners.set(part.sourceOffset,new Set());
        this.proceduralWorldOwners.get(part.sourceOffset).add(part.texture);
      }
      const key = `${part.texture}/${part.displayPass}/${part.blendMode}/${part.doubleSided}/${Boolean(part.colors?.length)}`;
      if (!materials.has(key)) {
        materials.set(key, this.own(applyNativeColorModulation(new THREE.MeshBasicMaterial({
        map: maps[part.texture] || null, vertexColors: Boolean(part.colors?.length),
        opacity: 1,
        alphaTest: data.textures[part.texture]?.transparent ? 0.5 : 0,
        side: part.doubleSided ? THREE.DoubleSide : THREE.FrontSide,
        }))));
        bindings[part.texture]?.push(materials.get(key));
      }
      const mesh = new THREE.Mesh(this.own(geometry(part)), materials.get(key)); mesh.name = part.name;
      mesh.userData.motionId = part.motionId;
      mesh.userData.sourceOffset = part.sourceOffset;
      this.worldOwner(mesh,{kind:part.kind,sourceIndex:part.sourceOffset,sourceOffset:part.sourceOffset,part:{displayPass:part.displayPass,displayOrder:part.displayOrder,blendMode:part.blendMode,doubleSided:part.doubleSided,rawDisplayInfo:part.rawDisplayInfo,texture:part.texture}});
      mesh.visible = Boolean(part.flags & difficulty) && !(part.flags & 64);
      this.dynamicLights.register(mesh,{flags:part.flags});
      this.environmentUVs.register(mesh,part,sourceTopology.get(part.sourceOffset));
      this.objectExplosions.register(mesh,{id:part.sourceOffset});
      this.scene.add(mesh);
      if (!this.named.has(part.name.toLowerCase())) this.named.set(part.name.toLowerCase(), []);
      this.named.get(part.name.toLowerCase()).push(mesh);
    }
    this.authoredBillboards=await createAuthoredBillboardVisuals(this,{maps,bindings,difficulty,signal});
    this.textureAnimations = await prepareTextureAnimations(data.textures, path => this.texture(path), bindings);
    this.proceduralTextures = await prepareProceduralTextures(data.textures, path => this.texture(path), bindings,{collection:this.proceduralCollection});
    this.missingModels = [];
    // Bound concurrent decoding/upload to keep mobile memory pressure manageable.
    const proxies = [...(data.proxies || [])];
    await Promise.all(Array.from({ length: 4 }, async () => {
      while (proxies.length) {
        if (signal?.aborted) throw signal.reason;
        const p = proxies.shift();
        try {
          const object = await this.model(`objects/${p.model}/output.bin`.toLowerCase(), signal);
          object.mesh.position.fromArray(p.position); object.mesh.scale.setScalar(p.scale);
          applyNativeProxyRotation(object.mesh, p.rotationRaw);
          object.mesh.name = p.name; this.named.set(p.name.toLowerCase(), [object.mesh]);
          object.mesh.userData.sourceOffset = p.sourceOffset;
          this.worldOwner(object.mesh,{kind:'proxy',sourceIndex:p.sourceOffset,sourceOffset:p.sourceOffset});
          object.mesh.visible = Boolean(p.flags & difficulty) && !(p.flags & 64);
          const actor = { ...object, sourceOffset: p.sourceOffset, flags: p.flags | 0x100000, frame: 0, playing: false, reverse: false, complete: false };
          this.proxyActors.set(p.name.toLowerCase(), actor);
          this.proxyColliders.set(p.sourceOffset, { actor, collider: new NativeProxyCollision(object.data, p), version: -1, matrix: new THREE.Matrix4() });
          this.proxyDisplays.set(p.sourceOffset,new NativeProxyDisplay(actor,p,this.modelDraws.get(object.mesh),{getState:()=>this.objectStates?.get(p.sourceOffset)}));
          if (p.colorsBGRA?.length) {
            const colors = object.data.mesh.sourceIndices.flatMap(index => p.colorsBGRA.slice(index * 4, index * 4 + 3).reverse().map(c => c / 255));
            object.mesh.geometry.setAttribute('color', new THREE.Float32BufferAttribute(colors, 3)); object.mesh.material.vertexColors = true;
          }
          this.dynamicLights.register(object.mesh,{flags:p.flags});
          this.objectExplosions.register(object.mesh,{id:p.sourceOffset},{triangleOrder:nativeProxyExplosionOrder(object.data)});
          this.scene.add(object.mesh);
        } catch (error) { if (signal?.aborted) throw error; this.missingModels.push({ model: p.model, error: error.message }); }
      }
    }));
    this.cutAnimations = []; this.cutActors = [];
    for (const item of data.cutsceneObjects || []) {
      const object = await this.model(item.model, signal, item.texture); this.scene.add(object.mesh); this.cutAnimations.push(object.animation);
      this.worldOwner(object.mesh,{kind:'cutscene',sourceIndex:this.cutActors.length});
      this.lightModel(object);
      this.cutActors.push(object);
    }
    const enemyModels = new Map(), enemyDefinitions = new Map();
    for (const [sourceIndex, enemy] of (data.enemies || []).entries()) {
      if (enemy.enabledWin === false || enemy.id === 'none' || ((enemy.flags || 0) & 255) !== 0 || /\$dc$/i.test(enemy.enemyname || '')) continue;
      try {
        const object = await this.model(`charact/${enemy.id}/output.bin`, signal);
        enemyModels.set(enemy.id, object.data);
        if (!enemyDefinitions.has(enemy.id)) enemyDefinitions.set(enemy.id, await loadText(`text/charact/${enemy.id}/enemy.def`, signal));
        object.mesh.position.fromArray(enemy.position); object.mesh.rotation.y = -(enemy.angle || 0) * Math.PI / 180;
        object.mesh.name = enemy.enemyname; object.animation.set('stop'); this.scene.add(object.mesh);
        this.worldOwner(object.mesh,{kind:'character',sourceIndex});
        this.named.set(enemy.enemyname?.toLowerCase(), [object.mesh]);
        this.enemyRenderers.set(sourceIndex, object);object.nativeLight=this.lightModel(object);
      } catch (error) { if (signal?.aborted) throw error; this.missingModels.push({ model: enemy.id, error: error.message }); }
    }
    this.enemies = new NativeEnemies(data.enemies || [], { models: enemyModels, definitions: enemyDefinitions, coordinateZ: -1, difficulty,history:this.enemyHistory });
    this.characterDistanceFade=new NativeCharacterDistanceFade({min:Number(this.props['enemies.mesh.blend.min']??1024),max:Number(this.props['enemies.mesh.blend.max']??2048),coordinateZ:-1});
    this.renderEnemies();
    this.bonusVisuals = await createBonusVisuals(this, data.bonuses || [], { difficulty, signal });
    this.sounds = new NativeSoundEvents(this.manifest.audio, { difficulty });
    //A prepared future shot must not allocate voices in the live process pool.
    //Its constructor cues remain local until the shot is selected by activate.
    if(!deferActivation)this.attachSounds?.(this.sounds);
    this.sounds.setScene(data, { getPosition: (name, descriptor) => {
      const moving = this.pushables?.records.get(descriptor.id) || this.events?.transforms.get(descriptor.id);
      if (moving && this.pushables?.records.has(descriptor.id)) return new THREE.Vector3(...descriptor.center).applyMatrix4(moving.matrix).toArray();
      if (moving && descriptor.local) return new THREE.Vector3(...descriptor.center).applyMatrix4(moving.matrix).toArray();
      if (descriptor.center && !descriptor.local) return descriptor.center;
      const mesh = this.named.get(name.slice(2))?.[0];
      if (mesh) { const actor = this.proxyActors.get(name.slice(2)); if (actor) { this.events?.poseActor?.(actor); actor.animation.flushPose(); } return new THREE.Box3().setFromObject(mesh, true).getCenter(new THREE.Vector3()).toArray(); }
    } });
    this.objectStates = new NativeObjectStates(data, { difficulty,
      getMeshes: state => this.stateMeshes(state),
      getBounds: state => this.objectBounds(state),
      onApply: state => { for(const mesh of this.stateMeshes(state)) {
        if(state.alpha!==255&&!mesh.userData.objectMaterial){mesh.material=this.own(applyNativeColorModulation(mesh.material.clone()));mesh.userData.objectMaterial=true;const index=mesh.userData.nativeWorldOwner?.part?.texture;if(index!==undefined)this.worldTextureBindings[index]?.push(mesh.material);}
        if(mesh.userData.objectMaterial){mesh.material.opacity=mesh.userData.nativeWorldOwner?.part?1:state.alpha/255;const transparent=state.alpha<255;if(mesh.material.transparent!==transparent){mesh.material.transparent=transparent;mesh.material.needsUpdate=true;}}
      } },
      onActivate: state => { const bounds=this.objectBounds(state),position=bounds?bounds.min.map((v,i)=>(v+bounds.max[i])*.5):undefined;
        this.sounds.play(state.nativeFlags&0x80000?'engine/xpld':'engine/wybuch',this.objectStates?.tick||0,{position,near:512,far:700});
        const actor=this.proxyActors.get(state.name.toLowerCase()),moving=this.events?.moving.get(state.name.toLowerCase());if(actor)actor.playing=false;if(moving)moving.motion.playing=false;
        this.explosionParticles?.spawnForObject(state);
      },
      enableEnemiesInZone: (zone, enabled) => this.enemies.enableInZone(zone, enabled),
    });
    this.explosionParticles = await createExplosionParticleVisuals(this,{signal});
    this.collisionWorld=new TriangleWorld(data.collisions,256,{objectStates:this.objectStates});
    this.prepareProxyColliders();
    //PD125: only movers, enemies and vehicles change their placement after load.
    this.scene.updateMatrix();this.scene.matrixAutoUpdate=false;
    for(const child of this.scene.children)if(child.userData.nativeWorldOwner?.kind==='static'&&child.userData.motionId===undefined)freezeMatrices(child);
    this.reflections=createSceneReflections(this);
    this.events = new SceneEvents(this,{deferStart:true});
    this.pickupPopupVisuals = await createPickupPopupVisuals(this,this.events.pickupPopups,{signal});
    this.enemies.spawnParticle=record=>this.events.spawnNativeParticle(record);
    this.characterParticles=new NativeCharacterParticleAttachments(this.enemies,{coordinateZ:-1,spawn:r=>this.events.ballistics.spawnEmitter(r),update:(id,r)=>{const g=this.events.ballistics.groups.get(id);if(g)Object.assign(g.record,r);},remove:(id,immediate)=>this.events.ballistics.remove(id,immediate)});
    this.enemies.characterParticles=this.characterParticles;
    this.electricityVisuals = await createElectricityVisuals(this,{signal});
    this.electricHurtVisuals = await createElectricHurtVisuals(this,{signal});
    this.enemyParticleVisuals = await createEnemyParticleVisuals(this,{signal});
    this.waterEntryVisuals = await createWaterEntryVisuals(this,{signal});
    this.anvilParticleVisuals = await createAnvilParticleVisuals(this,{signal});
    this.gloveSmokeVisuals = await createGloveSmokeVisuals(this,{signal});
    this.sparkParticleVisuals = await createSparkParticleVisuals(this,{signal});
    this.stunParticleVisuals = await createStunParticleVisuals(this,{signal});
    this.bossParticleVisuals = await createBossParticleVisuals(this,{signal});
    if(this.enemies.actors.some(a=>a.specialType===4))this.shieldParticleVisuals=await createShieldParticleVisuals(this,{signal});
    this.pickupParticleVisuals = await createWeatherVisuals(this,{signal,textures:{15:'/assets/images/particle/starb.bmp.png'}});
    this.laserVisuals = await createLaserVisuals(this,{signal});
    this.flameVisuals = await createFlameVisuals(this,{signal});
    this.weatherVisuals = await createWeatherVisuals(this,{signal});
    this.quakeVisuals = await createWeatherVisuals(this,{signal,textures:{14:'/assets/images/particle/quake.bmp.png'}});
    this.ballisticVisuals = await createBallisticHazardVisuals(this,{signal});
    this.teleportVisuals = await createTeleportVisuals(this,{signal});
    this.ringVisuals = await createTeleportVisuals(this,{signal,name:'ring'});
    this.impactSmokeVisuals = await createWeatherVisuals(this,{signal,textures:{46:'/assets/images/particle/smoke.bmp.png'}});
    this.ambientVisuals = await createAmbientParticleVisuals(this,{signal});
    this.teleportBVisuals = await createWeatherVisuals(this,{signal,textures:{39:'/assets/images/particle/star1.bmp.png'}});
    this.denisSmokeVisuals = await createDenisSmokeVisuals(this,{signal});
    this.playerParticleVisuals = await createPlayerParticleVisuals(this,{signal});
    this.snowboardParticleVisuals = await createSnowboardParticleVisuals(this,{signal});
    this.vehicleWaterParticleVisuals = await createVehicleWaterParticleVisuals(this,{signal});
    this.vehicleSnowboardParticleVisuals = await createSnowboardParticleVisuals(this,{signal,classId:35});
    this.vehicleHovercraftParticleVisuals = await createVehicleHovercraftParticleVisuals(this,{signal});
    this.seaVisuals=await createNativeSeaVisuals(this,{signal});
    this.characterShadows=await createNativeCharacterShadows(this,{signal});
    this.pushables = new NativePushables(data, {
      isCollidable: record => this.objectStates.collisionEnabled(record.id),
      isBlocked: record => !this.collisionWorld || this.collisionWorld.pushableBlocked(record),
      onUpdate: record => {
        for (const mesh of this.named.get(record.name.toLowerCase()) || [])
          if (mesh.userData.sourceOffset === record.id) mesh.position.fromArray(record.offset);
      },
    });
    this.prepared=true;
    if(!deferActivation)this.activate();
    const spawn = data.spawn?.position || [0, 0, 0]; this.focus = new THREE.Vector3(...spawn);
    this.camera.position.copy(this.focus).add(new THREE.Vector3(0, 250, 450));
    this.camera.lookAt(this.focus.clone().add(new THREE.Vector3(0, 70, 0)));
    if (data.camera) this.applyCamera(0);
    return this;
  }
  /** Select an already prepared shot at the native cut boundary. Constructors
   * have prepared local resources only: scripts/enemy dispatch, autoplay and
   * attachment to the shared audio pool happen exactly once here. */
  activate() {
    if(this.disposed)throw new Error('Cannot activate an unloaded scene');
    if(!this.prepared)throw new Error('Cannot activate a scene before loading completes');
    if(this.activated)return this;
    this.attachSounds?.(this.sounds);
    if(!this.deferInitialEvents){
      const context=createNativeDisabledPlayerContext({coordinateZ:-1}),world=this.collisionWorld;
      this.enemies.floorAt=(position,actor)=>world.floorAt(position,{above:actor.enemyType===1?0:16})?.y;
      Object.assign(this.enemies,nativeEnemyGeometry(world,context));
      this.updateCollisionWorld(world);this.enemies.initialize(context);this.events.start();this.renderEnemies();
    }
    this.sounds.startAutoPlay(0);this.activated=true;
    return this;
  }
  async model(source, signal, textureOverride) {
    signal?.throwIfAborted();
    const models = this.manifest.models || {};
    const key = Object.keys(models).find(k => k.toLowerCase() === source.toLowerCase());
    const info = models[key];
    const url = info?.url || `models/${source}.json`;
    if (!this.models.has(url)) this.models.set(url, loadJSON(url, signal));
    const data = await this.models.get(url);
    const textureURL=textureOverride || data.texture || info?.texture;
    if(!textureURL)throw new Error(`Missing original texture mapping for model: ${source}`);
    const texture = await this.texture(textureURL);
    signal?.throwIfAborted();
    if (this.disposed) throw new Error('Scene was unloaded while loading its model');
    const material = this.own(applyNativeColorModulation(new THREE.MeshBasicMaterial({ map: texture, side: THREE.DoubleSide, alphaTest: data.nativeTextureMode===1?0.5:0 })));
    const mesh = new THREE.Mesh(this.own(geometry(data.mesh)), material); mesh.frustumCulled = false;
    const animation = new ModelAnimation(data, mesh); animation.apply(); this.animations.push(animation);
    const draw=createNativeModelDrawViews(mesh,data).attach();this.modelDraws.set(mesh,draw);
    return { mesh, animation, data, draw };
  }
  cloneModelDraw(source,target) {const draw=cloneNativeModelDrawViews(source,target);if(draw)this.modelDraws.set(target,draw);return draw;}
  removeModelDraw(mesh) {const draw=this.modelDraws.get(mesh);if(draw){draw.dispose();this.modelDraws.delete(mesh);}}
  lightModel(object) {
    const light = createNativeModelLighting(object.data, object.mesh);
    this.lighting.push({ mesh: object.mesh, light }); return light;
  }
  objectBounds(state) {
    if (state.kind === 'pushable') return this.pushables?.records.get(state.id)?.bounds || state.bounds;
    if (state.kind === 'proxy') {
      const actor = this.proxyActors.get(state.name.toLowerCase()), mesh = actor?.mesh;
      if (!mesh) return null;
      this.events?.poseActor?.(actor); actor.animation.flushPose(); //PD107/PD129: an out-of-view proxy may still hold a deferred pose.
      const box = new THREE.Box3().setFromObject(mesh, true);
      return { min: box.min.toArray(), max: box.max.toArray() };
    }
    if (!state.local) return state.bounds;
    const record = this.events?.transforms.get(state.id);
    if (!state.bounds || !record) return null;
    const box = new THREE.Box3(new THREE.Vector3(...state.bounds.min), new THREE.Vector3(...state.bounds.max)).applyMatrix4(record.matrix);
    return { min: box.min.toArray(), max: box.max.toArray() };
  }
  /** Called after script/model poses, before simulation collision queries. */
  refreshProxyQueryBounds(tick){
    for(const entry of this.proxyColliders.values()){
      const {actor}=entry,state=entry.refreshState??={};
      state.motion=actor.animation.motion;state.frame=actor.frame;state.playing=actor.playing;state.reverse=actor.reverse;state.tick=tick;state.flags=actor.flags;
      if(entry.lazy){entry.refreshPending=true;entry.stale=true;}else entry.collider.refreshQueryBounds(state);
    }
  }
  /** PD116: an ordinary proxy's box over all its frames holds every owner box it can
   * have. From here on a query outside that box needs nothing from this proxy, so
   * its per-tick inputs are kept and applied when a query overlaps it. */
  prepareProxyColliders(){
    this.deferProxyPoses=true;resetNativeProxyPoseBudget();
    for(const entry of this.proxyColliders.values()){
      const {actor,collider}=entry;if(actor.flags&0x2000||!actor.data.motions?.length)continue;
      const box=new THREE.Box3();let complete=true;
      for(const motion of actor.data.motions)for(let frame=0;frame<motion.frameCount&&complete;frame++){
        const bounds=collider.queryBounds.frameBounds(motion,frame)?.rounded;
        if(!bounds){complete=false;break;}
        box.expandByPoint(new THREE.Vector3(...bounds.min));box.expandByPoint(new THREE.Vector3(...bounds.max));
      }
      if(!complete)continue;
      entry.lazy=true;entry.maxBox=box;freezeMatrices(actor.mesh);
      //PD155: the poses play will ask for, computed once now.
      const scratch=new Float32Array(actor.data.mesh.sourcePositions.length);
      for(const motion of actor.data.motions)for(let frame=0;frame<motion.frameCount;frame++)for(let quarter=1;quarter<4;quarter++){
        const selection=selectNativeProxyPose({frame,frameCount:motion.frameCount,playing:true,flags:actor.flags,tick:quarter});
        if(selection)try{poseNativeProxyWorld(actor.data,motion,actor.flags&0x100000?motion:actor.data.motions[0],selection,collider.ownerMatrix,scratch);}catch(error){if(!(error instanceof RangeError))throw error;}
      }
      //PD113/PD133: a light that reaches this proxy reads its local vertices, so they are posed first.
      const light=this.dynamicLights.records.find(record=>record.mesh===actor.mesh);
      if(light){const center=box.getCenter(new THREE.Vector3());light.reach=box.clone().expandByVector(box.getSize(new THREE.Vector3()).multiplyScalar(.25).addScalar(32));
       light.beforeRead=()=>{this.events?.poseActor?.(actor);actor.animation.flushPose();};}
    }
  }
  syncProxyColliders(){for(const entry of this.proxyColliders.values())syncProxyEntry(entry,this.collisionWorld);}
  captureProxyQueryBounds(){this.syncProxyColliders();return [...this.proxyColliders].map(([id,{collider}])=>[id,collider.queryBounds.capture()]);}
  restoreProxyQueryBounds(snapshot,{reset=false}={}){
    this.syncProxyColliders();
    if(reset)for(const {collider} of this.proxyColliders.values())collider.restoreQueryBounds(null,{reset:true});
    else for(const [id,state] of snapshot||[])this.proxyColliders.get(id)?.collider.restoreQueryBounds(state);
  }
  /** PD095: an object state's meshes, cached while the scene's name list for it
   * is the same array with the same length (lists are built at load). */
  stateMeshes(state) {
    const list = this.named.get(state.name.toLowerCase()) || EMPTY_MESHES;
    const cache = (this.stateMeshCache ??= new WeakMap()), hit = cache.get(state);
    if (hit && hit.list === list && hit.length === list.length && hit.id === state.id) return hit.meshes;
    const meshes = list.filter(mesh => mesh.userData.sourceOffset === state.id);
    cache.set(state, { list, length: list.length, id: state.id, meshes });
    return meshes;
  }
  updateCollisionWorld(world) {
    this.collisionWorld = world;
    const records = new Map(this.events?.transforms || []);
    for (const [id, record] of this.pushables?.records || []) {
      records.set(id, { ...record, previousMatrix: record.previousMatrix.clone() });
      record.previousMatrix.copy(record.matrix);
    }
    world.setMotionTransforms(records, this.difficulty, this.events?.poseTick);
    for (const entry of this.proxyColliders.values()) {
      const { actor } = entry, state = entry.poseState ??= {};
      state.motion = actor.animation.motion; state.frame = actor.frame; state.playing = actor.playing; state.reverse = actor.reverse; state.tick = this.events?.poseTick ?? 0; state.flags = actor.flags;
      entry.stale = true; entry.scene = this;
      if (!entry.lazy || !entry.bucket || entry.world !== world) syncProxyEntry(entry, world);
    }
    return world;
  }
  syncProxyCollider(entry, world = this.collisionWorld) { syncProxyEntry(entry, world); }
  freezeMatrices(object) { freezeMatrices(object); }
  stepCharacterFade(view) {
    for(const actor of this.enemies?.actors||[])this.characterDistanceFade.step(`enemy:${actor.index}`,actor.position,view);
    this.bossVisuals?.stepCharacterFade(view);
  }
  renderEnemies() {
    for (const actor of this.enemies?.actors || []) {
      const object = this.enemyRenderers.get(actor.sourceIndex); if (!object) continue;
      const alpha=this.characterDistanceFade.alpha(`enemy:${actor.index}`,actor.alpha);
      object.mesh.visible = alpha>0 && Boolean(actor.flags & 1) && !(actor.flags & 32) && actor.scale > 0;
      object.mesh.position.set(actor.position.x, actor.position.y, actor.position.z);
      object.mesh.rotation.set(-(actor.pitchIndex||0)*Math.PI/4096,actor.rotationY,(actor.rollIndex||0)*Math.PI/4096,'ZYX'); object.mesh.scale.setScalar(actor.scale);
      object.mesh.material.opacity = alpha / 255;
      if(object.nativeLight){const color=actor.color??0xffffffff;object.nativeLight.baseColor.splice(0,3,(color>>>16)&255,(color>>>8)&255,color&255);}
      const transparent = alpha < 255;
      //PD126: scene.render keeps a world owner's material transparent at draw time.
      if (!object.mesh.userData.nativeWorldOwner && object.mesh.material.transparent !== transparent) { object.mesh.material.transparent = transparent; object.mesh.material.needsUpdate = true; }
      const v = actor.visualState;
      //PD115: a hidden enemy's pose has no reader.
      if (object.mesh.visible && v?.source && v?.target) object.animation.blend(v.source, v.sourceFrame, v.target, v.targetFrame, v.blend);
    }
  }
  applyCamera(frame) {
    const matrices = this.data.camera?.tracks?.[0]?.worldMatrices;
    if (matrices?.length) {
      const f = Math.max(0, Math.min(matrices.length - 1, frame));
      const matrix = new THREE.Matrix4().fromArray(matrices[Math.floor(f)]);
      matrix.decompose(this.camera.position, this.camera.quaternion, this.camera.scale);
      if (Math.floor(f) + 1 < matrices.length) {
        const pos = new THREE.Vector3(), quat = new THREE.Quaternion(), scale = new THREE.Vector3();
        new THREE.Matrix4().fromArray(matrices[Math.floor(f) + 1]).decompose(pos, quat, scale);
        this.camera.position.lerp(pos, f % 1); this.camera.quaternion.slerp(quat, f % 1);
      }
      return true;
    }
    const frames = this.data.camera?.frames || this.data.camera;
    if (!Array.isArray(frames) || !frames.length) return false;
    const f = frames[Math.min(frames.length - 1, Math.max(0, Math.floor(frame)))];
    if (f.position && f.target) { this.camera.position.fromArray(f.position); this.camera.lookAt(...f.target); return true; }
    return false;
  }
  /** The menu (also used by the credits) fills a portrait view: the reference
   * vertical framing is kept and the sides are cropped. */
  get fillPortrait() { return this.id === 'menu'; }
  aspect(aspect) { applyNativeProjection(this.camera, this.referenceFov, aspect, { fill: this.fillPortrait }); this.sky?.aspect?.(aspect); }
  async soundURLs() {
    const models = await Promise.all(this.models.values());
    const samples = new Set([...models.flatMap(m => m.soundEvents || []).map(c => c.sample), ...[...this.sounds.objects.values()].map(s => s.sample), ...[...this.sounds.active.values()].map(s => s.sample)]);
    return [...samples].map(sample => this.sounds.assets.get(sample.toLowerCase())?.url).filter(Boolean);
  }
  /** PD131: scene children that can hold a sea, particle or shadow draw. A world
   * owner and its draw views are all on the world layer. */
  laterPassRoots(){
    const roots=this.laterRoots??=[];roots.length=0;
    for(const child of this.scene.children)if(!(child.userData.nativeWorldOwner&&child.layers.mask===1&&!child.userData.nativeParticleOrder))roots.push(child);
    return roots;
  }
  /** PD107: objects whose conservative bounds are outside the view skip every
   * per-frame step below and are not drawn. Their state is rebuilt on the first
   * frame they are back in view, so nothing they would have drawn is lost. */
  cullDraws() {
    const cull=this.renderCull??=new RenderCull();this.camera.updateWorldMatrix(true,false);cull.begin(this.camera);
    for(const {actor,collider,maxBox} of this.proxyColliders.values()){
      const mesh=actor.mesh,draw=this.modelDraws.get(mesh);if(!draw)continue;
      const culled=!!maxBox&&collider.usesCanonicalPose&&draw.emptyControl&&!mesh.userData.nativeWorldOwner?.exploded&&!(actor.flags&0x2000)&&!cull.boxVisible(maxBox);
      mesh.userData.nativeCulled=culled;draw.object.visible=!culled;
    }
    for(const mesh of this.bonusVisuals?.objects??[]){
      const sphere=mesh?.userData.nativeCullSphere;if(!sphere)continue;
      const draw=this.modelDraws.get(mesh),culled=!!draw&&draw.emptyControl&&!mesh.userData.nativeWorldOwner?.exploded&&!cull.sphereVisible(sphere,mesh);
      mesh.userData.nativeCulled=culled;if(draw)draw.object.visible=!culled;
    }
  }
  render() {
    this.objectStates?.apply(); //PD112: once per presented frame; its writes are read below.
    this.cullDraws();
    //PD129: display poses for this frame's proxies in view.
    if(this.deferProxyPoses)for(const actor of this.events.actors.values())if(!actor.mesh.userData.nativeCulled)this.events.poseActor(actor);
    this.proceduralCollection.beforeRender(); //494cc0 precedes all owner activation.
    this.sky?.updateFog(this.scene.fog);
    this.events.particleScheduler.syncRenderSlots();
    this.bossVisuals?.updateProjectiles(this.projectiles?.items.values()||[]);
    for (const { mesh, light } of this.lighting) if (mesh.visible&&!mesh.userData.nativeCulled) light.update(this.camera);
    this.camera.updateWorldMatrix(true,false);
    this.dynamicLights.update(this.events.particleScheduler.lights,{
      view:nativeParticleViewFromPreparedMatrix(this.camera.matrixWorldInverse),coordinateZ:-1,farClip:this.camera.far,
      planes:adaptedLightPlanes(nativeParticlePlanes(nativeProjection(this.referenceFov).angle),this.camera.aspect),
    });
    this.explosionParticles?.update();
    const electricity=this.events.electricity;
    this.electricityVisuals?.update(electricity.beams.values(),electricity.visualJitterY,electricity.visualJitterWidth);
    updateParticleVisual(this.electricHurtVisuals,this.events?.electricHurt);
    updateParticleVisual(this.enemyParticleVisuals,this.events?.enemyParticles);
    updateParticleVisual(this.waterEntryVisuals,this.events?.waterEntry);
    updateParticleVisual(this.anvilParticleVisuals,this.events?.anvilParticles);
    updateParticleVisual(this.gloveSmokeVisuals,this.events?.gloveSmoke);
    updateParticleVisual(this.sparkParticleVisuals,this.events?.sparkParticles);
    updateParticleVisual(this.stunParticleVisuals,this.events?.stunParticles);
    updateParticleVisual(this.bossParticleVisuals,this.events?.bossParticles);
    updateParticleVisual(this.shieldParticleVisuals,this.events?.shieldParticles);
    updateParticleVisual(this.pickupParticleVisuals,this.events?.pickupParticles);
    this.laserVisuals?.update(this.events?.lasers.beams.values()||[]);
    updateParticleVisual(this.flameVisuals,this.events?.flames);
    updateParticleVisual(this.weatherVisuals,this.events?.weather);
    updateParticleVisual(this.quakeVisuals,this.events?.quake);
    updateParticleVisual(this.ballisticVisuals,this.events?.ballistics);
    updateParticleVisual(this.teleportVisuals,this.events?.teleport);
    updateParticleVisual(this.ringVisuals,this.events?.ring);
    updateParticleVisual(this.impactSmokeVisuals,this.events?.impactSmoke);
    updateParticleVisual(this.ambientVisuals,this.events?.ambient);
    updateParticleVisual(this.teleportBVisuals,this.events?.teleportB);
    updateParticleVisual(this.denisSmokeVisuals,this.events?.denisSmoke);
    updateParticleVisual(this.playerParticleVisuals,this.events?.playerParticles);
    updateParticleVisual(this.snowboardParticleVisuals,this.events?.snowboardParticles);
    updateParticleVisual(this.vehicleWaterParticleVisuals,this.events?.vehicleWaterParticles);
    updateParticleVisual(this.vehicleSnowboardParticleVisuals,this.events?.vehicleSnowboardParticles);
    updateParticleVisual(this.vehicleHovercraftParticleVisuals,this.events?.vehicleHovercraftParticles);
    this.characterShadows?.update();
    this.authoredBillboards?.update();
    this.pickupPopupVisuals?.update();
    this.environmentUVs.update();
    this.objectExplosions.beforeRender(this.objectStates?.tick||0);
    for(const [mesh,draw]of this.modelDraws){
      if(mesh.userData.nativeCulled)continue;
      if(mesh.userData.nativeWorldOwner||mesh.userData.nativeParticleOrder)mesh.material.transparent=true;
      draw.update();
    }
    prepareNativeWorldRendering(this);
    for(const display of this.proxyDisplays.values())if(!display.mesh.userData.nativeCulled){display.prepare(this.events.poseTick??0);display.mesh.userData.nativeWorldOnly=display.active;}
    flushPendingPoses(); //PD093: display poses deferred from this frame's ticks.
    const proceduralView=nativeParticleViewFromPreparedMatrix(this.camera.matrixWorldInverse),proceduralVisibility={
      farClip:this.camera.far,planes:adaptedParticlePlanes(nativeParticlePlanes(nativeProjection(this.referenceFov).angle),this.camera.aspect),
    };
    activateNativeProceduralWorld(this,proceduralView,proceduralVisibility);
    this.seaVisuals?.activateProcedural();
    this.shieldParticleVisuals?.activateProcedural(this.events.shieldParticles,proceduralView,proceduralVisibility);
    this.pickupPopupVisuals?.prepareRender();
    this.reflections?.update();
    //PD106: a control mesh with a suppressed range would only add an empty draw.
    const emptied=this.emptiedControls??=[];emptied.length=0;
    for(const [mesh,draw]of this.modelDraws)if(mesh.layers.mask&&draw.emptyControl){emptied.push(mesh,mesh.layers.mask);mesh.layers.mask=0;}
    (this.proxyBatches??=new NativeProxyBatches(this)).update(this.proxyDisplays.values(),emptied); //PD140
    for(const display of this.proxyDisplays.values())if(!display.mesh.userData.nativeCulled&&display.draw?.object.visible!==false)display.register(); //PD151
    const preparedScene=this.scene; //PD138
    preparedScene.traverseVisible(object=>{const materials=object.material;if(!materials)return;
      if(Array.isArray(materials)){for(const material of materials){prepareNativeFogMaterial(material);prepareNativeAdditiveMaterial(preparedScene,object,material);}}
      else{prepareNativeFogMaterial(materials);prepareNativeAdditiveMaterial(preparedScene,object,materials);}
    });
    const fraction=nativeBackgroundSplitFraction(this.skyType,this.backgroundPitch);
    try{renderNativeScenePasses(this.renderer,this.scene,this.camera,{backgroundSplit:fraction===null?null:{fraction,lower:this.backgroundColor2},laterRoots:this.laterPassRoots()});}finally{
      for(let i=0;i<emptied.length;i+=2)emptied[i].layers.mask=emptied[i+1];
      this.objectExplosions.afterRender();
    }
  }
  dispose() {
    this.sounds?.dispose();
    this.reflections?.dispose();
    this.playerHurtVisuals?.dispose();
    this.playerAccessoryVisuals?.dispose();
    this.pickupPopupVisuals?.dispose();
    this.characterShadows?.dispose();
    this.authoredBillboards?.dispose();
    this.seaVisuals?.dispose();
    this.dynamicLights.dispose();
    this.environmentUVs.dispose();
    this.objectExplosions.dispose();
    this.explosionParticles?.dispose();
    this.laserVisuals?.dispose();
    this.flameVisuals?.dispose();
    this.weatherVisuals?.dispose();
    this.quakeVisuals?.dispose();
    this.ballisticVisuals?.dispose();
    this.teleportVisuals?.dispose();
    this.ringVisuals?.dispose();
    this.impactSmokeVisuals?.dispose();
    this.ambientVisuals?.dispose();
    this.teleportBVisuals?.dispose();
    this.denisSmokeVisuals?.dispose();
    this.playerParticleVisuals?.dispose();
    this.snowboardParticleVisuals?.dispose();
    this.vehicleWaterParticleVisuals?.dispose();
    this.vehicleSnowboardParticleVisuals?.dispose();
    this.vehicleHovercraftParticleVisuals?.dispose();
    this.playerIdleVisuals?.dispose();
    this.deathAngelVisuals?.dispose();
    this.vehicleVisuals?.dispose();
    this.bossVisuals?.dispose();
    this.electricityVisuals?.dispose();
    this.electricHurtVisuals?.dispose();
    this.enemyParticleVisuals?.dispose();
    this.waterEntryVisuals?.dispose();
    this.anvilParticleVisuals?.dispose();
    this.gloveSmokeVisuals?.dispose();
    this.sparkParticleVisuals?.dispose();
    this.stunParticleVisuals?.dispose();
    this.bossParticleVisuals?.dispose();
    this.shieldParticleVisuals?.dispose();
    this.pickupParticleVisuals?.dispose();
    this.sky?.dispose();
    this.proceduralTextures?.dispose();
    if(this.ownsProceduralCollection)this.proceduralCollection.dispose();
    this.shadows?.dispose();
    for(const display of this.proxyDisplays.values())display.dispose();this.proxyDisplays.clear();
    for(const draw of this.modelDraws.values())draw.dispose();this.modelDraws.clear();
    for (const { light } of this.lighting) light.dispose();
    this.lighting.length = 0; this.enemyRenderers.clear(); this.proxyColliders.clear(); this.collisionWorld = null;
    this.disposed = true; for (const resource of this.resources) resource.dispose();
    this.resources.clear(); this.scene.clear(); this.models.clear(); this.textures.clear(); this.animations.length = 0; this.named.clear(); this.proxyActors.clear();
  }
}
