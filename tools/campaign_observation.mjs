/** Serializable pure observer. No setters, input, restoration, storage access or clocks. */
export function observeCampaignContext(config){
 if(this.id!==config.scene)throw Error('Expected named ordinary scene');
 const p=this.events?.player;
 if(!p||!this.pickups||!this.followCamera)throw Error('Incomplete ordinary runtime');
 const fields=Object.fromEntries(config.fields.filter(k=>Object.hasOwn(p,k)).map(k=>[k,structuredClone(p[k])]));
 if(!['turn','forward','strafe'].every(k=>Number.isFinite(fields.cachedControls?.[k])))throw Error('Missing persistent control cache');
 return {format:'kao-ordinary-component-snapshot-v1',scope:'Read-only component snapshot of an ordinarily paused owned page; not a save/archive or complete process snapshot.',scene:this.id,tick:p.tick,difficulty:this.difficulty,
  player:{bundle:config.bundle,fields,phase:p.capturePhase(),sampledFlags:[...p.sampledFlags],externalFlags:[...p.externalFlags]},
  active:{push:!!(this.pushables?.active||p.pushables?.active),vehicle:!!this.vehicles?.active,boss:!!this.enemies.actors.some(a=>a.specialType)},
  runtimePickups:{freezeTicks:this.pickups.freezeTicks,pendingCheckpoint:!!this.pickups.pendingCheckpoint},runtimeCombat:{gloveInFlight:!!p.gloveInFlight},
  events:this.events.capture(),enemies:this.enemies.snapshot(),pickups:structuredClone(this.pickups.items),sliding:this.playerSliding.snapshot(),camera:this.followCamera.snapshot(),cameraRuntime:{lookTicks:this.followCamera.lookTicks,lookPitch:this.followCamera.lookPitch,cameraRelativeControls:this.followCamera.cameraRelativeControls,playerEnabled:this.followCamera.playerEnabled,smoothing:this.followCamera.smoothing,sampledInput:[...this.followCamera.sampledInput]},ledge:this.playerLedge.snapshot(),
  pushContext:{format:'kao-push-component-v1',active:structuredClone(this.pushables.active),records:[...this.pushables.records.values()].map(r=>({id:r.id,offset:[...r.offset],appliedOffset:[...r.appliedOffset],bounds:structuredClone(r.bounds),matrix:r.matrix.toArray(),previousMatrix:r.previousMatrix.toArray()})),polyhedronScratch:[...this.collisionWorld.polyhedra.scratch]},
  bonePresentation:this.playerBonePresentation?.capture(),lifecycle:structuredClone(globalThis.__kao.lifecycle),
  water:this.playerWaterEffects?.capture(),effectEmitters:this.playerEffectEmitters?.capture(),sea:structuredClone(this.sea),props:structuredClone(this.props),
  unsupportedEvents:[...this.events.events.unsupported.keys()],publicState:structuredClone(globalThis.__kao.state),pendingSystems:structuredClone(globalThis.__kao.pendingSystems)};
}
