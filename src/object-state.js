/** Source flags (+0x34), runtime flags (+0), visibility (+0x60) and zone
 * suppression (+0x64) are distinct native fields. Evidence: 0x4a8310,
 * 0x4a9ce0, 0x43df40/0x43d910/0x43fc30 and 0x43e790. */
export function nativeObjectFlags(source, difficulty = 2) {
  return ((source & 0x20) ? 1 : 0) | ((source & 0x1000) ? 2 : 0) |
    ((source & 0x4000) ? 4 : 0) | ((source & 0x802000) ? 16 : 0) |
    ((source & difficulty) ? 0 : 32);
}
export function strictBoundsOverlap(a, b) {
  return !!a && !!b && a.min.every((v, i) => v < b.max[i] && b.min[i] < a.max[i]);
}
function fallbackRecords(data) {
  const records = new Map();
  for (const p of [...(data.collisions || []), ...(data.meshes || [])]) {
    const id = p.sourceOffset ?? `${p.kind}:${p.name}`;
    if (!records.has(id)) records.set(id, { id, object: `${p.kind === 'moving' ? 'o' : 'x'}_${p.name.toLowerCase()}`, name: p.name, kind: p.kind, flags: p.flags || 0, damage: p.damage || 0, bounds: p.bounds, local: p.kind === 'moving' });
  }
  for (const p of data.proxies || []) records.set(p.sourceOffset ?? `a_${p.name}`, { id: p.sourceOffset ?? `a_${p.name}`, object: `a_${p.name.toLowerCase()}`, name: p.name, kind: 'proxy', flags: p.flags, damage: p.damage || 0, local: false });
  return [...records.values()];
}
export class NativeObjectStates {
  constructor(data, { difficulty = 2, getMeshes = () => [], getBounds, onApply, onActivate, enableEnemiesInZone } = {}) {
    this.data = data; this.difficulty = difficulty; this.getMeshes = getMeshes;
    this.getBounds = getBounds; this.onApply = onApply; this.onActivate = onActivate; this.tick = 0; this.pending = new Set(); this.enableEnemiesInZone = enableEnemiesInZone;
    this.records = new Map(); this.byObject = new Map();
    this.zones = new Map((data.zones || []).map(z => [z.name.toLowerCase(), z]));
    for (const descriptor of data.objectStates || fallbackRecords(data)) {
      const state = { ...descriptor, nativeFlags: descriptor.flags | (['proxy', 'moving'].includes(descriptor.kind) ? 0x100000 : 0), activatedTick: -1, alpha:255, enableAExplode:true, enableDExplode:true, explosion:null, removed:false, exploded:false,
        runtimeFlags: nativeObjectFlags(descriptor.flags, difficulty), visible: !(descriptor.flags & 64), zoneHidden: false, heroHit: false, heroStand: false };
      this.records.set(state.id, state);
      if (!this.byObject.has(state.object)) this.byObject.set(state.object, state);
    }
    this.apply();
  }
  get(key) { return this.records.get(key) || this.byObject.get(String(key).toLowerCase()); }
  isVisible(key) {
    const s = typeof key === 'object' ? key : this.get(key);
    return !!s && s.visible && !s.zoneHidden && !!(s.flags & this.difficulty);
  }
  // bCollide reports only runtime bit0; callers must independently apply the
  // difficulty and zone filters when querying the scene's collision world.
  isCollidable(key) { const s = typeof key === 'object' ? key : this.get(key); return !!s && !(s.runtimeFlags & 1); }
  collisionEnabled(key) { const s = typeof key === 'object' ? key : this.get(key); return this.isCollidable(s) && !s.zoneHidden && !!(s.flags & this.difficulty); }
  apply(state) {
    for (const s of state ? [state] : this.records.values()) {
      const visible = this.isVisible(s), collidable = this.collisionEnabled(s);
      for (const mesh of this.getMeshes(s) || []) mesh.visible = visible;
      this.onApply?.(s, { visible, collidable });
    }
  }
  enableZone(zone, enabled) {
    for (const s of this.records.values()) {
      // Moving/proxy bounds are supplied in world coordinates by the scene.
      // Exact source AABBs are available for static meshes; no invented radius.
      const bounds = this.getBounds?.(s) || (!s.local ? s.bounds : null);
      if (!strictBoundsOverlap(zone, bounds)) continue;
      s.zoneHidden = !enabled;
      s.runtimeFlags = (s.runtimeFlags & ~64) | (s.zoneHidden ? 64 : 0);
      this.apply(s);
    }
    // Native 0x40f180 separately tests inclusive enemy path positions.
    this.enableEnemiesInZone?.(zone, Boolean(enabled));
    return true;
  }
  activate(key, { tick=this.tick, flags=0, speed=1, spread=1, gravity=.2, rate=1 }={}) {
    const s=typeof key==='object'?key:this.get(key);if(!s)return false;
    const allowed=flags===0||((flags&0x8000)&&(s.nativeFlags&0x8000)&&s.enableAExplode)||((flags&0x200)&&(s.nativeFlags&0x200)&&s.enableDExplode)||((flags&0x400)&&(s.nativeFlags&0x400));
    if(!allowed||!s.visible||!(s.flags&this.difficulty)||s.activatedTick>=0)return false;
    s.activatedTick=tick;s.runtimeFlags|=1;s.heroStand=false;s.removed=false;s.exploded=false;
    s.explosion={speed:Math.fround(speed*.3),spread:Math.fround(spread),gravity:Math.fround(gravity),rate:Math.fround(rate)};
    this.onActivate?.(s);this.apply(s);return true;
  }
  /** Returns the records which expired this tick; 4aac9c/4aae25 also stop
   * their owner's track (+0x10c), which the caller applies. */
  update(tick) {
    this.tick=tick;const expired=[];if(tick&3)return expired;
    for(const s of this.records.values())if(s.activatedTick>=0&&Math.trunc((tick-s.activatedTick)*(s.explosion?.rate??1))>500){s.visible=false;s.removed=true;s.exploded=true;s.activatedTick=-1;this.apply(s);expired.push(s);}
    return expired;
  }
  resolve(command) {
    const object = command.object?.toLowerCase(), method = command.method.toLowerCase(), args = command.args || [];
    if (object?.startsWith('z_') && method === 'venableobjects') {
      const zone = this.zones.get(object.slice(2));
      if (zone) return () => this.enableZone(zone, Boolean(args[0]));
      return;
    }
    if (!/^[aox]_/.test(object || '')) return;
    const s = this.get(object); if (!s) return;
    if (method === 'bexplode') return () => s.activatedTick>=0;
    if (method === 'bexploded') return () => s.exploded;
    if (method === 'bexplodedonce') return () => {const completed=s.exploded;s.exploded=false;return completed;};
    if (method === 'valpha' || method === 'vblendfactor') return () => { s.alpha=Math.max(0,Math.min(255,Math.trunc(args[0])));this.apply(s);return true; };
    if (method === 'vcollidefo' && object.startsWith('x_')) return () => { s.runtimeFlags=(s.runtimeFlags&~16)|(args[0]?0:16);this.apply(s);return true; };
    if (method === 'venableaexplode') return () => { s.enableAExplode=!!args[0];return true; };
    if (method === 'venabledexplode') return () => { s.enableDExplode=!!args[0];return true; };
    if (method === 'vexplode') return () => { this.activate(s,{flags:0x400,speed:(Math.trunc(args[0]/1000)%1000)*.01,spread:(args[0]%1000)*.01,gravity:(Math.trunc(args[1]/1000)%1000)*.001,rate:(args[1]%1000)*.01});return true; };
    if (method === 'vvisible') return () => { s.visible = Boolean(args[0]); this.apply(s); return true; };
    if (method === 'bvisible') return () => s.visible;
    if (method === 'vcollide') return () => { s.runtimeFlags = (s.runtimeFlags & ~1) | (args[0] ? 0 : 1); this.apply(s); return true; };
    if (method === 'bcollide') return () => this.isCollidable(s);
    // Native 0x43d7d0/0x43dea0/0x43faa0 consume the stand latch only while
    // runtime collision is enabled. The latch can survive disabling collision.
    if (method === 'bherostand') return () => {
      if (!this.isCollidable(s) || !s.heroStand) return false;
      s.heroStand = false; return true;
    };
  }
  markHeroStand(id) {
    const s = this.get(id);
    // 0x45f4b0 writes the native +0x88 latch only before object activation.
    if (s && s.activatedTick < 0) { this.activate(s,{flags:0x8000});s.heroStand = true; }
  }
  capture() { return [...this.records].map(([id, s]) => [id, { runtimeFlags: s.runtimeFlags, visible: s.visible, zoneHidden: s.zoneHidden, heroHit: s.heroHit, heroStand: s.heroStand, activatedTick: s.activatedTick, alpha:s.alpha, enableAExplode:s.enableAExplode, enableDExplode:s.enableDExplode, explosion:structuredClone(s.explosion), removed:s.removed, exploded:s.exploded }]); }
  restore(snapshot,{nativeWorld=false}={}) {
    for (const [id, state] of snapshot || []) { const s = this.records.get(id); if (s) Object.assign(s, { heroHit: false, heroStand: false, activatedTick: -1, ...state },
      nativeWorld?{heroStand:false,enableAExplode:true,enableDExplode:true}:{}); }
    this.apply();
  }
}
