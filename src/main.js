import {nativeFilmSkyTick} from './game/film-sky-clock.js';
import {nativeRescaleImage} from './native-rescale.js';
import {FrontendMenuView,NativeMenuTransition,assignNativeBinding,nativeBrightnessGamma} from './frontend-menus.js';
import './frontend-menus.css';
import {PreparedFilmCollection} from './film-collection.js';
import {OriginalFont, OriginalMenu, OriginalLoading, splashOpacity} from './startup-ui.js';
import {nativeParticleViewMatrix,nativeParticleViewFromPreparedMatrix,nativeParticlePlanes,adaptedParticlePlanes} from './particle-visibility.js';
import {nativeProjection} from './projection.js';
import * as THREE from 'three';
import './style.css';
import './touch-controls.css';
import { OriginalScene } from './scene.js';
import { loadJSON, loadText, assetURL } from './assets.js';
import { ActionInput, ACTIONS, attachInput } from './platform/input.js';
import { attachTouchStick, isTouchDevice, touchControlsEnabled } from './platform/touch-controls.js';
import { installClickFullscreen, rememberStartupLogos, startupLogosSeen } from './platform/startup-once.js';
import { navigateMenuControls } from './platform/menu-input.js';
import { MovieSkipControl } from './platform/movie-skip.js';
import { StartupVideoPlayback, installStartupAudioUnlock } from './platform/startup-playback.js';
import { BrowserStore } from './platform/storage.js';
import { DEFAULT_SETTINGS, RESOLUTIONS, renderDimensions, TOUCH_AUTO_PIXELS } from './platform/settings.js';
import { FrameLimiter, fastSrgbOutput } from './render-quality.js';
import { SimulationClock } from './platform/clock.js';
import { NativeProceduralClock } from './game/procedural-clock.js';
import { NativeProceduralTextureCollection } from './procedural-texture.js';
import { GameAudio, nativeMusicURL, nativeMusicTrack, nativeMusicLoops } from './audio.js';
import { NativePickups } from './game/pickups.js';
import { nativeBonusModelFrame } from './game/pickup-popups.js';
import { nativeSoundListener } from './game/sound-listener.js';
import {NativePlayerWaterEffects} from './game/player-water-effects.js';
import { NativeLifecycle } from './game/lifecycle.js';
import { NativeFallRecovery, nativeSeaHeight } from './game/fall-recovery.js';
import { NativePlayerFallVoice } from './game/player-fall-voice.js';
import { NativePlayerActionAudio } from './game/player-action-audio.js';
import { NativeCamera } from './game/camera.js';
import { InventoryHUD, nativeBossHud } from './hud.js';
import { NativeSoundEvents, PICKUP_SAMPLES } from './game/sound-events.js';
import { NativeCampaign } from './game/campaign.js';
import { NativeCheatMatcher, parseNativeCheats } from './game/cheats.js';
import { queueNativeSceneTransition } from './game/scene-transition.js';
import { NativeTransitionPresentation } from './game/transition-presentation.js';
import { nativeFilmTransition, nativeFilmOpening } from './game/film-transition.js';
import { createNativeTransitionMaskOverlay } from './transition-mask-overlay.js';
import { WorldMapView } from './world-map.js';
import { NativeCombat, findWorldMeleeTargets } from './game/combat.js';
import { createNativeShadows, heroShadowState } from './shadows.js';
import { NativePlayerEffects } from './game/player-effects.js';
import { createNativeDisabledPlayerContext } from './game/disabled-player.js';
import { createEnemyHistory } from './game/enemies.js';
import { NativeBosses } from './game/bosses.js';
import { NativeCredits, CreditsView } from './credits.js';
import { nativeSegmentIntersection, nativeSphereIntersectsPolygon } from './game/native-camera-collision.js';
import { NativeProjectiles } from './game/projectiles.js';
import { createBossVisuals } from './boss-visuals.js';
import { createVehicleRuntime } from './vehicle-visuals.js';
import { NativeVehicleEffectEmitters } from './game/vehicle-effect-emitters.js';
import { nativeVehicleEmitterVertices } from './game/vehicle-emitter-vertices.js';
import { NativePlayerContacts } from './game/player-contacts.js';
import { cameraRelativeAllowsFollow } from './game/camera-relative-controls.js';
import { NativePlayerLedge } from './game/ledge.js';
import { NativePlayerSliding } from './game/sliding.js';
import { NativePlayerEffectEmitters } from './game/player-effect-emitters.js';
import { captureNativePlayerArchive,restoreNativePlayerArchive } from './game/player-archive.js';
import { createPlayerIdleVisuals } from './player-idle-visuals.js';
import { createPlayerAccessoryVisuals } from './player-accessories.js';
import { createPlayerHurtVisuals } from './player-hurt-visuals.js';
import { NativePlayerBonePresentation, applyPlayerBonePresentation } from './game/player-bone-presentation.js';
import { createDeathAngelVisuals } from './death-angel-visuals.js';
import { nativeEnemyGeometry } from './game/enemy-geometry.js';

const $ = selector => document.querySelector(selector);
let store, settings = { ...DEFAULT_SETTINGS }, scene, manifest, renderer, loading, mode = 'boot', priorMode = 'menu', sceneTime = 0, cutIndex = 0, player = null, hero = null, difficulty = 'normal';
// Original BSS history survives level changes as well as checkpoint retries.
const gloveSmokeState={glovePosition:[0,0,0],runSmokeCount:0};
const enemyHistory=createEnemyHistory();
const proceduralClock=new NativeProceduralClock();
let proceduralResources=new NativeProceduralTextureCollection({getPhase:()=>proceduralClock.phase});
function resetProceduralResources(){proceduralResources.dispose();proceduralClock.resetResources();proceduralResources=new NativeProceduralTextureCollection({getPhase:()=>proceduralClock.phase});}
const disabledPlayerContext=createNativeDisabledPlayerContext({coordinateZ:-1});
let storageProblem = '', movieResolve, mediaPaused = false, captureAction = null, bootStarted = false, pickups = null, lifecycle = null, sceneTicks = 0, checkpointGraphic = null, followCamera = null;
//0045b770 sets menu.enable0055ace8 on every scene load; the map keeps whichever scene
//was loaded last (the menu, or the level left by Back To Map).
let sceneMenuEnabled = false;
let campaign, mapView, cheatMatcher = null, pendingTransition = null, filmKind = 'intro', filmFinishing = false, combat = null, heroShadow = null, gloveGraphic = null;
let credits = null, creditsView, creditsMetadata;
let transitionOverlay;
let startupUI, originalFont, mainMenuView, difficultyView, loadingView, filmCollection, filmPreparation, filmShotDurations=[];
let frontendMetadata, optionsView, slotsView, pauseView, menuSounds, difficultyAdapter, frontendReady=false, menuPreview=false, menuTransition, menuChange=null, uiTick=0, uiElapsed=0, uiPrevious=null, difficultyFocus=1, menuSliderRepeat={control:null,direction:0,next:0};
const transitionPresentation = new NativeTransitionPresentation();
// PD087: at most 10 ticks (80 ms) per rendered frame; slower devices run in slow motion.
const clock = new SimulationClock(1 / 125, { maxStepsPerFrame: 10 }), input = new ActionInput(), audio = new GameAudio(settings);
let videoPlayback = null, startupLogos = null;
//PD159: fullscreen on the first click or tap; registered on window so tap-to-skip cannot swallow it.
installClickFullscreen({target:window,element:$('#game'),document,exclude:event=>!!event.target?.closest?.('#fullscreen')});
// Register before hold-to-skip, which consumes E and touch events.
installStartupAudioUnlock({target:window,document,unlockAudio:()=>audio.unlock(),getVideo:()=>videoPlayback,onError:error=>status(error.message)});
// Touch screens skip films and logos with a single press anywhere (no button).
// Controls, open dialogs and a paused video (whose tap resumes it) keep their taps.
const movieSkip = new MovieSkipControl({root:$('#movie-skip'),button:$('#movie-skip-button'),progress:$('#movie-skip-progress'),
  isTapMode:e=>touchControlsEnabled(settings.touch,{device:touchDevice,touched:touchSeen})||(settings.touch!=='off'&&e?.pointerType==='touch'),
  canTap:e=>!mediaPaused&&!document.querySelector('dialog[open]')&&!e.target?.closest?.('button,a,input,select,textarea,summary,label,dialog,footer,#pause')});
const inventory = new InventoryHUD($('#inventory-hud'), $('#inventory-coin canvas'));
try { store = new BrowserStore(localStorage); settings = store.settings(); } catch (e) { storageProblem = e.message; }
const status = (text = '') => { $('#status').textContent = text; };
/** Each original play call supplies its own position and near/far range;
 * soundPosition null is a non-positional play (49e620 position 0). */
