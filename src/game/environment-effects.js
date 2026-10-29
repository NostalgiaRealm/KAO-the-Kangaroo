/** Named light32 (00486b20/00486950) and wind29 (00485850). Wind is
 * shared particle state; it does not apply a fabricated force to the hero. */
const f=Math.fround;
export class NativeEnvironmentEffects {
  constructor({coordinateZ=-1}={}){this.coordinateZ=coordinateZ;this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.wind={x:0,y:0,z:0};}
  spawnEmitter(r){
    if(r.classId===29){const d=r.max.map((v,i)=>f(v-r.min[i])),length=f(Math.sqrt(f(f(f(d[2]*d[2])+f(d[1]*d[1]))+f(d[0]*d[0])))),inverse=length>0?f(1/length):1,amount=f((r.param4>>>0)*.0025);
      this.wind={x:f(f(d[0]*inverse)*amount),y:f(f(d[1]*inverse)*amount),z:f(f(d[2]*inverse)*amount)*this.coordinateZ};return null;}
    const id=this.nextId++;this.scheduler?.allocate(this.schedulerName,id,32,{always:true});this.groups.set(id,{id,name:r.name,position:{x:r.min[0],y:r.min[1],z:f(r.min[2]*this.coordinateZ)},radius:0,color:[0,0,0],age:0,flags:r.flags>>>0,parameters:[r.param1,r.param2,r.param3,r.param4].map(v=>v>>>0),rgb:r.color>>>0});this.scheduler?.allocateLight(this.schedulerName,id);return id;
  }
  remove(id){this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
  update(tick){const batch=Math.floor((tick+1)/4);if((tick+1)&3||batch<=this.lastBatch)return;this.lastBatch=batch;
    for(const g of this.groups.values())this.stepGroup(g.id,tick);
  }
  stepGroup(id,tick){const g=this.groups.get(id);if(!g)return;const [radius,start,end,duration]=g.parameters;let intensity;
      // Gameplay uses x87 PC24. FSIN itself retains extended precision;
      // the arithmetic before and after it rounds at each instruction.
      if(g.flags===2)intensity=f(f(Math.sin(f(g.age*f(6.280000000000001/duration)))+1)*.5);
      else {if(duration<g.age)return;intensity=f(f(f(f(f(end-f(start))/duration)*g.age)+f(start))*.01);}
      g.radius=f(radius);g.color=[(g.rgb>>>16)&255,(g.rgb>>>8)&255,g.rgb&255].map(c=>f(c*intensity));g.age++;
      if(duration<=g.age&&g.flags===0)this.remove(g.id);
  }
  lightFor(id){return this.groups.get(id)??null;}
  get lights(){return [...this.groups.values()];}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch,wind:{...this.wind}};}
  restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;this.wind={...s.wind};}
}
