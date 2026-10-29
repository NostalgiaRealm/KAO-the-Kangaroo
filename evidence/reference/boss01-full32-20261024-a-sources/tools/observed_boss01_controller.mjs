/** External route controller only. It observes detached state and returns
 * ordinary key requests; it neither imports the engine nor changes its state.
 * Strategy distances are CPU-tested choices, not original gameplay rules. */
export class ObservedBoss01Controller {
  constructor({ targetHits = 1, dodgeAt = 150, maxTicks = 1500 } = {}) {
    this.targetHits = targetHits; this.dodgeAt = dodgeAt; this.maxTicks = maxTicks;
    this.phase = 'lure'; this.target = null; this.dodge = null;
    this.startTick = null; this.lastTick = null;
  }
  /** Compact detached observation used by the trusted-key browser runner. */
  update(observation) {
    const decision = this.observe({ tick: observation.tick, state: observation.state,
      bosses: { hits: observation.hits }, enemies: (observation.actors ?? []).map(a => ({
        ...a, animationSlot: a.slot, anvilOrigin: a.origin, anvilWait: a.wait,
      })) });
    return { ...decision, browserKeys: decision.keys, keys: decision.held };
  }
  observe({ tick, state, enemies, bosses }) {
    const actors = enemies?.actors ?? enemies;
    const anvil = actors?.find(a => a.specialType === 5);
    const boss = actors?.find(a => a.specialType === 6);
    const stop = (reason, success = false) => ({ done: true, success, reason,
      phase: this.phase, held: [], keys: [], target: this.target });
    if (!Number.isInteger(tick) || !state || !anvil || !boss || !bosses)
      return stop('missing detached observation');
    if (this.lastTick !== null && tick < this.lastTick) return stop('clock rewind');
    if (this.lastTick !== null && tick - this.lastTick > 32) return stop('observation gap');
    this.startTick ??= tick; this.lastTick = tick;
    if (state.health <= 0) return stop('player dead');
    if (state.y < -450) return stop('left central arena floor');
    if (bosses.hits >= this.targetHits) return stop('accepted hit observed', true);
    if (tick - this.startTick > this.maxTicks) return stop('bounded trial expired');
    const origin = anvil.anvilOrigin;
    if (!origin || ![state.x, state.y, state.z, state.yawUnits,
      origin.x, origin.z, boss.position.x, boss.position.z].every(Number.isFinite))
      return stop('invalid detached pose');
    const bx = boss.position.x - origin.x, bz = boss.position.z - origin.z;
    const length = Math.hypot(bx, bz) || 1;
    if (this.phase === 'lure') {
      this.target = [origin.x + bx / length * 140, origin.z + bz / length * 140];
      if ([2, 4].includes(boss.state)) {
        this.phase = 'trap'; this.target = [origin.x, origin.z];
      }
    }
    if (this.phase === 'trap' && anvil.state === 0x40 && anvil.anvilWait < this.dodgeAt) {
      this.phase = 'dodge';
      this.dodge = [origin.x - bx / length * 120, origin.z - bz / length * 120];
    }
    if (this.phase === 'dodge') {
      this.target = this.dodge;
      if (anvil.state === 8) this.phase = 'lure';
    }
    const attacking = boss.state === 0x41 && boss.animationSlot !== 4;
    if (attacking) this.target = [boss.position.x, boss.position.z];
    const dx = this.target[0] - state.x, dz = this.target[1] - state.z;
    const distance = Math.hypot(dx, dz);
    const desired = Math.round(Math.atan2(-dx, dz) * 32768 / Math.PI) & 65535;
    const delta = ((desired - state.yawUnits) << 16) >> 16, held = [];
    if (Math.abs(delta) > 650 && distance > 10) held.push(delta < 0 ? 'turnLeft' : 'turnRight');
    if (distance > (attacking ? 55 : 18) && Math.abs(delta) < 4096) held.push('forward');
    if (attacking && distance < 100 && Math.abs(delta) < 4096) held.push('punch');
    const physical = { turnLeft: 'ArrowLeft', turnRight: 'ArrowRight', forward: 'ArrowUp', punch: 'ControlLeft' };
    return { done: false, success: false, phase: this.phase, target: [...this.target],
      attacking, distance, delta, held, keys: held.map(key => physical[key]) };
  }
}