function nativeEventSoundOptions(event){
  const options={position:Object.hasOwn(event,'soundPosition')?event.soundPosition:event.actor?.position};
  if(event.soundNear!==undefined){options.near=event.soundNear;options.far=event.soundFar;}
  return options;
}
function message(title, body) { input.clear(); $('#message-title').textContent = title; $('#message-body').textContent = body; $('#message').showModal(); }
function showMode(next) {
  mode = next; $('#game').dataset.mode=mode; $('#splash').hidden=mode!=='splash'; $('#gate').hidden = mode !== 'gate'; $('#menu').hidden = !['menu','credits'].includes(mode);
  syncIntroSkip();
  $('#credits').hidden = mode !== 'credits';
  if (mode !== 'credits') { $('#menu .menu-items').hidden = false; $('#menu .menu-items').style.transform = ''; }
  $('#pause').hidden = mode !== 'paused'; $('#hud').hidden = !['playing', 'inspect'].includes(mode);
  $('#movie').hidden = mode !== 'video';
  $('#world-map').hidden = mode !== 'worldmap' && !(mode === 'paused' && priorMode === 'worldmap');
  syncTouchControls();
  input.clear(); resize();
  $('#inventory-hud').hidden = $('#inventory-coin').hidden = mode !== 'playing' && !(mode === 'paused' && priorMode === 'playing');
  $('#level-name').hidden = mode === 'playing';
  $('#hud').classList.toggle('boss-hud',mode==='playing'&&Boolean(nativeBossHud(scene?.bosses)));
  if (mode === 'playing') $('#view').focus({ preventScroll: true });
}
function resize() {
  if (!renderer) return;
  const rect = $('#stage').getBoundingClientRect();
  const gl = renderer.getContext();
  //PD091: a lost context reports null limits; keep the last size until restored.
  if (gl.isContextLost()) return;
  const maximum = Math.min(renderer.capabilities.maxTextureSize, gl.getParameter(gl.MAX_RENDERBUFFER_SIZE));
  //PD090: Auto on phones and tablets keeps a 1280×720 pixel budget.
  const d = renderDimensions(settings, rect.width, rect.height, devicePixelRatio, maximum, undefined, { autoPixels: touchDevice ? TOUCH_AUTO_PIXELS : Infinity });
  renderer.setPixelRatio(1); renderer.setSize(d.width, d.height, false);
  const width = Math.min(rect.width, rect.height * d.aspect), height = width / d.aspect;
  renderer.domElement.style.width = `${width}px`; renderer.domElement.style.height = `${height}px`;
  const viewRect=renderer.domElement.getBoundingClientRect();
  inventory.resize(viewRect);
  if(mode==='paused'&&priorMode==='playing'&&player)inventory.draw(player,scene?.boundaryRenderTick??sceneTicks,scene.id,scene.vehicles,scene.bosses);
  $('#hud').style.setProperty('--inventory-row-bottom',`${viewRect.top+76*Math.min(viewRect.width/640,viewRect.height/480)}px`);
  //hud.js draws the glove/coin/checkpoint row in the bottom 70 logical units; touch buttons sit above it.
  $('#game').style.setProperty('--inventory-bottom-row',`${innerHeight-viewRect.bottom+70*Math.min(viewRect.width/640,viewRect.height/480)}px`);
  transitionOverlay?.resize(viewRect);
  scene?.aspect(d.aspect);
  const creditsWidth = Math.min(rect.width, rect.height * 4/3);
  Object.assign($('#credits').style, { width: `${creditsWidth}px`, height: `${creditsWidth * .75}px` });
  $('#render-dimensions').textContent = `${d.base.width} × ${d.base.height} base → ${d.width} × ${d.height} effective${d.fallback ? ' (reduced to the browser graphics limit)' : ''}${d.budgeted ? ' (touch-device Auto budget; choose a resolution preset for more)' : ''}`;
  $('#scale-value').textContent = `${settings.renderScale}%`;
  window.__kao.dimensions = d;
}
window.__kao = { get credits() { return credits?.view(); }, get vehicle() {const v=scene?.vehicles;return v?{active:v.active?.id||null,timer:v.timer,lastDetach:v.lastDetach,records:v.records.map(r=>({id:r.id,position:{...r.position},dead:r.dead,attached:r.attached}))}:null;}, get mode() { return mode; }, get scene() { return scene?.id; }, get tick() { return sceneTicks; }, get state() { return player ? { ...player.position, yawUnits:player.yawUnits, animation: player.animation, frame: player.frame, health: player.health, coins: player.coins, gloves: player.gloves, lives: player.lives, checkpoints: player.checkpoints, deathTicks: player.deathTicks, fallTicks:player.fallTicks } : null; }, get resources() { return renderer?.info.memory; }, get actors() { return scene?.enemies.actors.map(a=>({index:a.index,id:a.id,position:{...a.position},state:a.state,flags:a.flags,frame:a.frame})) || []; }, get combat() { return combat?.projectile ? { tick:combat.projectile.tick, duration:combat.projectile.duration, position:{...combat.projectile.renderPosition} } : null; }, get pendingSystems() { return [...(scene?.playerContacts?.pending || []), ...(scene?.vehicles?.pending || []), ...(scene?.vehicleEffectEmitters?.pending || []), ...(scene?.events.vehicleSnowboardParticles.pending || []), ...(scene?.enemies.pending || []), ...(scene?.bosses?.pending || []), ...(scene?.events.electricity.pending || []), ...(scene?.events.particleVisibility.pending || []), ...(scene?.objectStates.pending || [])]; }, get audio() { return {voices:audio.voices.size,buffers:audio.buffers.size,state:audio.context?.state,physical:audio.nativeRuntime?.physical.size??0,emitters:audio.nativeRuntime?.pool.ids.size??0,owners:audio.nativeRuntime?.owners.size??0,timeMilliseconds:audio.nativeRuntime?.timeMilliseconds??0}; }, get camera() { return followCamera ? {position:followCamera.position,angles:followCamera.angles,lookTicks:followCamera.lookTicks} : null; }, get map() { return campaign?.state ? campaign.mapState() : null; }, get missingModels() { return scene?.missingModels; }, get unsupportedEvents() { return [...(scene?.events.events.unsupported.keys() || [])]; } };
Object.defineProperties(window.__kao, {
  rendering:{get(){
    if(!scene)return null;
    const layers={},moons=[],particleOrder={visible:0,unassigned:[],opaque:[]},worldOrder={visible:0,unassigned:[],opaque:[]};
    scene.scene.traverse(o=>{
      if(o.isMesh||o.isLine)layers[o.layers.mask]=(layers[o.layers.mask]||0)+1;
      if(/^native-moon\d*$/.test(o.name))moons.push({name:o.name,visible:o.visible,vertices:o.geometry.getAttribute('position').count});
      if((o.isMesh||o.isLine)&&o.geometry.drawRange.count!==0){
        let shown=o.visible;o.traverseAncestors(a=>{shown=shown&&a.visible;});
        const materials=Array.isArray(o.material)?o.material:[o.material];
        const order=shown&&(o.layers.mask===2?particleOrder:o.layers.mask===1&&!materials.some(m=>m.isShaderMaterial)?worldOrder:null);
        if(order){order.visible++;if(!o.userData[order===particleOrder?'nativeParticleOrder':'nativeWorldOrder'])order.unassigned.push(o.name);if(materials.some(m=>!m.transparent))order.opaque.push(o.name);}
      }
    });
    const sea=scene.seaVisuals;
    const shadows=[...(scene.characterShadows?.entries||[])].map(([id,e])=>({id,type:e.type,visible:e.mesh.visible,layer:e.mesh.layers.mask,vertices:e.mesh.geometry.getAttribute('position').count,alpha:e.state?.effectiveAlpha??null,floor:Boolean(e.state?.hit),renderPass:e.state?.renderPass??null}));
    const reflections=(scene.reflections?.visuals?.entries||[]).map(e=>({kind:e.kind??'pickup',index:e.index,visible:e.mesh.visible,lighting:e.lighting??'sprite',passes:e.draw?e.draw.views.filter(v=>v.mesh.visible).map(v=>v.mesh.userData.nativeWorldOrder?.pass):[0]}));
    return{layers,moons,shadows,particleOrder,worldOrder,reflections,sea:{...scene.sea,visible:sea?.object.visible,vertices:sea?.mesh?.geometry.getAttribute('position').count??0,layer:sea?.mesh?.layers.mask??null,wave:sea?.object.position.y??0},characterFades:scene.characterDistanceFade?.capture(),calls:renderer.info.render.calls};
  }},
  lifecycle:{get(){return lifecycle?{lastLoadTick:lifecycle.suspension.lastLoadTick,suspended:lifecycle.suspension.active(sceneTicks),checkpointTick:pickups.checkpoint?.tick??null}:null;}},
  particles:{get(){const pool=scene?.events.particleScheduler;return pool?{simulationTick:pool.lastSimulation,renderBatch:pool.lastRenderBatch,slots:pool.slots.filter(Boolean).map(s=>({classId:s.classId,manager:s.name,id:s.id}))}:null;}},
  music:{get(){return {track:audio.track,time:audio.music.currentTime,paused:audio.music.paused};}},
  outputSampleRate:{get(){return audio.context?.sampleRate??null;}},
  audioListener:{get(){return audio.listener?structuredClone(audio.listener):null;}},
  playerLeave:{get(){const archive=campaign?.active?.archive;return player?{...player.leave.capture(),renderScale:player.leave.renderScale,meshScale:hero?.mesh.scale.toArray()??null,transition:pendingTransition?{...pendingTransition}:null,parentArchive:archive?{sceneId:archive.sceneId,tick:archive.world.world.sceneTicks,position:{...archive.world.player.position}}:null}:null;}},
  transitionPresentation:{get(){return transitionPresentation.capture();}},
  proceduralClock:{get(){return proceduralClock.capture();}},
  proceduralResources:{get(){return proceduralResources.capture();}},
  playerPhase:{get(){return player?.capturePhase()??null;}},
  playerControls:{get(){return player?{sourceAnimation:player.sourceAnimation,animation:player.animation,sourceFrame:player.sourceFrame,targetFrame:player.targetFrame,blendFrames:player.blendFrames,flags:[...player.sampledFlags],cachedControls:{...player.cachedControls},directionDelay:{...player.directionDelay},inputState:{...player.inputState},animationBreak:player.animationBreak}:null;}},
  returnDispatch:{get(){return scene?.returnDispatch?structuredClone(scene.returnDispatch):null;}},
  entryDispatch:{get(){return scene?.entryDispatch?structuredClone(scene.entryDispatch):null;}},
  retryDispatch:{get(){return scene?.retryDispatch?structuredClone(scene.retryDispatch):null;}},
  retryPresentation:{get(){return player?.retryPresentation?{retained:player.retryPresentation,meshPosition:hero?.mesh.position.toArray(),visual:player.visualState}:null;}},
  checkpointDispatch:{get(){return scene?.checkpointDispatch?structuredClone(scene.checkpointDispatch):null;}},
  playerPresentation:{get(){return {hurt:scene?.playerHurtVisuals?{visible:scene.playerHurtVisuals.mesh.visible,alpha:scene.playerHurtVisuals.mesh.material.opacity}:null,accessories:[...(scene?.playerAccessoryVisuals?.objects??[])].map(([name,object])=>({name,visible:object.mesh.visible,alpha:object.mesh.material.opacity,matrix:object.mesh.matrix.toArray(),heroTexture:object.mesh.material.map===hero?.mesh.material.map}))};}},
  deathPresentation:{get(){const v=scene?.deathAngelVisuals;return v?{...v.controller.visualState,angelVisible:v.object.mesh.visible,heroVisible:hero?.mesh.visible,heroOpacity:hero?.mesh.material.opacity,shadowVisible:heroShadow?.mesh.visible}:null;}},
});
window.addEventListener('resize', resize);
window.addEventListener('keydown', e => {
  if (captureAction) {
    e.preventDefault();e.stopImmediatePropagation();if(e.repeat)return;input.suppressKey(e.code);
    const action=captureAction;
    if(optionsView?.kind==='controls'&&$('#frontend-options').open){
      settings.bindings=assignNativeBinding(settings.bindings,action,e.code);
      for(const [name,definition] of Object.entries(ACTIONS))input.bindings[name]=[...(settings.bindings[name]??definition.keys)];
      captureAction=null;optionsView.setPage('controls',{bindings:settings.bindings});
      optionsView.controls.find(control=>control?.getAttribute('aria-label')?.startsWith(optionsView.rows.find(row=>row.bindingAction===action).text+':'))?.focus();
      savePreferences();
    }else{settings.bindings[action]=[e.code];input.bindings[action]=[e.code];captureAction=null;}
    bindings();return;
  }
  if(menuChange?.transitioning&&['Enter','Space','Escape','ArrowUp','ArrowDown','ArrowLeft','ArrowRight'].includes(e.code)){e.preventDefault();e.stopImmediatePropagation();return;}
  if(optionsView?.kind==='controls'&&$('#frontend-options').open&&['Delete','Backspace'].includes(e.code)){
    const row=optionsView.rows[Number(document.activeElement?.dataset.menuRow)];
    if(row?.bindingAction){e.preventDefault();e.stopImmediatePropagation();settings.bindings=assignNativeBinding(settings.bindings,row.bindingAction,null);input.bindings[row.bindingAction]=[];optionsView.setPage('controls',{bindings:settings.bindings});optionsView.controls.find(control=>control?.dataset.menuRow===String(optionsView.rows.indexOf(optionsView.rows.find(r=>r.bindingAction===row.bindingAction))))?.focus();savePreferences();return;}
  }
  //458c84-458cc9 move a slider only by held left/right in 0.01 steps; block the
  //browser's own range jumps (Home is also the default Camera Home key).
  if(['Home','End','PageUp','PageDown'].includes(e.code)&&document.activeElement?.matches?.('.frontend-menu-range'))e.preventDefault();
  const menuArrow={ArrowUp:'forward',ArrowDown:'backward',ArrowLeft:'turnLeft',ArrowRight:'turnRight'}[e.code];
  const nativeMenu=['menu','paused'].includes(mode)&&!document.querySelector('dialog[open]:not(.original-submenu):not(#difficulty)');
  if(menuArrow&&nativeMenu){
    e.preventDefault();e.stopImmediatePropagation();
    if(input.observeKey(e.code,true,e.repeat))input.setSource(`menu-key:${e.code}`,[menuArrow]);
    return;
  }
  if (e.code === 'F2') { e.preventDefault(); $('#inspection').hidden = !$('#inspection').hidden; }
  if (mode === 'credits' && ['Enter','Escape'].includes(e.code)) { e.preventDefault(); e.stopImmediatePropagation(); if (!e.repeat) { if (e.code === 'Enter') credits.next(sceneTicks); else credits.escape(sceneTicks); } return; }
  if (mode === 'gate' && e.code === 'Enter') { e.preventDefault(); start(); }
  // Startup videos additionally support the requested E/touch hold control.
  // Other original skip keys stay blocked; engine-film Escape is unchanged.
  if (mode === 'video' && ['Escape','Enter','Space'].includes(e.code)) { e.preventDefault(); e.stopImmediatePropagation(); return; }
  if (mode === 'intro' && e.code === 'Escape') { e.preventDefault(); e.stopImmediatePropagation(); finishFilm(); }
}, true);
window.addEventListener('keyup',e=>input.removeSource(`menu-key:${e.code}`),true);
//4b1580 reads JUMP and the sequence keys as held actions; only Return enters a
//level (4588f0). A focused map region button would otherwise turn Space, or
//Enter during a held JUMP, into a launch, so on the map they feed input instead.
window.addEventListener('keydown',e=>{
  if(mode!=='worldmap'||!e.target.closest?.('#world-map')||document.querySelector('dialog[open]'))return;
  const jump=input.bindings.jump?.includes(e.code);
  if(!jump&&!(input.held.has('jump')&&['Enter','NumpadEnter','Space'].includes(e.code)))return;
  e.preventDefault();if(!e.repeat)input.key(e.code,true);
},true);
window.addEventListener('keyup',e=>{
  if(mode==='worldmap'&&e.target.closest?.('#world-map')&&(input.bindings.jump?.includes(e.code)||e.code==='Space'))e.preventDefault();
},true);
//Hotkey table4ccf40: P (scancode0x19, edge, release builds too) calls405a80,
//which toggles pause bit1 of632cb4 only when the scene's menu.enable is0.
window.addEventListener('keydown',e=>{
  if(e.code!=='KeyP'||e.repeat||mode!=='playing'||!scene||scene.props['menu.enable']==='1'||document.querySelector('dialog[open]'))return;
  e.preventDefault();toggleHotkeyPause();
},true);
attachInput(input, { onBlur: () => { cancelBindingCapture(); pause({focusLoss:true}); } });
// Touch screens: detected up front, and on the first real touch anywhere (Auto).
const touchDevice = isTouchDevice();
const frameLimiter = touchDevice ? new FrameLimiter() : null;
let touchSeen = false;
function syncTouchControls() {
  const touch = mode === 'playing' && touchControlsEnabled(settings.touch, { device: touchDevice, touched: touchSeen });
  if ($('#touch').hidden !== !touch) { $('#touch').hidden = !touch; $('#game').classList.toggle('touch-active', touch); }
}
window.addEventListener('pointerdown', e => { if (e.pointerType === 'touch' && !touchSeen) { touchSeen = true; syncTouchControls(); } }, { capture: true, passive: true });
attachTouchStick(input, $('#touch-move'));
window.addEventListener('focus',()=>{if(mode==='menu'&&$('#loading').hidden){clock.resume();audio.resume().catch(e=>status(e.message));}});

