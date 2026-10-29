/** Original expanding impact-smoke46,48f060/48ecf0/48ee60. Native XYZ;
 * the displayed position precedes this batch's next-position calculation. */
import {nativeMultiply} from './native-float.js';
const f=Math.fround;
export class NativeImpactSmoke {
  constructor({random,coordinateZ=-1}={}){this.random=random;this.coordinateZ=coordinateZ;this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
  initialize(group,p){
    const r=group.record;
    if(p.velocity[1]!==-1){p.velocity[0]=f(f(this.random.next()/4294967296)*65535);p.velocity[1]=-1;}
    const radius=f(f(Math.sin(f(nativeMultiply(group.progress,1.5700000000000003)/(r.param3|0)))*(r.param2-r.param4))+r.param4),angle=nativeMultiply(p.velocity[0],.017444444444444446);
    p.position=[f(f(radius*Math.sin(angle))+r.min[0]),f(f(p.age*4)+r.min[1]),f(f(radius*Math.cos(angle))+r.min[2])];p.lifetime=0;p.growth=70;
  }
  spawnEmitter(record){
    const r={param1:0,param2:0,param3:0,param4:0,...structuredClone(record)};r.min=(r.position||r.min).map(f);r.position=r.min.slice();
    const id=this.nextId++,group={id,record:r,capacity:r.param1>>>0,age:0,counter:0,progress:r.param1>>>0,modulation:f(r.scale??0),particles:[]};
    this.scheduler?.allocate(this.schedulerName,id,46);this.groups.set(id,group);
    for(let i=0;i<group.capacity;i++){const p={id:i,position:[0,0,0],velocity:[0,0,0],acceleration:[0,0,0],age:0,lifetime:0,growth:70,drawPosition:[0,0,0],size:0,rgba:0,rotation:[0,0,0],drawFlags:1,drawn:false};this.initialize(group,p);group.particles.push(p);}
    group.progress=0;return id;
  }
  remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
  stepGroup(id){
    const g=this.groups.get(id);if(!g)return;g.age++;
    const alpha=f(f(1-f(g.progress/(g.record.param3|0)))*255);if(g.modulation<0)g.modulation=f(.001);
    for(const p of g.particles){
      p.size=f(nativeMultiply(f(f(255-alpha)*p.growth),.00392156862745098)*f(g.modulation+1));p.drawPosition=p.position.slice();
      p.rotation=[0,0,(g.age<<11)&65535];p.drawFlags=(p.drawFlags&0xef)|0xc|((g.age<<11)===-65536?16:0);p.rgba=((Math.trunc(alpha)<<24)|0xffffff)>>>0;p.drawn=true;p.age=g.age;
      this.initialize(g,p);
    }
    g.progress+=30;if(g.progress>=(g.record.param3>>>0))this.remove(id);
  }
  update(tick){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
  restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;}
}
