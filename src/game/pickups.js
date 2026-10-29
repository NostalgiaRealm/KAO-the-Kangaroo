/** Original pickup/inventory rules: 004678f0, 0041aff0, 00463690,
 * 0046a7b0, 0041b9a0, and WorldMap TempSave/LoadBonuses. */
export const PICKUP_NAMES = ['coin', 'health50', 'life', 'checkpoint', 'health25', 'glove',
  'coins10', 'freeze', 'random', 'speed7', 'speed12'];
const pointInside = (p, min, max) => p.x >= min[0] && p.x <= max[0] && p.y >= min[1] && p.y <= max[1] && p.z >= min[2] && p.z <= max[2];

/** Exact 004991b0/00499240 LCG and range conversion. A shared caller-owned
 * instance is required for complete original RNG stream parity. */
/**00499190: protected CallDLL resolves to WINMM!timeGetTime, then ADD18. */
export function nativeRandomSeed(milliseconds){return ((Math.trunc(milliseconds)>>>0)+0x12)>>>0;}
export class NativeRandom {
  constructor(seed = nativeRandomSeed(performance.now())) { this.state = seed >>> 0; }
  next() { this.state = (Math.imul(this.state, 0x343fd) + 0x269ec3) >>> 0; return this.state; }
  range(count) { return Math.trunc(this.next() * (1 / 4294967296) * count); }
}

export function damagePlayer(player, amount, { tick = player.tick, direction = 0, shortInterval = false, releaseVersion = player.releaseVersion ?? 0, invincible = !!player.cheats?.energy } = {}) {
  //557d44 is ReleaseVersion: the shipped player rejects even lethal damage
  //during the first250 ticks. It is not restricted to an attract/demo mode.
  if (!amount || (releaseVersion && tick < 250)) return false;
  const last = player.lastDamageTick ?? -(player.config?.NoHurtTime ?? 62) * 4;
  if (amount < 100 && tick < last + (shortInterval ? 40 : (player.config?.NoHurtTime ?? 62) * 4)) return false;
  player.lastDamageTick = tick;
  const delta = (player.yawUnits - direction) & 65535;
  //4636fb: movement mode5661c0 1 (ice/snowboard) or2 (ride) writes0, so
  //no pain transition is queued for those modes.
  const mode = player.vehicles?.active ? 2 : player.sliding?.mode ?? 0;
  player.hurtDirection = mode === 1 || mode === 2 ? 0 : delta < 0x4000 || delta > 0xc000 ? 2 : 1;
  //463570/463690: unlimited energy (578d4c) still admits damage of100 or more.
  if (!invincible || amount >= 100) player.health = Math.max(0, player.health - amount);
  //4637e6/46361b: a lethal hit latches the enemy-contact counter (566998=999999).
  if (player.health <= 0) player.enemyContactUntil = tick + 999999;
  player.invulnerableUntil = tick + (player.config?.NoHurtTime ?? 62) * 4;
  player.onDamage?.(tick);
  return true;
}

export function canPlaceCheckpoint(player, context = {}) {
  const tick = context.tick ?? player.tick;
  if (!context.held?.has('checkpoint') || player.checkpoints < 1 || player.health < 1 || context.inVehicle || context.transitioning) return false;
  if (!player.grounded || !(context.groundNormalY >= 0.8) || tick < (player.nextCheckpointTick || 0)) return false;
  if (String(context.sceneId || '').slice(0, 4).toLowerCase() === 'boss') return false;
  for (const zone of context.zones || []) if ((zone.type & 0x80) && pointInside(player.position, zone.min, zone.max)) return false;
  return true;
}