function pause({focusLoss=false}={}) {
  if(focusLoss)audio.pause();
  if(filmPreparation&&!filmPreparation.signal.aborted){filmPreparation.paused=true;audio.pause();return;}
  if (mode === 'video') { mediaPaused = true; videoPlayback?.pause(); status('Playback paused. Select the video to resume.'); return; }
  if (!['playing', 'inspect', 'intro', 'worldmap', 'credits'].includes(mode)) return false;
  // 44bfa6/44bfb3 reject user pause during an active fade or mask.
  // Losing focus must still suspend the browser during those transitions.
  if(!focusLoss&&mode==='playing'&&(transitionPresentation.fade.mode||transitionPresentation.mask.mode))return false;
  priorMode = mode;clock.pause();
  if(mode!=='worldmap')audio.pauseGameplay();
  if(focusLoss)audio.pause();lastAudioFrameMilliseconds=null;
  preparePauseMenu();showMode('paused');pauseView?.focusInitial();return true;
}
function resume() {
  if(['Paused after a rendering interruption. Continue when ready.','Graphics restored. Continue when ready.'].includes($('#status').textContent))status();
  lastAudioFrameMilliseconds=null;
  //Closing the menu clears only its own bit; the P pause bit keeps the game held.
  if(hotkeyPaused){showMode(priorMode);return;}
  audio.resumeGameplay();showMode(priorMode);clock.resume();audio.resume().catch(e => status(e.message));
}
/**4484f0/4484b0: the first pause bit stops the game timer and audio; clearing
 * the last bit resumes both. No menu opens; 451e10 draws "PAUSE" meanwhile. */
let hotkeyPaused=false;
function toggleHotkeyPause(){
  hotkeyPaused=!hotkeyPaused;lastAudioFrameMilliseconds=null;
  if(hotkeyPaused){clock.pause();audio.pauseGameplay();}
  else{audio.resumeGameplay();clock.resume();audio.resume().catch(e=>status(e.message));}
}
$('#resume').onclick = resume; $('#pause-button').onclick = pause; $('#back-menu').onclick = () => mainMenu();
$('#back-map').onclick = () => { if (campaign?.active) { campaign.backToMap(); openWorldMap(); } };
$('#load-slot').onclick = () => openSlots('load'); $('#save-slot').onclick = () => openSlots('save');

