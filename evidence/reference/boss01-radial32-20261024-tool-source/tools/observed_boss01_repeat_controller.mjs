/** Experimental external second-cycle steering. CPU planning only until
 * explicitly handed off; no engine imports or writes. */
export class ObservedBoss01RepeatController {
  constructor({ targetHits = 2, radius = 180, retreat = 300, maxTicks = 4000 } = {}) {
    Object.assign(this, { targetHits, radius, retreat, maxTicks });
    this.phase = 'retreat'; this.target = null; this.startTick = null; this.lastTick = null;
  }
  update(observation) {
    return this.observe({ tick: observation.tick, state: observation.state,
      bosses: { hits: observation.hits }, enemies: (observation.actors ?? []).map(a => ({
        ...a, animationSlot: a.slot, anvilOrigin: a.origin, anvilWait: a.wait,
      })) });
  }
  observe({ tick, state, enemies, bosses }) {
    const actors = enemies?.actors ?? enemies, boss = actors?.find(a => a.specialType === 6);
    const anvil = actors?.find(a => a.specialType === 5), origin = anvil?.anvilOrigin;
    const stop = (reason, success = false) => ({ done: true, reason, success, held: [], keys: [], phase: this.phase, target: this.target });
    if (!Number.isInteger(tick) || !state || !bosses || !origin || !boss ||
      ![state.x, state.y, state.z, state.yawUnits, boss.cooldown].every(Number.isFinite))
      return stop('missing detached observation, including boss cooldown');
    this.startTick ??= tick;
    if (this.lastTick !== null && (tick < this.lastTick || tick - this.lastTick > 32)) return stop('clock gap/rewind');
    this.lastTick = tick;
    if (bosses.hits >= this.targetHits) return stop('accepted hit observed', true);
    if (state.health <= 0 || state.y < -450) return stop('health/floor guard');
    if (tick - this.startTick > this.maxTicks) return stop('bounded trial expired');
    const bx = boss.position.x - origin.x, bz = boss.position.z - origin.z;
    const bl = Math.hypot(bx, bz) || 1, px = state.x - origin.x, pz = state.z - origin.z;
    if (this.phase === 'retreat') {
      this.target ??= [origin.x - bx / bl * this.retreat, origin.z - bz / bl * this.retreat];
      if (anvil.state === 8 && boss.state === 1 && boss.cooldown <= 0 && bl > 260) this.phase = 'lure';
    }
    if (this.phase === 'lure') {
      const current = Math.atan2(pz, px), desired = Math.atan2(bz, bx);
      const diff = Math.atan2(Math.sin(desired - current), Math.cos(desired - current));
      const theta = current + Math.max(-.5, Math.min(.5, diff));
      const r = Math.abs(diff) > .5 ? this.radius : 140;
      this.target = [origin.x + Math.cos(theta) * r, origin.z + Math.sin(theta) * r];
      if ([2, 4].includes(boss.state) && anvil.state !== 0x40) { this.phase = 'trap'; this.target = [origin.x, origin.z]; }
    }
    if (this.phase === 'trap' && anvil.state === 0x40) {
      this.phase = 'dodge'; this.target = [origin.x - bx / bl * 120, origin.z - bz / bl * 120];
    }
    if (this.phase === 'dodge' && anvil.state === 8) {
      this.phase = 'retreat'; this.target = [origin.x - bx / bl * this.retreat, origin.z - bz / bl * this.retreat];
    }
    const attacking = boss.state === 0x41 && boss.animationSlot !== 4;
    const target = attacking ? [boss.position.x, boss.position.z] : this.target;
    const dx = target[0] - state.x, dz = target[1] - state.z, distance = Math.hypot(dx, dz);
    const desired = Math.round(Math.atan2(-dx, dz) * 32768 / Math.PI) & 65535;
    const delta = ((desired - state.yawUnits) << 16) >> 16, held = [];
    if (Math.abs(delta) > 650 && distance > 10) held.push(delta < 0 ? 'turnLeft' : 'turnRight');
    if (distance > (attacking ? 55 : 18) && Math.abs(delta) < 4096) held.push('forward');
    if (attacking && distance < 100 && Math.abs(delta) < 4096) held.push('punch');
    return { done: false, held, keys: held, phase: this.phase, target, distance, attacking };
  }
}
