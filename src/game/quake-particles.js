/** Quake14: original47fb00 constructor,47f660 initialization,47f7c0 update.
 * Coordinates stay native until the lighting, audio and renderer boundaries. */
import {nativeAdd, nativeMultiply} from './native-float.js';
const f = Math.fround;
export class NativeQuakeParticles {
  constructor({random, coordinateZ = -1, sounds, getTick = () => 0} = {}) {
    Object.assign(this, {random, coordinateZ, sounds, getTick});
    this.groups = new Map(); this.nextId = 0; this.lastBatch = -1;
  }
  uniform() { return f(this.random.next() / 4294967296); }
  init(group, id, previous) {
    const r = group.record, growth = f(f(this.uniform() * .5) + .5);
    const position = [f(f(this.uniform() * f(r.max[0] - r.min[0])) + r.min[0]), r.min[1], f(f(this.uniform() * f(r.max[2] - r.min[2])) + r.min[2])];
    const velocity = [f(1 - f(this.uniform() * 2)), f(f(f(this.uniform() * 3) * nativeAdd(1.3, -growth)) + 3), f(1 - f(this.uniform() * 2))];
    const acceleration = [0, nativeAdd(-.03, -nativeMultiply(this.uniform(), .05999999865889549)), 0];
    const lifetime = Math.trunc(f(f(this.uniform() * 64) + 64));
    return {id, position, velocity, acceleration, growth, lifetime, age:0,
      drawPosition:previous?.drawPosition?.slice() || [0,0,0], size:previous?.size || 0, rgba:previous?.rgba || 0,
      rotation:[0,0,0], drawFlags:previous?.drawFlags || 1, drawn:previous?.drawn || false};
  }
  spawnEmitter(record) {
    const r = {param1:0, param2:0, param3:0, param4:0, color:0xffffff, ...structuredClone(record)};
    r.min = r.min.map(f); r.max = r.max.map(f);
    const id = this.nextId++, group = {id, record:r, capacity:Math.min(64, r.param1 >>> 0), age:0, counter:0, particles:[], light:null, soundId:`quake:${id}`};
    this.scheduler?.allocate(this.schedulerName, id, 14, {phase:'simulation', whileSuspended:true});
    this.groups.set(id, group);
    for (let i = 0; i < (group.capacity >>> 1); i++) group.particles.push(this.init(group, i));
    if(r.param3)this.scheduler?.allocateLight(this.schedulerName,id);
    this.sounds?.play('engine/quake', this.getTick(), {id:group.soundId, position:r.min.map((v,k) => k === 2 ? v * this.coordinateZ : v), near:128, far:640});
    return id;
  }
  remove(id) {
    const group = this.groups.get(id); if (!group) return;
    this.sounds?.stop(group.soundId, this.getTick()); this.groups.delete(id); this.scheduler?.release(this.schedulerName, id);
  }
  stepGroup(id) {
    const group = this.groups.get(id); if (!group) return;
    const r = group.record;
    if (r.param3) group.light = {position:{x:r.min[0], y:f(r.min[1] + 16), z:r.min[2] * this.coordinateZ},
      color:[r.color >>> 16 & 255, r.color >>> 8 & 255, r.color & 255].map(v => v * 2),
      radius:f((r.param3 >>> 0) * f(f(Math.cos(f(f(3.14 / (r.param4 >>> 0)) * group.age)) * .5) + 1))};
    if (group.particles.length < group.capacity && group.counter > 5) {
      group.particles.push(this.init(group, group.particles.length)); group.counter = 0;
    }
    group.counter++; group.age++;
    for (let i = 0; i < group.particles.length; i++) {
      let p = group.particles[i];
      p.position = p.position.map((v,k) => f(v + p.velocity[k]));
      p.velocity = p.velocity.map((v,k) => f(v + p.acceleration[k]));
      if (++p.age > p.lifetime) { p = this.init(group, p.id, p); group.particles[i] = p; }
      p.size = f(p.growth * 6); p.drawPosition = p.position.slice(); p.rotation = [0,0,0]; p.drawFlags |= 0x1c;
      p.rgba = ((Math.trunc(f(f(1 - f(p.age / p.lifetime)) * 255)) << 24) | (r.color & 0xffffff)) >>> 0; p.drawn = true;
    }
  }
  update(tick) {
    const batch = Math.floor(tick / 4); if ((tick & 3) || batch <= this.lastBatch) return;
    this.lastBatch = batch; for (const id of this.groups.keys()) this.stepGroup(id);
  }
  get lights() { return [...this.groups.values()].map(g => g.light).filter(Boolean); }
  capture() { return {groups:structuredClone([...this.groups]), nextId:this.nextId, lastBatch:this.lastBatch}; }
  restore(snapshot) { this.groups = new Map(structuredClone(snapshot.groups)); this.nextId = snapshot.nextId; this.lastBatch = snapshot.lastBatch; }
}
