/**494050/494c00/494c90/494cc0. This collection state is independent of native
 * saves and of the level clock. Only a dirty upload clears activation. */
export class NativeProceduralResources {
  constructor(){this.entries=new Map();}
  acquire(name,phase){
    name=String(name).toLowerCase();
    if(this.entries.has(name))return this.entries.get(name);
    const entry={name,active:true,dirty:true,generatedPhase:phase&65535,uploadedPhase:phase&65535};
    this.entries.set(name,entry);return entry;
  }
  activate(name){const entry=this.entries.get(String(name).toLowerCase());if(entry)entry.active=true;}
  advance({phase,cadence}){
    if(cadence&7)return;
    for(const entry of this.entries.values())if(entry.active){entry.generatedPhase=phase&65535;entry.dirty=true;}
  }
  publish(){
    const dirty=[];
    for(const entry of this.entries.values())if(entry.dirty){entry.uploadedPhase=entry.generatedPhase;entry.dirty=false;entry.active=false;dirty.push(entry);}
    return dirty;
  }
  capture(){return structuredClone([...this.entries.values()]);}
  clear(){this.entries.clear();}
}
