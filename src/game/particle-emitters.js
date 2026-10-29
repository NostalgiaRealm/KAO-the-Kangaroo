/** Named emitter records and script lifetime. Source00475260,00491640,
 * 004916c0 and00492070. Particle geometry/update classes are separate. */
export const PARTICLE_CLASSES = Object.freeze({EMPTY:-1,NONE:-1,RAIN:0,SNOW:1,SMOKE:3,WATERFALL:9,BUBBLES1:5,TELEPORT:13,QUAKE:14,RING:11,ELECTRICITY:10,SWIETLIK:17,DENISSMOKE:18,TORCH:21,LAVASPARK:22,FLAMER:23,WIND:29,LIGHT:32,BOMB:31,SLIZG:33,SKUTER:34,SNOWBOARD:35,ALIGATOR:36,LASER:37,TELEPORTB:38,DENISFEET:41,DENISSMK1:42,DENISSTEAMC:44,IMPACTSMOKE:46,GLIDER:48});
export function parseParticleEmitters(text = '') {
  const records = []; let current, declared;
  for (const raw of text.split(/\r?\n/)) {
    const line = raw.replace(/\/\/.*$/, '').trim(); if (!line) continue;
    const count = line.match(/^Num\s*=\s*(\d+)/i); if (count) { declared = +count[1]; continue; }
    const match = line.match(/^Emiter\s+(\w+)\s*=\s*(.*?)\s*$/i); if (!match) throw new Error(`Invalid particle record: ${line}`);
    const field = match[1].toLowerCase(), value = match[2];
    if (field === 'class') {
      const id = PARTICLE_CLASSES[value.toUpperCase().replace(/^CLASS_/, '')];
      if (id === undefined) throw new Error(`Unknown original particle class: ${value}`);
      current = { classId: id, className: value.toUpperCase(), skill:15 }; records.push(current);
    } else if (!current) throw new Error('Particle field precedes its class');
    else if (field === 'name') current.name = value.toLowerCase();
    else if (field === 'min' || field === 'max') { current[field] = value.split(',').map(v=>Math.fround(Number(v))); if(current[field].length!==3||current[field].some(v=>!Number.isFinite(v)))throw new Error('Invalid emitter position'); }
    else current[field] = Number.parseInt(value, 10);
  }
  if (declared !== undefined && declared !== records.length) throw new Error('Particle emitter count mismatch');
  if (records.length > 318) throw new Error('Original emitter capacity exceeded');
  const names = new Set();
  for (const record of records) { if (!record.name || names.has(record.name)) throw new Error(`Duplicate or missing particle name: ${record.name}`); names.add(record.name); }
  return records;
}
export class NativeParticleEmitters {
  constructor(text, { difficulty=2, spawn=()=>{}, remove=()=>{} }={}) {
    this.difficulty=difficulty;this.spawn=spawn;this.remove=remove;this.records=new Map();this.pending=new Set();
    for(const record of parseParticleEmitters(text))this.records.set(record.name,{...record,initialActive:!!record.active,active:!!record.active,handle:null});
    // Runtime creation is separate from parsing; retain native Active even for
    // difficulty-excluded records (their group handle remains absent).
    for(const record of this.records.values()) if(record.active && this.eligible(record))record.handle=this.spawn(record);
  }
  get(name){const record=this.records.get(String(name).toLowerCase().replace(/^p_/,''));if(!record)throw new Error(`Original emitter not found: ${name}`);return record;}
  eligible(record){return (record.skill&this.difficulty)===this.difficulty;}
  active(name){return this.get(name).active;}
  on(name){const r=this.get(name);if(this.eligible(r)){if(!r.active)r.handle=this.spawn(r);r.active=r.classId!==29;}return true;}
  off(name){const r=this.get(name);if(r.active&&this.eligible(r))this.remove(r.handle,r);r.active=false;r.handle=null;return true;}
  resolve(c){if(!c.object?.startsWith('p_')||!this.records.has(c.object.slice(2)))return;
    if(c.method==='von')return()=>this.on(c.object);
    //0043f860 receives a boolean but00491640 always removes with immediate=1.
    if(c.method==='voff')return()=>this.off(c.object);
  }
  //004922e0 archives the complete140-byte named record, including its mutable
  // descriptor. Live particles, RNG and the global pool are not in this block.
  capture(){return structuredClone([...this.records]);}
  restore(snapshot,{recreate=true}={}){for(const [name,state]of snapshot||[]){const r=this.get(name);if(recreate&&r.handle!==null)this.remove(r.handle,r);r.active=state.active;r.handle=recreate?(r.active&&this.eligible(r)?this.spawn(r):null):state.handle;}}
  /** Native checkpoint load. clearGroups must remove EVERY live group, including
   * unnamed dynamic children, without resetting shared RNG/wind/history. */
  restoreNative(snapshot,{clearGroups}={}){
    if(typeof clearGroups!=='function')throw new TypeError('Native particle archive load requires clearGroups');
    // Destructors can clear Active on current records; keep the saved bytes apart.
    const saved=structuredClone(snapshot||[]);clearGroups();this.records=new Map();
    for(const [name,state]of saved){
      const record={...state,name,handle:null};this.records.set(name,record);
      if(record.active&&this.eligible(record))record.handle=this.spawn(record);
    }
  }
}