$('#movie').onclick = () => { if (mediaPaused) { mediaPaused = false; videoPlayback?.play().then(result => { if(result==='blocked'){mediaPaused=true;status('Playback paused. Select the video to resume.');}else if(result==='playing')status(); }).catch(e => status(e.message)); } };
async function playStartupLogos() {
  const sequence={skipped:false,finish:null};
  sequence.skip=()=>{if(startupLogos!==sequence)return;sequence.skipped=true;sequence.finish?.();};
  startupLogos=sequence;
  try {
    await playSplash(sequence);
    for(const video of manifest.videos){if(sequence.skipped)break;await playVideo(video,sequence);}
  } finally {
    sequence.finish=null;
    if(startupLogos===sequence){startupLogos=null;movieSkip.end();}
  }
}
async function playVideo(video,sequence) {
  mediaPaused=false; status(); showMode('video'); const element = $('#movie'); element.src = assetURL(video.url); element.volume = settings.masterVolume * settings.videoVolume;
  const playback=new StartupVideoPlayback(element,{isCurrent:()=>videoPlayback===playback,canPlay:()=>mode==='video'&&!mediaPaused&&!document.hidden});
  videoPlayback=playback;
  try { await new Promise((resolve, reject) => {
    movieResolve = resolve; element.onended = resolve;
    sequence.finish=resolve;
    element.onerror = () => reject(new Error(`Video playback failed: ${video.source}`));
    playback.play().then(result=>{if(movieResolve===resolve&&result==='blocked'){mediaPaused=true;status('Playback paused. Select the video to resume.');}}).catch(error => { if (movieResolve === resolve) reject(error); });
  }); } finally {
    sequence.finish=null;
    playback.dispose();if(videoPlayback===playback)videoPlayback=null;
    movieResolve = null; mediaPaused=false; element.pause(); element.onended = null; element.onerror = null; element.removeAttribute('src'); element.load();
  }
}
async function start() {
  if (!['boot','gate'].includes(mode) || bootStarted) return;
  bootStarted = true;
  try {
    status(); $('#retry-start').disabled = true; showMode('boot'); audio.ensureContext(); manifest = await loadJSON('manifest.json'); await inventory.load(manifest);
    transitionOverlay ||= await createNativeTransitionMaskOverlay({container:$('#game')});
    campaign = new NativeCampaign(store, await loadJSON('progression.json'));
    mapView ||= new WorldMapView($('#world-map'), campaign.metadata, { select: index => {
      if(mode!=='worldmap'||document.querySelector('dialog[open]')||menuChange?.transitioning||!$('#loading').hidden)return false;
      const selected=campaign.selectLevel(index);mapView.show(campaign.mapState());return selected;
    }, start: startSelectedLevel, menu: pause });
    await mapView.load(manifest.fontGlyphs);
    creditsMetadata = await loadJSON('credits.json');
    creditsView ||= new CreditsView($('#credits'), { advance: () => credits?.next(sceneTicks) });
    await creditsView.load(manifest.fontGlyphs);
    startupUI ||= await loadJSON('startup-ui.json');
    if(!originalFont){
      const font=new OriginalFont(manifest.fontGlyphs);await font.load();originalFont=font;
      mainMenuView=new OriginalMenu($('#menu .menu-items'),[...document.querySelectorAll('[data-menu]')],startupUI.main,originalFont,creditsMetadata);
      difficultyView=new OriginalMenu($('#difficulty'),[...document.querySelectorAll('[data-difficulty]')],startupUI.difficulty,originalFont,creditsMetadata);
      loadingView=new OriginalLoading($('#loading-art'),originalFont,startupUI);
    }
    await initializeFrontend();
    refreshSaveButtons();
    $('#scene-list').replaceChildren(...manifest.scenes.map(s => new Option(s.id, s.id)));
    // Static 0x44c1e0 and isolated native capture establish X-Ray then Tate.
    //PD158: only until they have finished or been skipped once in this browser.
    if(!startupLogosSeen(store)){await playStartupLogos();rememberStartupLogos(store);}
    await playIntro();
  } catch (e) { bootStarted = false; showMode('gate'); $('#retry-start').disabled = false; status(e.message); }
}
async function playSplash(sequence){
  const image=$('#splash img'),timing=startupUI.splash,source=new Image();
  source.src=assetURL(timing.image);await source.decode();
  //004538e0 resizes the Titus bitmap with 004479d0 before the back-buffer copy.
  const art=document.createElement('canvas');art.width=640;art.height=480;art.getContext('2d').putImageData(nativeRescaleImage(source),0,0);
  image.src=art.toDataURL();await image.decode();image.style.opacity='0';showMode('splash');
  const total=timing.fadeInTicks+timing.holdTicks+timing.fadeOutTicks;
  await new Promise(resolve=>{
    let elapsed=0,previous=null,frame=null,finished=false;
    const finish=()=>{if(finished)return;finished=true;if(frame!==null)cancelAnimationFrame(frame);sequence.finish=null;resolve();};
    sequence.finish=finish;
    function draw(now){
      if(finished)return;
      // Hidden documents retain the splash, instead of advancing invisibly.
      if(previous!==null&&!document.hidden)elapsed+=Math.min(now-previous,100);
      previous=now;const tick=Math.floor(elapsed*timing.ticksPerSecond/1000);
      image.style.opacity=String(splashOpacity(tick,timing));
      if(tick>=total){finish();return;}frame=requestAnimationFrame(draw);
    }
    frame=requestAnimationFrame(draw);
  });
}
$('#retry-start').onclick = start;
async function loadScene(id, nextMode, difficultyMask = 2, {filmContinuation=false}={}) {
  hotkeyPaused=false; //44b079 clears632cb4 on scene changes.
  movieSkip.end();
  filmCollection?.dispose(); filmCollection=null;
  loading?.abort(); loading = new AbortController(); const signal = loading.signal;
  clock.pause(); audio.pause(); audio.sceneReset(); lastAudioFrameMilliseconds=null; input.clear(); $('#loading').hidden = false; $('#loading-text').textContent = startupUI.loading.text;
  $('#inventory-hud').hidden = $('#inventory-coin').hidden = true; transitionPresentation.clear(); renderTransitionPresentation();
  $('#menu').hidden = true; $('#pause').hidden = true; $('#movie').hidden = true; $('#world-map').hidden = true;
  $('#loading').classList.toggle('film-cut',filmContinuation);
  $('#loading').setAttribute('aria-hidden',String(filmContinuation));
  const loadingArtwork=filmContinuation?Promise.resolve():loadingView.show(id,manifest);
  const old = scene; scene = null; player = null; hero = null; pickups = null; lifecycle = null; checkpointGraphic = null; followCamera = null; pendingTransition = null; combat = heroShadow = gloveGraphic = null; old?.dispose();
  resetProceduralResources();
  const candidate = new OriginalScene(renderer, manifest,{gloveSmokeState,enemyHistory,proceduralCollection:proceduralResources,attachSounds:sounds=>audio.attachSounds(sounds)});
  candidate.deferInitialEvents=nextMode==='playing';
  try {
    await loadingArtwork;
    if(signal.aborted){candidate.dispose();candidate.proceduralCollection.dispose();return;}
    await candidate.load(id, signal, { difficulty: difficultyMask });
    await audio.prepare([...(await candidate.soundURLs()), ...manifest.audio.filter(a => /\/engine\/(?:wybuch|xpld)\.wav$/.test(a.source)).map(a=>a.url), ...(id === 'menu' ? manifest.audio.filter(a => /\/engine\/(?:mnu_entr|mnu_move|sfx_test)\.wav$/.test(a.source)).map(a => a.url) : [])], signal);
    if (signal.aborted) { candidate.dispose();candidate.proceduralCollection.dispose();return; }
    scene = candidate; sceneMenuEnabled = candidate.props['menu.enable'] === '1'; sceneTime = 0; sceneTicks = 0; $('#level-name').textContent = id.toUpperCase();
    $('#scene-details').textContent = `${candidate.data.meshes.length} mesh groups, ${candidate.data.proxies.length} objects, ${candidate.data.enemies.length} enemy records. ${candidate.missingModels.length} unresolved model loads.`;
    const trackNumber = +candidate.props.sound_track;
    if(!filmContinuation)audio.playMusic(nativeMusicURL(manifest,trackNumber),{restart:true,loop:nativeMusicLoops(nativeMusicTrack(trackNumber))}).catch(e => status(`Music: ${e.message}`));
    if(nextMode!=='playing'&&!id.startsWith('movie')){transitionPresentation.open(sceneTicks);transitionPresentation.advance(sceneTicks);}
    await audio.resume();
    if(signal.aborted)return;
    showMode(nextMode); resize(); renderTransitionPresentation(); clock.resume();
    $('#loading').hidden = true;
    if (candidate.missingModels.length) status(`${candidate.missingModels.length} model references need conversion or mapping.`); else status();
    return candidate;
  } catch (e) {
    candidate.dispose();candidate.proceduralCollection.dispose();if (!signal.aborted) { bootStarted = false; $('#loading').hidden = true; showMode('gate'); $('#retry-start').disabled = false; status(e.message); }
  }
}
function refreshSaveButtons() {
  const slots = campaign?.slots() || [];
  $('[data-menu="continue"]').disabled = !slots[0]?.valid;
  $('[data-menu="load"]').disabled = !slots.slice(1).some(s => s.valid);
}
async function mainMenu() {
  try { if (campaign?.active) campaign.backToMap(); if (campaign?.state) campaign.flushCurrent(); }
  catch (e) { status(e.message); return; }
  if (await loadScene('menu', 'menu')) { refreshSaveButtons(); $('[data-menu="continue"]').disabled ? $('[data-menu="new"]').focus() : $('[data-menu="continue"]').focus(); }
}
async function openWorldMap() {
  hotkeyPaused=false;
  //004b0500 loads text/cheatspc.def for the map's sequence matcher.
  if(!cheatMatcher)loadText('text/text/cheatspc.def').then(text=>{cheatMatcher||=new NativeCheatMatcher(parseNativeCheats(text));}).catch(e=>status(`Cheat table: ${e.message}`));
  filmCollection?.dispose(); filmCollection=null;
  loading?.abort(); clock.pause(); audio.pause(); audio.sceneReset(); lastAudioFrameMilliseconds=null; scene?.dispose(); scene = null; player = hero = pickups = lifecycle = followCamera = checkpointGraphic = null;
  resetProceduralResources();
  pendingTransition = null; combat = heroShadow = gloveGraphic = null; transitionPresentation.clear(); renderTransitionPresentation(); $('#loading').hidden = true; status();
  mapView.show(campaign.mapState()); showMode('worldmap');
  audio.playMusic(manifest.audio.find(a => a.source.toLowerCase().endsWith('/101.adp'))?.url).catch(e => status(e.message));
  audio.resume().catch(e => status(e.message));
  mapView.focusSelected();
}
async function startSelectedLevel() {
  if(mode!=='worldmap'||!$('#loading').hidden||document.querySelector('dialog[open]'))return false;
  try { campaign.flushCurrent(); await loadEntry(campaign.enterLevel()); return mode==='playing'; } catch (e) { status(e.message); return false; }
}
async function initializeFrontend(){
  if(frontendReady)return;
  if(!optionsView){
  frontendMetadata=await loadJSON('frontend-menus.json');menuTransition=new NativeMenuTransition(creditsMetadata);
  applyBrightness();
  const change=(key,value)=>{settings[key]=value;audio.volumes(settings);applyBrightness();savePreferences();};
  optionsView=new FrontendMenuView($('#frontend-options'),{font:originalFont,metadata:frontendMetadata,creditsMetadata,
    activate:(action,bindingAction)=>{
      if(action==='back'){if(optionsView.kind==='controls')openNativeSubpage('options');else closeNativeDialog();}
      //449ee0 with menu.enable0 also requests the pause menu to close: 44c034 resumes play,
      //and on the map (6473cc2) 44bf76 closes the map pause. From the main menu nothing closes.
      else if(action==='restore'){restoreBindings();savePreferences();if(mode==='paused'&&(priorMode==='playing'||priorMode==='worldmap'&&!sceneMenuEnabled)){endNativeDialog();resume();}}
      else if(action==='customize')openNativeSubpage('controls');
      else if(action==='bind'){captureAction=bindingAction;optionsView.setCapture(bindingAction);input.clear();}
    },change,focus:action=>{frontendSound()?.stop('menu:preview',sceneTicks);audio.previewPausedMusic(action==='musicVolume').catch(e=>status(e.message));if(action==='effectsVolume')frontendSound().play('engine/sfx_test',sceneTicks,{id:'menu:preview',loop:true});}});
  menuSounds=new NativeSoundEvents(manifest.audio);audio.attachSounds(menuSounds);
  const pauseRoot=$('#pause');pauseRoot.replaceChildren();pauseRoot.className='original-submenu';
  const logo=document.createElement('img');logo.id='pause-logo';logo.src=$('#menu .logo').src;logo.alt='KAO the Kangaroo';pauseRoot.append(logo);
  pauseView=new FrontendMenuView(pauseRoot,{font:originalFont,metadata:frontendMetadata,creditsMetadata,activate:action=>{
    if(action==='resume')resume();
    else if(action==='backMap'){if(campaign?.active){campaign.backToMap();openWorldMap();}}
    else if(action==='options')openOriginalOptions();
    else if(action==='mainMenu')mainMenu();
    else if(action==='load'||action==='save')openSlots(action);
  }});
  slotsView=new FrontendMenuView($('#save-slots'),{font:originalFont,metadata:frontendMetadata,creditsMetadata,
    activate:async(action,slot)=>{
      if(action==='back'){closeNativeDialog();return;}
      try{
        if(slotsView.kind==='save'){campaign.saveSlot(slot,{overwrite:true});refreshSaveButtons();endNativeDialog();resume();}
        else{campaign.loadSlot(slot);endNativeDialog();await openWorldMap();}
      }catch(e){status(e.message);}
    },focus:previewSlotMap});
  difficultyAdapter={setPage(){},focusFirst(){ document.querySelectorAll('[data-difficulty]')[difficultyFocus].focus(); },draw:options=>difficultyView.draw(options)};
  }
  await Promise.all([optionsView.load(),slotsView.load(),pauseView.load(),audio.prepare(manifest.audio.filter(a=>/\/engine\/(?:mnu_move|mnu_entr|sfx_test|cheat)\.wav$/.test(a.source)).map(a=>a.url))]);
  for(const dialog of [$('#frontend-options'),$('#save-slots'),$('#difficulty')])dialog.addEventListener('cancel',event=>{event.preventDefault();escapeNativeDialog();});
  for(const root of [$('#menu'),$('#difficulty'),$('#frontend-options'),$('#save-slots'),$('#pause')])root.addEventListener('focusin',()=>{
    if(!menuChange?.transitioning)frontendSound().play('engine/mnu_move',sceneTicks);
  });
  frontendReady=true;
}
function frontendSound(){
  if(scene)return scene.sounds;
  if(menuSounds&&!menuSounds.runtime){menuSounds.active.clear();audio.attachSounds(menuSounds);}
  return menuSounds;
}
function nativeMenuCenter(){return mode==='menu'&&!menuPreview||mode==='paused'&&priorMode!=='worldmap'?330:240;}
function preparePauseMenu(){
  if(!pauseView)return;
  pauseView.setPage(priorMode==='worldmap'?'mapPause':'pause',{disabled:priorMode==='worldmap'&&!campaign.slots().slice(1).some(s=>s.exists)?['load']:priorMode!=='playing'?['backMap']:[]});
  const ids={resume:'resume',backMap:'back-map',options:'pause-settings',mainMenu:'back-menu',load:'load-slot',save:'save-slot'};
  for(const control of pauseView.controls)if(control)control.id=ids[control.dataset.frontendAction];
  $('#pause-logo').hidden=priorMode==='worldmap';pauseView.draw({centerY:priorMode==='worldmap'?240:330});
}
function applyBrightness(){
  if(!frontendMetadata)return;
  const gamma=nativeBrightnessGamma(settings.brightness,frontendMetadata);
  for(const element of document.querySelectorAll('#display-gamma feFuncR,#display-gamma feFuncG,#display-gamma feFuncB'))element.setAttribute('exponent',String(1/gamma));
  $('#game').style.setProperty('--display-gamma',Math.abs(gamma-1)<1e-7?'none':'url(#display-gamma)');
}
function openNativeSubpage(kind){
  if(!menuChange||menuChange.transitioning)return;
  cancelBindingCapture();menuChange.internalTarget=kind;menuChange.switched=false;menuChange.transitioning=true;
  menuTransition.begin('page','next',uiTick);input.clear();frontendSound().play('engine/mnu_entr',sceneTicks);
}
function savePreferences(){
  try{if(!store)throw new Error(storageProblem);settings=store.saveSettings(settings);storageProblem='';}
  catch(e){storageProblem=e.message;status(e.message);}
}
function openNativeDialog(dialog,view,kind){
  if(menuChange)return;
  view.setPage(kind,{slots:campaign.slots(),values:settings});
  audio.resume().catch(e=>status(e.message));
  const origin=mode==='menu'?$('#menu .menu-items'):$('#pause');
  menuChange={dialog,view,origin,returnFocus:document.activeElement,closing:false,transitioning:true,switched:false};
  dialog.showModal();dialog.style.visibility='hidden';dialog.inert=true;
  menuTransition.begin('origin','page',uiTick);input.clear();frontendSound().play('engine/mnu_entr',sceneTicks);
}
//44a0b4 handles selection on Load pages (commands10/11): a slot row previews
//that slot and the MENU row's argument0 previews current.sav, falling back to a
//new-game state (402c7f). Save rows (command12 -> 449dc8) do nothing.
function previewSlotMap(action,slot){
  try{
    const load=slotsView?.kind!=='save'&&menuChange?.view===slotsView;
    const state=!load?null:action==='slot'?campaign.previewSlot(slot):action==='back'?campaign.previewCurrentOrNew():null;
    menuPreview=!!state;
    if(state)mapView.show(state);else if(campaign.state)mapView.show(campaign.mapState());
    $('#world-map').classList.toggle('save-preview',menuPreview);
    $('#world-map').hidden=!menuPreview&&!(mode==='paused'&&priorMode==='worldmap');
    if(mode==='menu')$('#menu').hidden=menuPreview;
  }catch(e){status(e.message);}
}
/**458a90: Escape follows the page terminator's link; Controls returns to Options. */
function escapeNativeDialog(){
  if(menuChange?.view===optionsView&&optionsView.kind==='controls'){openNativeSubpage('options');return;}
  closeNativeDialog();
}
function closeNativeDialog(){
  if(!menuChange||menuChange.transitioning)return;
  if(menuChange.dialog.id==='difficulty'){const selected=[...document.querySelectorAll('[data-difficulty]')].indexOf(document.activeElement);if(selected>=0)difficultyFocus=selected;}
  frontendSound()?.stop('menu:preview',sceneTicks);
  audio.previewPausedMusic(false).catch(e=>status(e.message));
  menuChange.closing=true;menuChange.transitioning=true;menuChange.switched=false;
  menuTransition.begin('page','origin',uiTick);input.clear();frontendSound().play('engine/mnu_entr',sceneTicks);
}
function endNativeDialog(){
  if(!menuChange)return;
  cancelBindingCapture();frontendSound()?.stop('menu:preview',sceneTicks);audio.previewPausedMusic(false).catch(e=>status(e.message));previewSlotMap(null);
  const {dialog,origin,returnFocus}=menuChange;dialog.close();dialog.style.visibility='';dialog.inert=false;
  origin.hidden=false;origin.style.transform='';menuChange=null;input.clear();returnFocus?.focus({preventScroll:true});
}
function drawNativeDialog(milliseconds){
  if(uiPrevious!==null&&!document.hidden)uiElapsed+=Math.min(100,Math.max(0,milliseconds-uiPrevious));
  uiPrevious=milliseconds;uiTick=Math.floor(uiElapsed/8);
  if(!menuChange)return;
  const c=menuChange,t=menuTransition.update(uiTick),onPage=c.internalTarget||((t.page??(c.closing?'origin':'page'))==='page');
  if(c.internalTarget&&t.page==='next'&&!c.switched){c.view.setPage(c.internalTarget,{values:settings,bindings:settings.bindings});c.switched=true;}
  if(c.closing&&!onPage&&menuPreview)previewSlotMap(null);
  c.transitioning=t.transitioning;
  c.origin.hidden=onPage;c.dialog.style.visibility=onPage?'visible':'hidden';c.dialog.inert=!onPage||t.transitioning;
  c.origin.style.transformOrigin=nativeMenuCenter()===330?'50% 68.75%':'50% 50%';
  c.origin.style.transform=`scaleY(${onPage?1:t.phase})`;
  c.view.draw({phase:onPage?t.phase:0,centerY:nativeMenuCenter(),transitioning:t.transitioning});
  if(onPage&&!c.internalTarget&&!c.switched){c.switched=true;(c.view.focusInitial??c.view.focusFirst).call(c.view);}
  if(t.completed){
    if(c.closing)endNativeDialog();
    else{c.internalTarget=null;c.dialog.inert=false;(c.view.focusInitial??c.view.focusFirst).call(c.view);}
  }
}
function openSlots(action) {openNativeDialog($('#save-slots'),slotsView,action);}
function openOriginalOptions(){openNativeDialog($('#frontend-options'),optionsView,'options');}
function syncIntroSkip() {
  if(startupLogos&&['splash','video'].includes(mode)){
    if(movieSkip.callback!==startupLogos.skip)movieSkip.begin(startupLogos.skip);
    return; // One hold spans the bitmap and both logo movies.
  }
  //The outro has no hold control (Escape skips it); on touch a press does what Escape does.
  const kindSkippable=filmKind==='intro'||(filmKind==='outro'&&movieSkip.isTapMode());
  const available=mode==='intro'&&kindSkippable&&filmCollection&&!filmPreparation&&!filmFinishing&&$('#loading').hidden&&!document.hidden;
  if(available){if(movieSkip.callback!==finishFilm)movieSkip.begin(finishFilm);}
  else movieSkip.end();
}
async function finishFilm() {
  if(filmFinishing)return;
  filmFinishing=true;movieSkip.end();clock.pause();
  try { if (filmKind === 'outro') { campaign.finishOutro(); await openWorldMap(); } else await mainMenu(); }
  catch (e) { status(e.message); }
  finally {filmFinishing=false;}
}
async function playIntro(index = 0, kind = 'intro') {
  if(index===0){movieSkip.end();filmFinishing=false;}
  else if(filmFinishing)return;
  filmKind = kind;
  if (!manifest[kind]?.[index]) return finishFilm();
  if(index===0){
    filmShotDurations=[];
    filmCollection?.dispose();loading?.abort();loading=new AbortController();const signal=loading.signal;
    filmPreparation={signal,paused:document.hidden};
    clock.pause();audio.pause();audio.sceneReset();lastAudioFrameMilliseconds=null;input.clear();
    transitionPresentation.clear();renderTransitionPresentation();
    scene?.dispose();scene=null;player=hero=pickups=lifecycle=checkpointGraphic=followCamera=null;
    resetProceduralResources();
    pendingTransition=null;combat=heroShadow=gloveGraphic=null;
    for(const selector of ['#menu','#pause','#movie','#world-map','#inventory-hud','#inventory-coin'])$(selector).hidden=true;
    $('#loading').hidden=false;$('#loading').classList.remove('film-cut');$('#loading').setAttribute('aria-hidden','false');
    const filmProceduralResources=proceduralResources;
    const collection=new PreparedFilmCollection({
      createScene:()=>new OriginalScene(renderer,manifest,{gloveSmokeState,enemyHistory,proceduralCollection:filmProceduralResources,attachSounds:sounds=>audio.attachSounds(sounds)}),
      prepareScene:async(candidate,shot,signal)=>{
        candidate.referenceFov=shot.valueRaw;
        await audio.prepare(await candidate.soundURLs(),signal);
      },
    });
    filmCollection=collection;
    try{
      await loadingView.show(manifest[kind][0].scene,manifest);
      await collection.load(manifest[kind],{signal});
      if(signal.aborted||filmCollection!==collection)return;
    }catch(e){
      collection.dispose();filmProceduralResources.dispose();
      if(!signal.aborted){filmPreparation=null;filmCollection=null;$('#loading').hidden=true;bootStarted=false;showMode('gate');$('#retry-start').disabled=false;status(e.message);}
      return;
    }
  }
  //45c630 selects a prepared shot synchronously. Keep the music and clock
  //running across cuts; only shot-local actors, emitters and sounds reset.
  try {
  if(index>0)filmShotDurations.push((scene.data.camera.tracks[0].frameCount-1)*8);
  const collection=filmCollection,signal=loading.signal,candidate=collection.take(index);
  audio.sceneReset();scene?.dispose();scene=candidate;candidate.activate();
  cutIndex=index;sceneTime=0;sceneTicks=0;
  transitionPresentation.clear();
  const opening=nativeFilmOpening(kind,index);
  if(opening){transitionPresentation.open(0,opening);transitionPresentation.advance(0);}
  if(index===0){
    const trackNumber=+candidate.props.sound_track;
    const preparation=filmPreparation;
    await audio.playMusic(nativeMusicURL(manifest,trackNumber),{start:!preparation.paused,restart:true,loop:nativeMusicLoops(nativeMusicTrack(trackNumber))});
    if(signal.aborted||filmCollection!==collection||scene!==candidate)return;
    if(!preparation.paused)await audio.resume();
    if(signal.aborted||filmCollection!==collection||scene!==candidate)return;
    filmPreparation=null;
    if(preparation.paused||document.hidden){priorMode='intro';audio.pause();preparePauseMenu();showMode('paused');pauseView?.focusInitial();}
    else{showMode('intro');clock.resume();}
  }
  resize();candidate.applyCamera(0);renderTransitionPresentation();$('#loading').hidden=true;status();syncIntroSkip();
  } catch (e) {movieSkip.end();throw e;}
}
async function newGame(skill) {
  difficulty = skill; endNativeDialog();
  const difficultyMask = { easy: 1, normal: 2, hard: 4 }[skill];
  try { await loadEntry(campaign.newGame(difficultyMask)); refreshSaveButtons(); } catch (e) { status(e.message); }
}
async function loadEntry(entry,{returnInput}={}) {
  const difficultyMask = entry.difficulty;
  const loaded = await loadScene(entry.sceneId, 'playing', difficultyMask);
  if (!loaded || scene !== loaded) return;
  const signal = loading.signal;
  let initialized = false;
  clock.pause(); audio.pause(); $('#loading').hidden = false; $('#loading-text').textContent = 'Loading Kao…';
  try {
    const { NativePlayer } = await import('./game/player.js');
    const { TriangleWorld } = await import('./game/collision.js');
    const model = await loaded.model('charact/denis.win/output.bin', signal);
    const definition = await loadText('text/charact/denis.win/anim3.def', signal);
    if (signal.aborted || scene !== loaded) return;
    hero = model; loaded.scene.add(model.mesh); loaded.lightModel(model);
    loaded.worldOwner(model.mesh,{kind:'hero',sourceIndex:1});
    const p = loaded.data.spawn.position;
    player = new NativePlayer(model.data, definition, { position: { x: p[0], y: p[1], z: p[2] }, yawUnits: loaded.data.spawn.rotationRaw[1], gloves: 1, coordinateZ: -1, cameraRelativeControls: settings.controls !== 'tank', cameraFollow: loaded.props['cma.follow'] !== '0', random:loaded.events.random, isIdleBlocked:()=>!!followCamera?.lookTicks||!!player?.idleVerticalBlocked });
    Object.assign(player, entry.inventory);
    inventory.resetLevel();player.onDamage=tick=>inventory.damage(tick);
    loaded.playerLeave=player.leave;
    loaded.playerBonePresentation=player.bonePresentation=new NativePlayerBonePresentation(player,model.data);
    loaded.playerIdleVisuals=await createPlayerIdleVisuals(loaded,player,{signal});
    loaded.deathAngelVisuals=await createDeathAngelVisuals(loaded,player,{signal});
    player.deathAngel=loaded.deathAngelVisuals.controller;
    loaded.playerAccessoryVisuals=await createPlayerAccessoryVisuals(loaded,player,hero,{signal});
    loaded.playerHurtVisuals=createPlayerHurtVisuals(loaded,player,hero);
    loaded.playerEffects = new NativePlayerEffects(player, { difficulty: difficultyMask });
    loaded.fallRecovery=new NativeFallRecovery(player,{objects:()=>[...loaded.objectStates.records.values()].flatMap(state=>{const bounds=loaded.objectBounds(state);return bounds?[{id:state.id,...bounds}]:[];}),
      sea:loaded.sea});
    loaded.playerFallVoice=new NativePlayerFallVoice(player,{sounds:loaded.sounds,sea:loaded.sea});
    loaded.playerActionAudio=new NativePlayerActionAudio(player,{sounds:loaded.sounds});
    player.world = loaded.collisionWorld || new TriangleWorld(loaded.data.collisions, 256, { objectStates: loaded.objectStates });
    loaded.playerWaterEffects=new NativePlayerWaterEffects(player,{random:loaded.events.random,sea:loaded.fallRecovery.sea,
      floorAt:(position,options)=>player.world.floorAt(position,options),spawn:record=>loaded.events.particleManager(record.classId).spawnEmitter(record),sounds:loaded.sounds});
    loaded.updateCollisionWorld(player.world);
    const world = player.world;
    loaded.vehicleVisuals=await createVehicleRuntime(loaded,player,{signal});
    loaded.vehicleEffectEmitters=new NativeVehicleEffectEmitters(loaded.vehicles,{
      spawn:record=>loaded.events.particleManager(record.classId).spawnEmitter(record),
      update:(id,record,classId)=>loaded.events.particleManager(classId).updateEmitter(id,record),
      remove:(id,classId,immediate)=>loaded.events.particleManager(classId).remove(id,immediate),
      getObjectState:record=>loaded.objectStates.get(record.sourceOffset),
      sampleEmitter:(record,index,motion,frame)=>nativeVehicleEmitterVertices(record,index,motion,frame,{coordinateZ:-1,motion:loaded.vehicles.active===record?loaded.vehicles.motion:undefined}),
    });
    //4564b0 gives animated map objects a motion count at +0xf8; 469f2d/45ffcc then
    //record a damaging one as565a2c.
    for(const s of loaded.objectStates.records.values())if(s.kind==='proxy'&&loaded.proxyActors.get(String(s.name).toLowerCase())?.data?.motions?.length)s.hasAnimatedGeometry=true;
    loaded.playerEffects.onDamageOwner=key=>{const s=loaded.objectStates.get(key);if(s?.hasAnimatedGeometry)player.damageOwner=s;};
    loaded.playerContacts=new NativePlayerContacts(player,{objects:loaded.objectStates,pushables:loaded.pushables,vehicles:loaded.vehicles,activate:(id,options)=>loaded.objectStates.activate(id,options),hurt:(amount,options)=>loaded.playerEffects.hurt(amount,options),onDamageOwner:owner=>{player.damageOwner=owner;}});
    loaded.playerLedge=new NativePlayerLedge(player,{world,objects:loaded.objectStates});
    loaded.playerSliding=new NativePlayerSliding(player);
    loaded.playerEffectEmitters=new NativePlayerEffectEmitters(player,{difficulty:difficultyMask,
      spawn:record=>loaded.events.particleManager(record.classId).spawnEmitter(record),
      remove:(id,classId,immediate)=>loaded.events.particleManager(classId).remove(id,immediate)});
    loaded.enemies.floorAt = (position, actor) => world.floorAt(position, { above: actor.enemyType === 1 ? 0 : 16 })?.y;
    Object.assign(loaded.enemies,nativeEnemyGeometry(world,player));
    player.enemyCylinders=()=>loaded.enemies.actors;player.cheats=campaign?.unlimited;
    loaded.enemies.hazardContacts=(center,radius)=>world.sphereQuery(center,radius,{objectMask:1,limit:8}).map(item=>({ownerDamage:loaded.objectStates.get(item.sourceOffset)?.damage||item.damage||0,faceFlags:item.type??0}));
    const sphereBlocked=(position,radius) => {const p=new THREE.Vector3(position.x,position.y,position.z);return world.nearby(p,radius,{objectMask:1}).some(item=>nativeSphereIntersectsPolygon(item,p,radius));};
    loaded.projectiles=loaded.events.particleScheduler.register('projectiles',new NativeProjectiles({blocked:sphereBlocked,sounds:loaded.sounds,getTick:()=>Math.max(0,loaded.events.particleScheduler.lastSimulation),spawnEffect:effect=>loaded.events.spawnEffect(effect)}));
    loaded.bossVisuals=await createBossVisuals(loaded,{signal});
    loaded.bosses = new NativeBosses(loaded.enemies, player, { difficulty: difficultyMask,
      spawnEffect:effect=>loaded.events.spawnEffect(effect),sparkParticles:loaded.events.sparkParticles,stunParticles:loaded.events.stunParticles,bossParticles:loaded.events.bossParticles,rainParticles:loaded.events.weather,shieldParticles:loaded.events.shieldParticles,sounds:loaded.sounds,particleRenderPool:loaded.events.particleScheduler.renderPool,
      bossRainFloorAt:(position,options)=>world.floorAt(position,options),
      cameraPosition: () => followCamera ? followCamera.fromNative(followCamera.smooth) : null,
      floorAt: position => world.floorAt(position, { above: 0, objectMask: 0 })?.y,
      fallFloorAt: position => world.floorAt(position, { above: 0, objectMask: 1 })?.y,
      beamFloorAt: position => world.floorAt(position, { above: 0, objectMask: 0 })?.y,
      onExit: target => loaded.events.requests.push({ kind: 'next', target }),
      sharedRandom: loaded.events.random, electricityCollision: true, projectileCollision: true,
      shootBlocked: sphereBlocked,
      playAnimatedObject: (name,motion,frame) => { const actor=loaded.proxyActors.get(name); if(!actor)throw new Error(`Original animated object not found: ${name}`); actor.animation.set(actor.data.motions[motion].name);actor.frame=frame;actor.playing=true;actor.complete=false; },
      particleLive: name=>loaded.events.particleLive(name),
      particleActive: name => loaded.events.particles.active(name), enableParticle: name => loaded.events.particles.on(name),
      playObject: (name, track, frame) => { const object = loaded.events.moving.get(name); if (!object) throw new Error(`Original moving object not found: ${name}`); object.motion.setTrack(track,frame); object.motion.playing=true; },
      enableZone: name => { const zone=loaded.events.zones.get(name); if(!zone)throw new Error(`Original zone not found: ${name}`); zone.enabled=true; },
    });
    combat = new NativeCombat(player, loaded.enemies, { coordinateZ: -1, gloveParticles:loaded.events.gloveSmoke,
      onBossAttack: actor => loaded.bosses.attack(actor),
      projectileBlocked: (position, radius) => world.sphereBlocked(position, radius),
      onWorldAttack: () => {
        for (const object of findWorldMeleeTargets(player, [...loaded.objectStates.records.values()], { getBounds: o => loaded.objectBounds(o),extraRadius:player.attackExplodeRange })) { if(!(object.runtimeFlags&1)) loaded.objectStates.activate(object,{flags:0x200,tick:sceneTicks-1}); object.heroHit = true; }
        const point = [player.position.x, player.position.y + 64, player.position.z];
        for (const zone of loaded.events.zones.values()) if (zone.enabled && point.every((v,i) => v >= zone.min[i] && v <= zone.max[i])) zone.heroHit = true;
      },
    });
    followCamera = new NativeCamera(player, loaded.props, { coordinateZ: -1, authoredState:loaded.data.authoredCamera, paths:loaded.data.scripts.cmapaths, zones: loaded.data.zones, intersectSegment: (from,to,options) => nativeSegmentIntersection(player.world,from,to,options), isSafe: (candidate, target, radius) => player.world.cameraSafe(candidate, target, radius, player.position) });
    //PD097 0046ba60 reads the camera yaw 57d776 from the last camera update.
    player.cameraYaw=()=>followCamera?.angles?.[1]??0;
    pickups = new NativePickups(player, loaded.data.bonuses, { difficulty: difficultyMask, cameraFollow: loaded.props['cma.follow'] !== '0', random: loaded.events.random, sounds:loaded.sounds, popups:loaded.events.pickupPopups, onCheckpointPlaced:position=>loaded.reflections.placeCheckpoint(position), spawnEffect:effect=>loaded.events.spawnEffect(effect) });
    if (entry.itemCount && entry.itemCount !== pickups.items.length) throw new Error('Saved item count differs from this scene.');
    loaded.followCamera=followCamera;loaded.pickups=pickups;loaded.playerAgain=entry.collectedWords.some(word=>word!==0);loaded.events.player=player;
    checkpointGraphic = await loaded.model('bonus/3-active/output.bin', signal);
    gloveGraphic = await loaded.model('charact/denis.win/glove/output.bin', signal);
    loaded.worldOwner(gloveGraphic.mesh,{kind:'glove',sourceIndex:0});
    loaded.worldOwner(checkpointGraphic.mesh,{kind:'pickup',sourceIndex:loaded.data.bonuses.length});
    gloveGraphic.mesh.visible = false; loaded.scene.add(gloveGraphic.mesh); loaded.lightModel(gloveGraphic);
    const samples = new Set([...PICKUP_SAMPLES, 'engine/flaga', 'engine/rekawica', 'engine/glove', 'engine/iskry', 'engine/cwirki', 'engine/babelki', 'engine/brodzeni', 'engine/appear', 'engine/punch', 'engine/enter', 'engine/korek', 'engine/xplode', 'engine/porazeni', 'engine/lotnia', 'engine/engine', 'engine/crock', 'engine/splash', 'engine/snowbl', 'engine/skuterk', 'engine/snowbord', 'engine/snowb1', 'engine/snowbj', 'engine/snowbs', 'engine/silnik', 'engine/otwsilnk', 'charact/100ton', 'charact/100tonz', 'charact/capatack', ...(model.data.soundEvents || []).map(s => s.sample), ...(loaded.deathAngelVisuals.object.data.soundEvents || []).map(s=>s.sample)]);
    samples.add('engine/fall');
    samples.add('engine/push');samples.add('engine/impact');
    await audio.prepare([...samples].map(s => loaded.sounds.assets.get(s)?.url).filter(Boolean), signal);
    checkpointGraphic.mesh.scale.setScalar(.5); checkpointGraphic.mesh.visible = false; loaded.scene.add(checkpointGraphic.mesh);loaded.lightModel(checkpointGraphic);
    loaded.reflections.bindPlayer(player,hero,checkpointGraphic);
    loaded.shadows = await createNativeShadows(path => loaded.texture(path), manifest.shadowTextures);
    loaded.scene.add(loaded.shadows.object); heroShadow = loaded.shadows.hero();
    loaded.bonusVisuals.attachShadows(loaded.shadows, player.world, { random: loaded.events.random });
    lifecycle = new NativeLifecycle(player, pickups, { sceneId: loaded.id, menuEnabled:loaded.props['menu.enable']==='1', presentation:transitionPresentation,
      onRetryCommit:()=>campaign?.consumeRetry(),
      saveCollected:()=>campaign?.active?campaign.snapshot({player,pickups,vehicleTicks:loaded.vehicles?.timer}).collectedWords:null,
      captureWorld: () => ({ sceneTicks, events: loaded.events.capture({mode:'native-world'}), camera: followCamera.snapshot(), enemies: loaded.enemies.snapshot(), characterParticles:loaded.characterParticles.capture(), bosses: loaded.bosses.snapshot(), combat: combat.snapshot(), vehicles:loaded.vehicles.snapshot(), ledge:loaded.playerLedge.snapshot(), sliding:loaded.playerSliding.snapshot(), pushables: loaded.pushables.capture(), shadows: loaded.bonusVisuals.captureShadows() }),
      startWorld:()=>{loaded.events.restart();loaded.updateCollisionWorld(player.world);},
      restoreWorld: (snapshot,{reset=false}={}) => {
        if(reset)inventory.resetLevel();
        sceneTicks=snapshot.sceneTicks;sceneTime=sceneTicks/125;
        const restoreObjects=()=>{
          loaded.pushables.restore(snapshot.pushables);
          if(snapshot.vehicles)loaded.vehicles.restore(snapshot.vehicles);
          if(snapshot.ledge)loaded.playerLedge.restore(snapshot.ledge);
          if(snapshot.sliding)loaded.playerSliding.restore(snapshot.sliding);
          loaded.vehicleVisuals.update();loaded.updateCollisionWorld(player.world);
        };
        if(reset)restoreObjects();
        loaded.events.restore(snapshot.events,sceneTicks,{reset});
        if(!reset)restoreObjects();
        followCamera.restore(snapshot.camera);loaded.enemies.restore(snapshot.enemies,{mode:'native-world',reset});loaded.bosses.restore(snapshot.bosses,{mode:'native-world',reset});
        if(reset)loaded.characterParticles.resetNative();else if(snapshot.characterParticles)loaded.characterParticles.restore(snapshot.characterParticles,{nativeWorld:true});
        combat.restore(snapshot.combat);loaded.bonusVisuals.restoreShadows(snapshot.shadows);
      },
    });
    loaded.enemies.initialize(player);lifecycle.captureInitial();loaded.events.start();loaded.updateCollisionWorld(player.world);
    if (entry.restore) restoreLevelArchive(entry.restore, entry);
    else{
      //Both state1 and state12 silently save the initialized world at0.
      //This automatic retry archive neither spends nor displays a flag.
      lifecycle.captureInitialArchive();
      Object.assign(player,entry.inventory);
      pickups.applyCollectedState(entry.collectedWords,{levelEntry:entry.levelEntry});
      player.nextCheckpointTick=sceneTicks+125;
      if(entry.kind==='bonus'){
        if(!Number.isFinite(entry.entryHealth))throw new Error('Bonus entry health is missing');
        player.health=entry.entryHealth;
      }
    }
    const openingTick=sceneTicks;
    if(entry.restore){
      //44aad0 state13 explicitly dispatches the restored tick before clearing
      //its request guard or refreshing input. It does not run another audio mix.
      if(!Number.isFinite(entry.returnHealth))throw new Error('Bonus return health is missing');
      const state=returnInput??{held:new Set(),pressed:new Set(),released:new Set()};
      pendingTransition={kind:'return',start:openingTick,due:openingTick};
      sceneTicks++;sceneTime=sceneTicks/125;
      try{dispatchSceneTick(openingTick,state,{returning:true});}
      finally{pendingTransition=null;}
      loaded.returnDispatch={tick:openingTick,nextTick:sceneTicks,playerTick:player.tick,phase:player.capturePhase(),particleTick:loaded.events.particleScheduler.lastSimulation,healthDuringDispatch:player.health,returnedHealth:entry.returnHealth};
      player.health=entry.returnHealth;
    }
    // The first visible frame can precede the next simulation tick.
    inventory.enter(player,openingTick);
    transitionPresentation.open(openingTick);transitionPresentation.advance(openingTick);
    if(!entry.restore){
      //44aad0 opens before the general tick0 bootstrap. Authored portal
      //requests during this update may replace that opening with a close.
      const healthDuringDispatch=player.health;
      sceneTicks++;sceneTime=sceneTicks/125;
      dispatchSceneTick(openingTick,{held:new Set(input.held),pressed:new Set(),released:new Set()},{initializing:true});
      loaded.boundaryRenderTick=openingTick;
      loaded.entryDispatch={kind:entry.kind,tick:openingTick,nextTick:sceneTicks,playerTick:player.tick,phase:player.capturePhase(),particleTick:loaded.events.particleScheduler.lastSimulation,nextCheckpointTick:player.nextCheckpointTick,healthDuringDispatch,healthAfterDispatch:player.health};
    }
    renderTransitionPresentation();
    hero.mesh.position.set(player.position.x,player.position.y,player.position.z);hero.mesh.rotation.y=-player.rotationRadians;
    followCamera.compose(player);loaded.camera.position.set(followCamera.position.x,followCamera.position.y,followCamera.position.z);
    const initialRotation=followCamera.rotation;loaded.camera.rotation.set(initialRotation.x,initialRotation.y,initialRotation.z,initialRotation.order);
    initialized = true;
    $('#hud').classList.toggle('boss-hud',mode==='playing'&&Boolean(nativeBossHud(loaded.bosses)));
    status();
  } catch (e) { if (!signal.aborted) { player = null; priorMode='inspect'; showMode('paused'); status(`Gameplay initialization failed: ${e.message}`); } }
  finally { if (!signal.aborted && scene === loaded) { $('#loading').hidden = true; if(initialized&&mode==='playing'){clock.resume();audio.resume().catch(e=>status(e.message));} } }
}
function captureLevelArchive() {
  return structuredClone({player:captureNativePlayerArchive(player),
    pickups:{items:pickups.items,freezeTicks:pickups.freezeTicks,checkpoint:pickups.checkpoint},
    initial:lifecycle.initial,world:lifecycle.captureWorld(),sceneId:scene.id});
}
function restoreLevelArchive(archive,entry) {
  lifecycle.initial=structuredClone(archive.initial);lifecycle.restoreWorld(archive.world);
  restoreNativePlayerArchive(player,archive.player);player.tick=sceneTicks;
  Object.assign(player,entry.inventory);
  pickups.restoreParentArchive(archive.pickups,{collectedWords:entry.collectedWords,applyCollected:entry.restoreCollectedState});
  lifecycle.suspension.loaded(sceneTicks);
}
async function completeTransition(transition,state) {
  const returnInput={held:new Set(state?.held??[]),pressed:new Set(),released:new Set()};
  clock.pause(); audio.pause(); input.clear();
  try {
    const snapshot={player,pickups,vehicleTicks:scene.vehicles?.timer};
    const next=transition.kind==='bonus'?campaign.beginBonus(transition.target,snapshot,captureLevelArchive()):campaign.finishScene(snapshot);
    if(next.kind==='map')await openWorldMap();
    else if(next.kind==='outro')await playIntro(0,'outro');
    else await loadEntry(next,{returnInput});
  } catch(e) { pendingTransition=null;transitionPresentation.clear();renderTransitionPresentation();pause();status(e.message); }
}
for (const b of document.querySelectorAll('[data-difficulty]')) b.onclick = () => newGame(b.dataset.difficulty);
$('#cancel-difficulty').onclick = closeNativeDialog;
for (const b of document.querySelectorAll('[data-menu]')) b.onclick = () => {
  switch (b.dataset.menu) {
    case 'new': openNativeDialog($('#difficulty'),difficultyAdapter,'difficulty'); break;
    case 'options': openOriginalOptions(); break;
    //449c84 enters the map with the live campaign; only startup (4afee0) and an
    //actual Load read current.sav.
    case 'continue': try { if (!campaign.state) campaign.loadSlot(0); else if (campaign.active) campaign.backToMap(); openWorldMap(); } catch (e) { status(e.message); } break;
    case 'load': openSlots('load'); break;
    case 'credits': credits = new NativeCredits(creditsMetadata, sceneTicks); showMode('credits'); $('#view').focus({ preventScroll: true }); break;
  }
};
$('#close-message').onclick = () => $('#message').close();
//PD161: export a stored save as the original .sav file.
function refreshSaveExport(){
  const select=$('#export-slot'),saves=campaign?campaign.slots().filter(slot=>slot.exists&&slot.valid):[];
  select.replaceChildren(...saves.map(slot=>new Option(slot.slot?`Slot ${slot.slot} (${slot.name})`:`Current game (${slot.name})`,String(slot.slot))));
  select.disabled=$('#export-save').disabled=!saves.length;$('#export-status').textContent=saves.length?'':'No saved games yet.';
}
$('#export-save').onclick=()=>{
  try{
    const {name,bytes}=campaign.exportSlot(Number($('#export-slot').value));
    const url=URL.createObjectURL(new Blob([bytes],{type:'application/octet-stream'})),link=document.createElement('a');
    link.href=url;link.download=name;document.body.append(link);link.click();link.remove();setTimeout(()=>URL.revokeObjectURL(url),1000);
    $('#export-status').textContent=`Exported ${name}.`;
  }catch(error){$('#export-status').textContent=error.message;}
};
function openOptions() {
  cancelBindingCapture();refreshSaveExport();
  input.clear(); const form = $('#settings-form');
  for (const key of Object.keys(DEFAULT_SETTINGS)) if (form.elements[key]) form.elements[key].value = settings[key];
  bindings(); $('#storage-error').textContent = storageProblem; $('#options').showModal(); resize();
}
for (const [value, name] of Object.entries(RESOLUTIONS)) if (value !== 'full' || touchDevice) $('#resolution').add(new Option(name, value));
function cancelBindingCapture() { if(captureAction) { captureAction=null; bindings();optionsView?.setCapture(null); } }
$('#pause-settings').onclick = openOriginalOptions; $('#browser-options').onclick=openOptions; $('#close-options').onclick = () => { cancelBindingCapture(); $('#options').close(); input.clear(); };
for(const dialog of document.querySelectorAll('dialog')) {
  for(const event of ['cancel','close']) dialog.addEventListener(event,()=>{ if(dialog.id==='options')cancelBindingCapture(); input.clear(); });
}
$('#settings-form').oninput = e => {
  const { name, value, type } = e.target; if (!name) return;
  settings[name] = type === 'range' ? Number(value) : value;
  audio.volumes(settings); $('#movie').volume = settings.masterVolume * settings.videoVolume; resize();
};
$('#settings-form').onsubmit = e => {
  e.preventDefault();
  try { if (!store) throw new Error(storageProblem); settings = store.saveSettings(settings); storageProblem = ''; $('#storage-error').textContent = ''; cancelBindingCapture(); $('#options').close(); input.clear(); showMode(mode); }
  catch (error) { storageProblem = error.message; $('#storage-error').textContent = error.message; }
};
function bindings() {
  const root = $('#bindings'); root.replaceChildren();
  for (const [action, info] of Object.entries(ACTIONS)) {
    const row = document.createElement('div'); row.className = 'binding';
    const label = document.createElement('span'); label.textContent = info.label;
    const button = document.createElement('button'); button.type = 'button'; button.textContent = captureAction===action ? 'Press a key…' : (settings.bindings[action] || info.keys).join(' / ');
    button.onclick = () => { captureAction = action; bindings(); };
    const pad = document.createElement('small'); pad.textContent = `Controller: ${info.pad}`;
    row.append(label, button, pad); root.append(row);
    if(captureAction===action)button.focus();
  }
}
function restoreBindings(){cancelBindingCapture();settings.bindings={};for(const [a,d] of Object.entries(ACTIONS))input.bindings[a]=[...d.keys];bindings();}
$('#restore-bindings').onclick=restoreBindings;
$('#load-scene').onclick = () => { if (manifest) loadScene($('#scene-list').value, 'inspect'); };
$('#replay-intro').onclick = () => { if (manifest) playIntro(); };
$('#fullscreen').onclick = () => { (document.fullscreenElement ? document.exitFullscreen() : $('#game').requestFullscreen()).catch(e => status(e.message)); };
let drag = null;
$('#view').addEventListener('pointerdown', e => { if (mode === 'inspect') { $('#view').setPointerCapture(e.pointerId); drag = { x: e.clientX, y: e.clientY }; } });
$('#view').addEventListener('pointerup', () => { drag = null; });
$('#view').addEventListener('pointercancel', () => { drag = null; });
$('#view').addEventListener('pointermove', e => {
  if (!drag || !scene || mode !== 'inspect') return;
  const offset = scene.camera.position.clone().sub(scene.focus), sphere = new THREE.Spherical().setFromVector3(offset);
  sphere.theta -= (e.clientX - drag.x) * .006; sphere.phi = Math.max(.03, Math.min(Math.PI - .03, sphere.phi + (e.clientY - drag.y) * .006));
  scene.camera.position.copy(scene.focus).add(new THREE.Vector3().setFromSpherical(sphere)); scene.camera.lookAt(scene.focus);
  drag = { x: e.clientX, y: e.clientY };
});
$('#view').addEventListener('wheel', e => { if (mode !== 'inspect' || !scene) return; e.preventDefault(); scene.camera.position.sub(scene.focus).multiplyScalar(Math.exp(e.deltaY * .001)).add(scene.focus); }, { passive: false });

