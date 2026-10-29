/** Original rain, its splashes, snow and waterfall mist. Native XYZ particles; the
 * floor and renderer boundaries reflect Z into the prepared scene. */
const f=Math.fround;
const snowCosine=Float32Array.from({length:2048},(_,i)=>Math.cos(f(i*.0030664062500000006)));
export class NativeWeatherParticles {
  constructor({random,coordinateZ=-1,floorAt=()=>null,sounds,getTick=()=>0}={}){this.random=random;this.coordinateZ=coordinateZ;this.floorAt=floorAt;this.sounds=sounds;this.getTick=getTick;this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.lastRenderBatch=-1;}
  uniform(){return f(this.random.next()/4294967296);}
  floor(position){const result=this.floorAt({x:position[0],y:position[1],z:position[2]*this.coordinateZ},{above:0,objectMask:1});return Number.isFinite(result?.y)?f(result.y):null;}
  range(r,axis,u=this.uniform()){return f(f(u*f(r.max[axis]-r.min[axis]))+r.min[axis]);}
  init(group,id,previous) {
    const r=group.record,p={id,position:[0,0,0],velocity:[0,0,0],acceleration:[0,0,0],age:0,lifetime:0,growth:0,fade:0,floor:0,
      drawPosition:previous?.drawPosition?.slice()||[0,0,0],size:previous?.size||0,rgba:previous?.rgba||0,rotation:previous?.rotation?.slice()||[0,0,0],drawFlags:previous?.drawFlags||1,drawn:previous?.drawn||false};
    if(r.classId===0){
      p.position=[this.range(r,0),0,this.range(r,2)];p.position[1]=!previous?this.range(r,1):r.flags===1?r.max[1]:f(f(this.uniform()*128)+r.max[1]);p.origin=p.position.slice();
      p.velocity=[f(this.uniform()*.4000000059604645),f(f(this.uniform()*4)-8),0];p.acceleration[1]=f(f(f(this.uniform()*.004999999888241291)-.02)*4);
      const floor=this.floor(p.position);p.floor=floor??r.min[1];p.noFloor=floor===null;p.line=previous?.line?.slice()||Array(6).fill(0);p.lineColors=previous?.lineColors?.slice()||[(r.color|0x80000000)>>>0,(0x80000000|((r.color>>>16&255)>>>1)<<16|((r.color>>>8&255)>>>1)<<8|((r.color&255)>>>1))>>>0];
      // 004796a0 extends the persistent native-space renderer bounds at birth,
      // including the floor endpoint. Respawns do not shrink earlier bounds.
      for(let k=0;k<3;k++){group.bounds.min[k]=Math.min(group.bounds.min[k],p.position[k],k===1?p.floor:p.position[k]);group.bounds.max[k]=Math.max(group.bounds.max[k],p.position[k],k===1?p.floor:p.position[k]);}
    } else if(r.classId===1) {
      p.age=Math.trunc(f(this.uniform()*128));
      if(!previous){p.position=[this.range(r,0),r.max[1],this.range(r,2)];const floor=this.floor(p.position)??r.min[1];p.position[1]=f(r.max[1]-f(this.uniform()*f(r.max[1]-floor)));}
      else p.position[1]=f(f(this.uniform()*128)+r.max[1]);
      p.velocity[1]=f(-2.625*1.5);p.acceleration[1]=f(f(this.uniform()*.0005000000237487257)-.002);p.growth=f(f(this.uniform()*4)+5);
      p.position[0]=this.range(r,0);p.position[2]=this.range(r,2);p.floor=this.floor(p.position)??r.min[1];if(!previous)p.size=f(p.growth*4);
      //47a558-47a56e extend the group box with the flake and its floor point, then publish it.
      const floorPoint=[p.position[0],p.floor,p.position[2]];
      for(let k=0;k<3;k++){group.bounds.min[k]=Math.min(group.bounds.min[k],p.position[k],floorPoint[k]);group.bounds.max[k]=Math.max(group.bounds.max[k],p.position[k],floorPoint[k]);}
      group.renderBounds={min:group.bounds.min.map((v,k)=>Math.min(v,group.bounds.max[k])),max:group.bounds.max.map((v,k)=>Math.max(v,group.bounds.min[k]))};
    } else {
      if(r.flags&1){const u=this.uniform();p.position=[this.range(r,0,u),r.min[1],this.range(r,2,u)];p.growth=f(this.uniform()+2);}
      else {p.position=[this.range(r,0),r.min[1],this.range(r,2)];p.growth=f(f(this.uniform()*4)+2);}
      p.velocity[1]=f(f(f(this.uniform()*.5)+.4)*2);
      p.lifetime=Math.trunc(f(f(this.uniform()*10)+f(Math.abs(f(r.max[1]-r.min[1]))/p.velocity[1])));
    }
    return p;
  }
  spawnEmitter(record) {
    if(![0,1,9].includes(record.classId))return null;
    const r={flags:0,param1:0,param2:0,param3:0,param4:0,color:0xffffff,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
    if(r.classId===1&&r.max[1]<r.min[1])[r.min[1],r.max[1]]=[r.max[1],r.min[1]];
    const id=this.nextId++,group={id,record:r,capacity:r.classId===9?10:r.param1,age:0,counter:0,particles:[]};
    if(r.classId===0||r.classId===1)group.bounds={min:r.min.slice(),max:r.max.slice()};
    this.scheduler?.allocate(this.schedulerName,id,r.classId,r.classId===0?{phase:'render',fast:false,always:true}:{phase:'simulation',fast:false});this.groups.set(id,group);
    if(r.classId!==9)for(let i=0;i<group.capacity;i++)group.particles.push(this.init(group,i));
    //47a9f6: after the initial inits the renderer box returns to the authored box.
    if(r.classId===1)group.renderBounds={min:r.min.map((v,k)=>Math.min(v,r.max[k])),max:r.max.map((v,k)=>Math.max(v,r.min[k]))};
    if(r.classId===0){const distance=r.flags===1?32000:256,min=r.min.map(n=>f(n-distance)),max=r.max.map(n=>f(n+distance));if(this.coordinateZ===-1)[min[2],max[2]]=[-max[2],-min[2]];group.soundId=`weather:${id}`;this.sounds?.play('engine/deszcz',this.getTick(),{id:group.soundId,bounds:{min,max},far:0});}
    return id;
  }
  remove(id){const group=this.groups.get(id);if(group?.soundId)this.sounds?.stop(group.soundId,this.getTick());if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
  beginBatch(tick){this.lastBatch=Math.floor(tick/4);}
  stepGroup(id,tick,player) {
    const group=this.groups.get(id);if(!group)return;const r=group.record,snow=r.classId===1;
    if(r.classId===0){this.stepRain(group,player);return;}if(group.kind==='rainSplash'){this.stepSplash(group);return;}
    if(!snow){if(group.particles.length<group.capacity&&group.counter>10){group.particles.push(this.init(group,group.particles.length));group.counter=0;}group.counter++;group.age++;}
    for(let i=0;i<group.particles.length;i++) {
      let p=group.particles[i];p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
      if(snow) {
        if(p.position[1]<=p.floor){group.particles[i]=this.init(group,p.id,p);continue;}
        p.drawPosition=p.position.slice();const axis=(i&1)?0:2;p.drawPosition[axis]=f(p.drawPosition[axis]+f(snowCosine[(p.age&127)*16]*64));
        if(!(p.age&3)) {const height=f(p.position[1]-p.floor),alpha=Math.trunc(height>128?f(p.fade*200):f(f(height*.0078125)*200));
          p.fade=p.fade<1?f(p.fade+.1):1;p.rgba=((alpha<<24)|r.color)>>>0;}
        p.rotation=[0,0,(p.age&255)*256];p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawn=true;
      } else {
        if(p.age>p.lifetime){p=this.init(group,p.id,p);group.particles[i]=p;}
        p.fade=p.fade<.9?f(p.fade+.05):1;const alpha=f(f(1-f(p.age/p.lifetime))*255);
        if(r.flags===0){p.size=f(f(f(f(f(p.growth*16)+p.age)*r.param4)*.01)+32);p.rotation=[0,0,(p.age&255)*256];p.drawFlags=(p.drawFlags&0xef)|0xc;}
        else {p.size=f(f(f(f(f(f(p.growth*32)*f(1-f(alpha*.00390625)))+40)*(r.param4>>>0))*.01)+64);
          const angle=f(360-f(Math.atan2(f(r.max[2]-r.min[2]),f(r.max[0]-r.min[0]))*57.324840764331206));
          const yaw=Math.trunc(f((f(angle+720)%360)*182.04444444444445))&65535;p.rotation=[0,yaw,(p.age&1023)*64];p.drawFlags&=0xe3;}
        p.drawPosition=p.position.slice();p.rgba=((Math.trunc(f(alpha*p.fade))<<24)|(r.color&0xffffff))>>>0;p.drawn=true;
      }
    }
  }
  stepRain(group,player) {
    for(let i=0;i<group.particles.length;i++) {
      let p=group.particles[i];const time=f(p.age),accelerationTime=f(f(time-1)*.5);
      p.position=p.origin.map((n,k)=>f(n+f(f(time*p.velocity[k])+f(accelerationTime*p.acceleration[k]))));p.age++;
      if(p.position[1]>p.floor){p.line=[...p.position,f(p.position[0]-1),f(p.position[1]+25),p.position[2]];p.drawn=true;}
      else {if(!p.noFloor&&player){const d=p.position.map((n,k)=>f(n-[player.position.x,player.position.y,player.position.z*this.coordinateZ][k]));
        const distance=f(Math.sqrt(f(f(f(d[2]*d[2])+f(d[1]*d[1]))+f(d[0]*d[0]))));if(distance<512)this.spawnRainSplash([p.position[0],p.floor,p.position[2]],f(.6));}
        group.particles[i]=this.init(group,p.id,p);}
    }
  }
  spawnRainSplash(position,scale=f(.6)) {
    // Private kind100 identifies the renderer adapter, not a named native class.
    const id=this.nextId++,group={id,kind:'rainSplash',record:{classId:100,name:'rain-splash'},capacity:0,age:0,counter:0,particles:[]};
    this.scheduler?.allocate(this.schedulerName,id,0,{phase:'simulation',fast:false});group.capacity=Math.trunc(f(f(this.uniform()*5)+2));this.groups.set(id,group);
    for(let i=0;i<group.capacity;i++){let velocity=[f(.6-f(this.uniform()*1.2000000476837158)),1,f(.6-f(this.uniform()*1.2000000476837158))],acceleration=[0,f(-.01),0];const pos=position.map(f);
      if(i===0){pos[1]=f(pos[1]+4);velocity=[0,0,0];acceleration=[0,0,0];}
      group.particles.push({id:i,position:pos,velocity,acceleration,age:0,lifetime:0,floor:0,growth:f(scale*4),fade:0,drawPosition:[0,0,0],size:0,rgba:i===0?0x80ff0000:0,rotation:[0,0,0],drawFlags:i===0?1:0,drawn:false,
        line:Array(6).fill(0),lineColors:i===0?[0,0]:[0xffa0a0ff,0xffc8c8ff],kind:i===0?'billboard':'line'});
    }
    return id;
  }
  stepSplash(group) {
    if(++group.age>=15){this.remove(group.id);return;}const alpha=Math.trunc(f(f(1-f(group.age/15))*255));
    for(const p of group.particles){p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
      if(p.kind==='line'){p.line=[...p.position,p.position[0],f(p.position[1]+2),p.position[2]];p.lineColors=[((alpha<<24)|0xa0a0ff)>>>0,((alpha<<24)|0xc8c8ff)>>>0];}
      else{p.size=f(group.age*p.growth);p.rotation=[0x3fff,0,0];p.drawPosition=p.position.slice();p.drawFlags&=0xe3;p.rgba=((alpha<<24)|0x9696aa)>>>0;}p.drawn=true;
    }
  }
  update(tick,player){const batch=Math.floor(tick/4);if(!(tick&3)&&batch>this.lastBatch){this.beginBatch(tick);for(const [id,g] of this.groups)if(g.record.classId!==0)this.stepGroup(id,tick,player);}
    if((tick&3)===3&&batch>this.lastRenderBatch){this.lastRenderBatch=batch;for(const [id,g] of this.groups)if(g.record.classId===0)this.stepGroup(id,tick,player);}}
  capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch,lastRenderBatch:this.lastRenderBatch};}
  restore(snapshot){this.groups=new Map(structuredClone(snapshot?.groups||[]));this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;this.lastRenderBatch=snapshot?.lastRenderBatch??-1;}
}