export class NativePickups {
  constructor(player, bonuses, { difficulty = 2, cameraFollow = true, random = new NativeRandom(), campaign, spawnEffect, sounds, popups, onCheckpointPlaced } = {}) {
    this.player = player; this.difficulty = difficulty; this.cameraFollow = cameraFollow; this.random = random;
    this.spawnEffect=spawnEffect;this.sounds=sounds;this.popups=popups;
    this.onCheckpointPlaced=onCheckpointPlaced;this.checkpointGraphic=null;
    this.items = bonuses.map((item, index) => ({ ...item, index, active: (item.difficulty & difficulty) !== 0,
      collected: false, hidden: false, resolvedType: null }));
    player.maxHealth ??= player.config?.Energy ?? 100;
    player.coins ??= campaign?.coins ?? 0; player.gloves = campaign?.gloves ?? player.gloves ?? 1;
    player.lives ??= campaign?.lives ?? 3; player.checkpoints ??= 1;
    player.speedupFrames ??= 0; this.freezeTicks = 0; this.events = []; this.checkpoint = null;
  }
  /** Start one logical dispatch. Pending checkpoint state4 survives until a
   * later global-quarter predispatch commits it or a vNext supersedes it. */
  beginTick(context = {}) {
    this.events = [];
    this.tickContext = { ...context, tick: context.tick ?? this.player.tick - 1 };
    return this.events;
  }
  /**4678f0 runs on the hero's wrap, never inferred from world time. */
  collectQuarter(context = {}) {
    context = { ...this.tickContext, ...context };
    const tick = context.tick ?? this.player.tick - 1;
    if (!(context.quarterStep ?? this.player.quarterStep)) return this.events;
    const p = this.player.position, width = this.cameraFollow && !context.inVehicle ? 30 : 60;
    const min = [p.x - width, p.y, p.z - width], max = [p.x + width, p.y + 100, p.z + width];
    for (const item of this.items) {
      const q = item.position;
      if (item.active && !item.hidden && (item.difficulty & this.difficulty) && pointInside({ x: q[0], y: q[1], z: q[2] }, min, max)) this.collect(item, tick);
    }
    return this.events;
  }
  /**46b0a8 queues state4 before the remaining graph work. Keep admission
   * separate from the actual archive, which occurs outside46a7b0. */
  admitCheckpoint(context = {}) {
    context = { ...this.tickContext, ...context };
    if (this.pendingCheckpoint || !(context.quarterStep ?? this.player.quarterStep) || !canPlaceCheckpoint(this.player, context)) return false;
    this.pendingCheckpoint = context;
    this.player.nextCheckpointTick = context.tick + 125;
    return true;
  }
  finishTick() { return this.events; }
  checkpointDue(tick) {
    return !!this.pendingCheckpoint && tick > this.pendingCheckpoint.tick && (tick & 3) === 0;
  }
  /**44b345/44b381: commit state4 before a later global-quarter dispatch.
   * Archive current due-tick state, then emit/spend. Cooldown dates admission. */
  commitCheckpoint(context = {}) {
    const tick = context.tick ?? this.player.tick;
    if (!this.checkpointDue(tick)) return [];
    const final = { ...this.pendingCheckpoint, ...context, tick };
    if (!final.captureCheckpoint) throw new Error('Checkpoint commit requires a world capture callback');
    this.pendingCheckpoint = null; this.events = [];
    this.placeCheckpoint(final, final.captureCheckpoint, { admitted: true, preserveCooldown: true });
    return this.events;
  }
  cancelCheckpoint() { const pending=!!this.pendingCheckpoint;this.pendingCheckpoint=null;return pending; }
  update(context = {}) {
    this.beginTick(context); this.collectQuarter(); this.admitCheckpoint();
    return this.finishTick();
  }
  /**40c800 remembers the old nonzero counter before decrementing. Call once
   * immediately before an enemy update, and never while that update is skipped. */
  stepEnemyFreeze() {
    const before = this.freezeTicks;
    if (before > 0) this.freezeTicks--;
    return before;
  }
  collect(item, tick = this.player.tick) {
    if (!item.active) return false;
    const p = this.player;
    let type = item.type;
    if (type === 8) { type = this.random.range(11); item.resolvedType = type; this.popups?.revealRandom(type,item.position,tick); }
    if ((type === 1 || type === 4) && p.health <= 0 && item.type !== 8) return false;
    item.active = false; item.collected = true;
    switch (type) {
      case 0: case 6:
        p.coins += type === 0 ? 1 : 10;
        this.popups?.awardLife(p.coins,item.position,tick);
        // The original tests equality modulo 50 after pickup. It does not
        // award a life merely for crossing a multiple with the ten-coin item.
        if (p.coins % 50 === 0) { p.lives++; this.sounds?.play('engine/zycie',tick);this.events.push({ type: 'extra-life', coins: p.coins, tick, ...(this.sounds?{soundHandled:true}:{}) }); }
        break;
      case 1: case 4: if (p.health > 0) {
        const health=p.health+(type===1?50:25);p.health=Math.min(p.maxHealth,health);
        //4678f0 emits a second, silent class15 only for overflowing health50.
        if(type===1&&health>p.maxHealth)this.spawnEffect?.({classId:15,position:item.position.slice(),param1:255,tick});
      } break;
      case 2: p.lives++; break;
      case 3: p.checkpoints++; break;
      case 5: p.gloves++; break;
      case 7: this.freezeTicks = 1000; break;
      case 8: damagePlayer(p, 20, { tick }); break;
      case 9: case 10:
        p.speedupFrames += Math.trunc(Math.max(1, p.config?.[type === 9 ? 'SpeedUp1Timeout' : 'SpeedUp2Timeout'] ?? (type === 9 ? 7 : 12)) * 125 / 4);
        break;
      default: throw new Error(`Unknown original pickup type ${type}`);
    }
    this.spawnEffect?.({classId:15,position:item.position.slice(),param1:item.type,tick});
    this.events.push({ type: 'pickup', item: item.index, sourceType: item.type, effectType: type, name: PICKUP_NAMES[type], tick, ...(this.spawnEffect?{soundHandled:true}:{}) });
    return true;
  }
  /**0043e660/0043e6f0: inclusive source point test. Showing without the
   * revive argument keeps collected items inactive; hiding changes no count. */
  setZoneVisibility(zone,visible,{revive=false}={}) {
    for(const item of this.items){const [x,y,z]=item.position;if(!pointInside({x,y,z},zone.min,zone.max))continue;
      if(!visible)item.hidden=true;
      else if(item.active||revive){item.active=true;item.hidden=false;if(revive)item.collected=false;}
    }
    return true;
  }
  placeCheckpoint(context, capture, { admitted = false, preserveCooldown = false } = {}) {
    if (!admitted && !canPlaceCheckpoint(this.player, context)) return false;
    const p = this.player, tick = context.tick ?? p.tick;
    // Native saves the world before spawning the checkpoint graphic and
    // decrementing its carried count. The callback owns the world schema.
    const world = capture();
    this.spawnEffect?.({classId:15,position:[p.position.x,p.position.y,p.position.z],param1:254,tick});
    this.checkpoint = { tick, sceneId: context.sceneId, position: { ...p.position }, yawUnits: p.yawUnits,
      world, items: this.items.map(item => ({ active: item.active, hidden: item.hidden })) };
    this.checkpointGraphic={position:[p.position.x,p.position.y+120,p.position.z]};
    this.onCheckpointPlaced?.(this.checkpointGraphic.position);
    if (!p.cheats?.checkpoints) p.checkpoints--; //41b354/41bb87: 578d58
    if (!preserveCooldown) p.nextCheckpointTick = tick + 125;
    this.events.push({ type: 'checkpoint-placed', tick, position: { x: p.position.x, y: p.position.y + 120, z: p.position.z }, ...(this.spawnEffect?{soundHandled:true}:{}) });
    return true;
  }
  /**41b0f0 restores parent pickup bytes before the optional4b06b0 pass.
   * A death-free bonus return keeps the archive exactly; state7 inside the
   * bonus enables the collected-state pass through5581ec. */
  restoreParentArchive(archive, {collectedWords,applyCollected=false}={}) {
    this.items=structuredClone(archive.items);this.freezeTicks=archive.freezeTicks;
    this.checkpoint=structuredClone(archive.checkpoint);
    if(applyCollected)this.applyCollectedState(collectedWords,{levelEntry:false});
  }
  /** Source TempLoadBonuses rules: health/freeze/speed pickups return on
   * respawn; coins/lives/gloves/random stay collected. Carried checkpoint
   * pickups return on level entry but remain consumed on checkpoint respawn. */
  applyCollectedState(collectedWords, { levelEntry = false } = {}) {
    const respawns = new Set([1, 4, 7, 9, 10]);
    for (const item of this.items) {
      const consumed = !!((collectedWords[item.index >>> 5] || 0) & (1 << (item.index & 31)));
      item.collected = consumed;
      item.active = !!(item.difficulty & this.difficulty) && (respawns.has(item.type) || (levelEntry && item.type === 3) || !consumed);
    }
  }
  getCollectedWords() {
    const words = Array(Math.ceil(this.items.length / 32)).fill(0);
    for (const item of this.items) if (item.collected) words[item.index >>> 5] = (words[item.index >>> 5] | (1 << (item.index & 31))) >>> 0;
    return words;
  }
}