function menuInput(actions) {
  const dialog = document.querySelector('dialog[open]');
  // A modal owns Pause/Back too; it must not resume gameplay behind the dialog.
  if(menuChange?.transitioning)return true;
  if(menuChange&&dialog===menuChange.dialog&&actions.pressed.has('pause')){escapeNativeDialog();return true;}
  if(dialog && actions.pressed.has('pause')) { cancelBindingCapture(); dialog.close(); input.clear(); return true; }
  if (!dialog && mode === 'credits') {
    if (actions.pressed.has('checkpoint') || actions.pressed.has('jump')) credits.next(sceneTicks);
    if (actions.pressed.has('pause')) credits.escape(sceneTicks);
    return;
  }
  if (!dialog && mode === 'worldmap') {
    if(!$('#loading').hidden||campaign.active)return true;
    //4aea11: 4b1580 owns all map input while KeyCheatStart (JUMP) is held.
    const cheat=cheatMatcher?.update(actions.held);
    if(cheat){
      if(cheat.id!==null){try{mapView.show(campaign.applyCheat(cheat.id));}catch(e){status(e.message);}frontendSound().play('engine/cheat',sceneTicks);}
      return true;
    }
    let navigated=false;
    for (const [action,direction] of [['forward','up'],['backward','down'],['turnLeft','left'],['turnRight','right']]) if(actions.pressed.has(action)){campaign.select(direction);navigated=true;}
    mapView.show(campaign.mapState());
    if(navigated)mapView.focusSelected();
    //4588f0: map entry is Return only; a held JUMP belongs to 4b1580.
    if(actions.pressed.has('checkpoint'))mapView.activate();
    return;
  }
  const container = dialog || (mode === 'menu' ? $('#menu') : mode === 'paused' ? $('#pause') : mode === 'gate' ? $('#gate') : null);
  if (!container) return;
  const pressed = actions.pressed;
  const gamepadConfirm = [...input.sources].some(([k,held]) => k.startsWith('pad:') && held.has('jump')) && pressed.has('jump');
  const active=document.activeElement;
  if(active?.matches?.('.frontend-menu-range')){
    const direction=Number(actions.held?.has('turnRight'))-Number(actions.held?.has('turnLeft'));
    if(menuSliderRepeat.control!==active||menuSliderRepeat.direction!==direction)menuSliderRepeat={control:active,direction,next:uiTick+4};
    else if(direction&&uiTick>=menuSliderRepeat.next){
      const repeats=Math.min(4,Math.floor((uiTick-menuSliderRepeat.next)/4)+1);menuSliderRepeat.next+=repeats*4;
      const action=direction>0?'turnRight':'turnLeft';
      for(let i=1;i<repeats;i++)navigateMenuControls(container,{pressed:new Set([action])},{activeElement:active,wrap:false});
      actions={...actions,pressed:new Set([...pressed,action])};
    }
  }else menuSliderRepeat={control:null,direction:0,next:0};
  const result=navigateMenuControls(container,actions,{activeElement:document.activeElement,confirm:pressed.has('checkpoint')||gamepadConfirm,wrap:!((['menu','paused'].includes(mode)&&!dialog)||dialog?.classList.contains('original-submenu')||dialog?.id==='difficulty')});
  if(result.activated)input.clear();
  return Boolean(dialog);
}
function currentSoundListener(){
  return nativeSoundListener(player,{playerEnabled:scene?.props['denis.enable']??true,cameraPosition:scene?.camera.position.toArray()??[0,0,0],cameraYawUnits:followCamera?.angles[1]??Math.round((scene?.camera.rotation.y??0)*32768/Math.PI)});
}
function acceptSceneRequests(tick){
  for(const request of scene.events.requests.splice(0)){
    const transition=queueNativeSceneTransition(request,tick,{pending:pendingTransition,bonusArchive:campaign?.active?.archive});
    if(transition){
      if(pendingTransition?.kind==='checkpoint')pickups.cancelCheckpoint();
      if(pendingTransition?.kind==='retry')lifecycle.cancelRetry();
      pendingTransition=transition;player.leave.begin(31,scene.events.particles.records);transitionPresentation.close(tick);
    }
  }
}
function renderTransitionPresentation(){
  const frame=transitionPresentation.frame;
  $('#fade').hidden=frame.fade.alpha===0;
  $('#fade').style.background=`#${(frame.fade.color&0xffffff).toString(16).padStart(6,'0')}`;
  $('#fade').style.opacity=frame.fade.alpha/255;
  transitionOverlay?.update(frame,{projection:nativeProjection(scene?.referenceFov??0)});
}
function dispatchSceneTick(tick,state,{returning=false,initializing=false}={}){
  scene.boundaryRenderTick=null;
  proceduralClock.advance();
  proceduralResources.advance(proceduralClock);
  const gameplay=mode==='playing'||returning||initializing;
  const suspended=lifecycle?.suspension.active(tick,{movieActive:mode==='intro'})??false;
  scene.events.particleScheduler.updateSimulation(tick,player,scene.enemies,{suspended,visible:item=>scene.events.particleVisibility.visible(item)});
  scene.events.stunParticles.afterSimulationBatch(tick,player,{gameplay});
  scene.events.gloveSmoke.afterSimulationBatch(tick,player);
  if(!suspended)scene.vehicles?.stepCountdown(tick);
  scene.events.update(tick, player,{suspended});
  //4485b0 runs scripted vNext/vBonus before the current46a7b0 player tick.
  if(gameplay&&player)acceptSceneRequests(tick);
  scene.sounds.update(tick);
  if (mode === 'intro') for (const [index, actor] of scene.cutActors.entries()) scene.sounds.animation(`film:${index}`, actor.data, { source: actor.animation.name, sourceFrame: Math.min(actor.animation.motion.frameCount - 1, tick / 8), position: actor.mesh.position }, tick);
  if (gameplay && player) {
    if(!suspended){scene.vehicles?.stepInactive?.(tick);scene.vehicleEffectEmitters?.update(tick);}scene.vehicleVisuals?.update();
    scene.updateCollisionWorld(player.world);
    combat.beginTick();
    pickups.beginTick({tick,held:state.held,sceneId:scene.id,zones:[...scene.events.zones.values()]});
    let recentObjectsTested=false;const recentDamageObjects=()=>[...scene.objectStates.records.values()].filter(o=>o.activatedTick>=0&&o.damage).map(o=>({...o,bounds:scene.objectBounds(o)})).filter(o=>o.bounds);
    player.cameraRelativeControls = settings.controls !== 'tank'; //PD097 browser Movement setting
    player.update(state, { move: (from, to, p, context) => {
      const result = player.world.move(from, to, p, {...context,beforeFloorTail:(position,surface)=>{
        //45f4b0 surface damage precedes4689f0 water effects and423820 spheres.
        scene.playerEffects.applySurface({...surface,position});
        //45f4b0 boards a supporting ride before the same tick's vehicle
        //displacement. The player callback owns that dispatcher boundary.
        surface.floorVehicleCandidate=scene.vehicleVisuals.floorCandidate(surface);
        context.beforeFloorTail?.(position,surface);
      },afterFloor:(position,surface)=>{
        context.afterFloor?.(position,surface);
        //46abc7-46abec: 4603e0 tests recently activated damaging objects after
        //floor/water/sliding and before 466de0 and the body solver.
        recentObjectsTested=true;scene.playerEffects.applyRecentObjects(recentDamageObjects(),{tick,position});
        //466de0 follows floor/water/sliding displacement and precedes body
        //contacts. Same-tick boarding already ran it before the ride obstacle.
        if(!p.actionAudio?.pushProcessed)scene.playerContacts.beforeMove(position);
      }});
      scene.fallRecovery.update({position:result.floorProbePosition,floorFound:Number.isFinite(result.floorHeight),noGravity:context.noGravity});
      const contact=scene.playerContacts.process(result.contacts,{position:result.bodyStart??to,grounded:result.grounded,tick:p.tick});
      //The last body callback wins; attach after committing this collision
      //position and before the same local wrap's vehicle controls/animation.
      result.vehicleCandidate=contact.vehicleCandidate;
      scene.playerContacts.afterMove(result.position);return result;
    },beforeInput:()=>{
      combat.consumeAttacks(player.events);
      pickups.collectQuarter({inVehicle:!!scene.vehicles?.active});
    },afterInput:()=>{
      if(pickups.admitCheckpoint({transitioning:!!pendingTransition,inVehicle:!!scene.vehicles?.active,groundNormalY:player.groundNormalY}))pendingTransition={kind:'checkpoint',start:tick};
    } });
    scene.reflections.snapshotPlayer();
    if (player.grounded) scene.objectStates.markHeroStand(player.groundObject);
    //Paths without the on-foot floor phase (rides, NoCollision) keep the post-update test.
    if(!recentObjectsTested)scene.playerEffects.applyRecentObjects(recentDamageObjects(),{tick});
    combat.finishTick();
    const combatEffects=[...combat.events,...scene.enemies.events.splice(0)]; scene.events.electricity.consume(combatEffects,player); scene.bossVisuals.consume(combatEffects);
    for (const event of combatEffects) if (event.sound) scene.sounds.play(event.sound.replace('_','/'), tick, nativeEventSoundOptions(event));
    scene.sounds.pickupEvents(pickups.finishTick());
    scene.sounds.animation('hero', hero.data, { source: player.sourceAnimation, sourceFrame: player.sourceFrame, target: player.animation, targetFrame: player.targetFrame, blendFrames: player.blendFrames, position: player.position, disabled:player.deathAngel?.visualState.heroAlpha===0||nativeSeaHeight(player.position,scene.sea)!==null }, tick); //46978d: 4a09f0 below the sea sets the cue-disable flag (45b090)
    player.deathAngel?.scheduleSound(tick);
    //PD097 426eb0: camera-relative movement keeps the smoothed camera yaw until idle/sideways.
    followCamera.update(state, player, { allowFollow: cameraRelativeAllowsFollow({ active: player.cameraRelativeActive, follow: followCamera.follow,
      idleSamples: player.cameraRelativeIdleSamples, strongSideways: player.cameraRelativeStrongSideways }) });
    //4485b0 arms state7 after camera work; AI and attachments still finish
    //this dying tick before44aad0 consumes the request outside the dispatcher.
    for(const event of lifecycle.update({transitionBlocked:!!pendingTransition||suspended,tick,deferRetry:true,infiniteLives:!!campaign?.unlimited.lives})){
      if(event.type==='retry-pending')pendingTransition={kind:'retry',start:tick};
    }
    if(!suspended){scene.enemies.update(player, { tick: player.tick - 1, freezeTicks: pickups.stepEnemyFreeze(), culling: Number(scene.props['fog.enable'] || 0) !== 0, farClip: Number(scene.props['fog.max'] ?? 2048) });scene.characterParticles.update(tick);}
    const enemyEffects=scene.enemies.events.splice(0); scene.events.electricity.consume(enemyEffects,player); scene.bossVisuals.consume(enemyEffects);
    scene.projectiles.events.length=0;scene.projectiles.consume(enemyEffects);
    for (const event of enemyEffects) if (event.sound) scene.sounds.play(event.sound.replace('_','/'), tick, nativeEventSoundOptions(event));
    scene.bonusVisuals.stepShadows(tick, pickups.items);
    scene.playerEffects.events.length = 0;
    if(!suspended)for (const actor of scene.enemies.actors) scene.sounds.enemyAnimation(actor,tick,{coordinateZ:scene.enemies.coordinateZ});
    hero.mesh.position.set(player.position.x, player.position.y, player.position.z); const ride=scene.vehicles.visualState;hero.mesh.rotation.set(ride?-(ride.pitchUnits&~7)*Math.PI/32768:0,-player.rotationRadians,((ride?ride.rollUnits:scene.playerSliding.rollUnits)&~7)*Math.PI/32768,'ZYX');
    hero.mesh.visible = followCamera.lookTicks < 29;
    if (hero.animation.name !== player.animation) hero.animation.set(player.animation);
    scene.focus.copy(hero.mesh.position).add(new THREE.Vector3(0, 70, 0));
    const pose = followCamera.position, rotation = followCamera.rotation;
    scene.camera.position.set(pose.x, pose.y, pose.z); scene.camera.rotation.set(rotation.x, rotation.y, rotation.z, rotation.order);
    acceptSceneRequests(tick);
    if(pendingTransition?.kind==='retry'){
      pendingTransition=null; //The outer controller clears7 before world reset.
      for(const event of lifecycle.commitRetry()){
        if(event.type==='respawn'){
          //State7 renders restored T without a player/world update unless T=0.
          //Discard old catch-up time and keep held device actions for the fresh
          //input refresh. The draw latch lives until the next real player call.
          clock.reset();pendingTransition=null;audio.restartMusic();
          sceneTicks=event.nextTick;sceneTime=sceneTicks/125;
          if(event.bootstrap)dispatchSceneTick(event.renderTick,{held:new Set(state?.held??[]),pressed:new Set(),released:new Set()});
          else player.tick=event.nextTick;
          scene.boundaryRenderTick=event.renderTick;
          scene.retryDispatch={tick:event.renderTick,nextTick:sceneTicks,playerTick:player.tick,bootstrap:event.bootstrap,phase:player.capturePhase(),retainedDraw:!!player.retryPresentation,particleTick:scene.events.particleScheduler.lastSimulation};
          inventory.enter(player,event.renderTick);
          followCamera.compose(player);scene.camera.position.set(followCamera.position.x,followCamera.position.y,followCamera.position.z);
          const rotation=followCamera.rotation;scene.camera.rotation.set(rotation.x,rotation.y,rotation.z,rotation.order);
          return; //The old simulation tail is complete; render the restored world.
        }
        if(event.type==='game-over'){
          //44ab4c deletes the save and returns to the menu without a dialog.
          clock.pause();try {campaign.gameOver();mainMenu();}catch(e){status(e.message);}return;
        }
      }
      return;
    }
    if(pendingTransition&&pendingTransition.kind!=='checkpoint'&&!returning){
      if(tick>=pendingTransition.due){completeTransition(pendingTransition,state);return;}
    }
  }
  if(!suspended&&(mode==='menu'||mode==='credits')){
    scene.enemies.update(disabledPlayerContext,{tick,playerEnabled:false,culling:Number(scene.props['fog.enable']||0)!==0,farClip:Number(scene.props['fog.max']??2048)});
    scene.characterParticles.update(tick);
    for(const actor of scene.enemies.actors)scene.sounds.enemyAnimation(actor,tick,{coordinateZ:scene.enemies.coordinateZ});
  }
  scene?.events.particleScheduler.updateRender(tick,player,scene?.enemies,{suspended,visible:item=>scene.events.particleVisibility.visible(item)});
  if(scene&&(!suspended||(tick&3)===3)){
    let view;
    if(gameplay&&followCamera)view=nativeParticleViewMatrix(followCamera.position,followCamera.angles,-1);
    else{
      scene.applyCamera(mode==='intro'?(tick+1)/8:0);scene.camera.updateMatrixWorld(true);
      view=nativeParticleViewFromPreparedMatrix(scene.camera.matrixWorldInverse);
    }
    if(!suspended)scene.stepCharacterFade(view);
    if((tick&3)===3){
      const planes=adaptedParticlePlanes(nativeParticlePlanes(nativeProjection(scene.referenceFov).angle),scene.camera.aspect);
      scene.events.refreshParticleVisibility(view,{planes,farClip:scene.camera.far});
    }
  }
  scene?.bossVisuals?.updateNativeTicks(tick);
  if(gameplay&&player)inventory.update(player,tick);
  //Lifecycle normally sampled this tick already. The idempotent boundary
  //also presents any transition accepted from a later producer this tick.
  transitionPresentation.advance(tick);
}
let lastAudioFrameMilliseconds=null;
const dialogElements=document.getElementsByTagName('dialog');
function anyDialogOpen(){for(let i=0;i<dialogElements.length;i++)if(dialogElements[i].open)return true;return false;} //PD152
function frame(milliseconds) {
  requestAnimationFrame(frame);
  if(frameLimiter&&!frameLimiter.ready(milliseconds))return; //PD104
  let audioElapsed=lastAudioFrameMilliseconds===null?0:Math.max(0,milliseconds-lastAudioFrameMilliseconds);lastAudioFrameMilliseconds=milliseconds;
  if(mode!=='playing'){mainMenuView?.draw();difficultyView?.draw();} //PD150: hidden during play; their layout forces a reflow
  if(mode==='paused')pauseView?.draw({centerY:priorMode==='worldmap'?240:330});drawNativeDialog(milliseconds);
  input.gamepads(navigator.getGamepads?.(), settings.deadzone);
  if (mode !== 'playing' || anyDialogOpen()) {
    const state = input.consume(), modalHandled=menuInput(state);
    if (!modalHandled && state.pressed.has('pause') && mode !== 'credits') { if (mode === 'paused') resume(); else pause(); }
  }
  //Keyboard menu input can resume or change scenes inside this callback.
  //Those transitions discard both the saved origin and this local interval.
  if(lastAudioFrameMilliseconds===null)audioElapsed=0;
  if(menuPreview||mode==='worldmap'||(mode==='paused'&&priorMode==='worldmap'))mapView?.draw(milliseconds);
  if (!scene || ['gate', 'video', 'paused'].includes(mode) || $('#loading').hidden === false || (anyDialogOpen()&&mode!=='menu')) {
    clock.reset();
    if((mode==='paused'||(!scene&&mode==='worldmap'))&&audio.context?.state==='running'){
      if(audioElapsed>clock.maxGapSeconds*1000){pause({focusLoss:true});status('Paused after a rendering interruption. Continue when ready.');}
      else audio.tickIdle(audioElapsed);
    }
    audio.presentNative().catch(e=>status(`Sound: ${e.message}`));return;
  }
  const result = clock.frame(milliseconds / 1000, dt => {
      const state = mode === 'playing' ? input.consume() : null;
    if (state?.pressed.has('pause')&&pause()) return;
    //44b345 checks the film tail before4485b0. At remaining0 it requests
    //the next shot and skips the old shot's ordinary update entirely.
    let tick=sceneTicks;
    if(mode==='intro'){
      const film=nativeFilmTransition(tick,{frameCount:scene.data.camera?.tracks?.[0]?.frameCount,index:cutIndex,count:manifest[filmKind].length,cameraEnabled:Number(scene.props['cma.file'])!==0});
      if(film.nextScene){
        if(cutIndex+1>=manifest[filmKind].length){finishFilm();return;}
        playIntro(cutIndex+1,filmKind);tick=sceneTicks;
      }
      if(film.closeMask)transitionPresentation.close(tick,film.closeMask);
    }
    //44bdd0 mixes before its physics batch. Normalize to one measured8ms
    //step per logical tick so catch-up/display rate cannot alter admission.
    audio.tickNative(currentSoundListener(),8);
    //44b381 consumes state4 at the next global-quarter boundary, before this
    //tick's physics. Clear the request before archiving the current whole world.
    if(pendingTransition?.kind==='checkpoint'&&pickups.checkpointDue(tick)){
      const admissionTick=pendingTransition.start,countBefore=player.checkpoints;
      pendingTransition=null;
      scene.sounds.pickupEvents(pickups.commitCheckpoint({tick,captureCheckpoint:()=>lifecycle.captureCheckpoint()}));
      scene.checkpointDispatch={admissionTick,tick,playerTick:player.tick,archiveTick:pickups.checkpoint.world.tick,archiveSceneTick:pickups.checkpoint.world.world.sceneTicks,position:{...pickups.checkpoint.world.position},countBefore,countAfter:player.checkpoints,cooldown:player.nextCheckpointTick};
    }
    sceneTicks++;
    sceneTime = sceneTicks / 125;
    dispatchSceneTick(tick,state);
  });
  if (!scene) return;
  if (result.interrupted) { pause({focusLoss:true}); status('Paused after a rendering interruption. Continue when ready.'); return; }
  const renderTick=scene.boundaryRenderTick??sceneTicks;
  if (mode === 'intro') {
    // 0045d030 and0042a370 use eight8ms ticks for film actors and camera.
    const f = sceneTicks / 8; scene.applyCamera(f);
    for (const anim of scene.cutAnimations) anim.interpolated(Math.min(anim.motion.frameCount - 1, f));
  } else if (mode === 'menu' || mode === 'credits') {
    // All501 camera keys in the shipped menu are identical.
    scene.applyCamera(0);
    scene.renderEnemies();
    if (mode === 'credits') {
      const view = credits.update(sceneTicks); creditsView.draw(view);
      for (const event of credits.takeEvents()) if (event.type === 'transition') scene.sounds.play('engine/mnu_entr', event.tick);
      const items = $('#menu .menu-items'); items.hidden = !!view.page;
      items.style.transformOrigin = '50% 68.75%'; items.style.transform = `scaleY(${view.phase})`;
      if (view.done) { credits = null; showMode('menu'); $('[data-menu="credits"]').focus(); }
    }
  } else if (mode === 'playing' && player && hero) {
    const visual = player.visualState;
    hero.animation.blend(visual.source, visual.sourceFrame, visual.target, visual.targetFrame, visual.blend);
    applyPlayerBonePresentation(hero,player,scene.playerBonePresentation);
    hero.mesh.scale.setScalar(player.leave.renderScale);
    const retained=player.retryPresentation;
    if(retained){
      hero.mesh.position.set(retained.position.x,retained.position.y,retained.position.z);
      hero.mesh.rotation.set(-(retained.pitchUnits&~7)*Math.PI/32768,-retained.yawUnits*Math.PI/32768,(retained.rollUnits&~7)*Math.PI/32768,'ZYX');
    }else hero.mesh.position.set(
      THREE.MathUtils.lerp(player.previousPosition.x, player.position.x, result.alpha),
      THREE.MathUtils.lerp(player.previousPosition.y, player.position.y, result.alpha),
      THREE.MathUtils.lerp(player.previousPosition.z, player.position.z, result.alpha));
    const deathPresentation=scene.deathAngelVisuals?.update(hero.mesh,{heroVisible:followCamera.lookTicks<29});
    scene.playerAccessoryVisuals?.update();
    scene.playerHurtVisuals?.update();
    scene.playerIdleVisuals?.update(hero.mesh);
    scene.renderEnemies();scene.vehicleVisuals?.update();
    heroShadow?.update(heroShadowState(player, { position: hero.mesh.position.toArray(), visible: hero.mesh.visible&&deathPresentation?.heroShadowVisible!==false }));
    if (gloveGraphic) {
      const projectile = combat.projectile;
      gloveGraphic.mesh.visible = !!projectile?.renderPosition;
      if (projectile?.renderPosition) {
        const p = projectile.renderPosition, r = projectile.rotation;
        gloveGraphic.mesh.position.set(p.x, p.y, p.z);
        if (r) gloveGraphic.mesh.rotation.set(r.x, r.y, r.z, r.order);
        gloveGraphic.mesh.scale.setScalar(projectile.scale);
        gloveGraphic.animation.interpolated(projectile.animationFrame);
      }
    }
  }
  scene.textureAnimations?.updateNativeTicks(renderTick);
  scene.sky?.updateNativeTicks(mode==='intro'?nativeFilmSkyTick(renderTick,filmShotDurations):renderTick);
  scene.seaVisuals?.updateNativeTicks(renderTick);
  scene.bonusVisuals?.updateNativeTicks(renderTick, pickups?.items);
  if (checkpointGraphic) {
    checkpointGraphic.mesh.visible = !!pickups?.checkpointGraphic;
    if(pickups?.checkpointGraphic)checkpointGraphic.mesh.position.fromArray(pickups.checkpointGraphic.position);
    checkpointGraphic.animation.apply(nativeBonusModelFrame(renderTick,checkpointGraphic.data.motions[0].frameCount).sourceFrame);
  }
  inventory.draw(mode === 'playing' || (mode === 'paused' && priorMode === 'playing') ? player : null, renderTick, scene.id, scene.vehicles, scene.bosses, {pauseFont:hotkeyPaused&&mode==='playing'?originalFont:null,rideVisible:mode==='playing'&&!!followCamera&&followCamera.lookTicks<29});
  //Presentation consumes fixed-tick mixer decisions without another mix pass.
  audio.presentNative().catch(e => status(`Sound: ${e.message}`));
  //4a3190 reads the composed camera pitch (57d774) for the sky.type3/4 split.
  scene.backgroundPitch = followCamera ? followCamera.angles?.[0] ?? null : null;
  scene.render();
  renderTransitionPresentation();
}
try {
  if(touchDevice)THREE.ShaderChunk.colorspace_pars_fragment=fastSrgbOutput(THREE.ShaderChunk.colorspace_pars_fragment); //PD103
  renderer = new THREE.WebGLRenderer({ canvas: $('#view'), antialias: !touchDevice, alpha: false, stencil:true }); //PD101
  renderer.outputColorSpace = THREE.SRGBColorSpace; renderer.setClearColor(0x000000); resize();
  renderer.domElement.addEventListener('webglcontextlost', e => { e.preventDefault(); pause({focusLoss:true}); status('Graphics context lost. Waiting for the browser to restore rendering…'); });
  //PD091: Three re-creates its GPU state on restore and re-uploads resources on the next draw.
  renderer.domElement.addEventListener('webglcontextrestored', () => { resize(); status('Graphics restored. Continue when ready.'); });
  for (const [a, codes] of Object.entries(settings.bindings)) if (ACTIONS[a]) input.bindings[a] = codes;
  audio.volumes(settings); requestAnimationFrame(frame); start();
} catch (e) { showMode('gate'); $('#retry-start').disabled = true; status(`WebGL could not start: ${e.message}`); }
