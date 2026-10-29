/** Authored footsteps41 and cold-breath44, children40/43. Sources48d6b0,
 *48e450,48cde0,48d3d0,48df70,48e030. See native-player-particles.md. */
import {nativeAdd as add,nativeMultiply as mul} from './native-float.js';
const f=Math.fround,sin=y=>{const q=(y&65535)>>>3;return !(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));};
const rotate=(v,y)=>{const s=sin(y),c=sin(y+16384);return [f(f(v[0]*c)+f(v[2]*s)),v[1],f(f(v[2]*c)-f(v[0]*s))];};
const firstFrames=[0,0,9,0],secondFrames=[7,11,0,9];
const firstOffsets=[[0,0,-10],[22,0,-24],[0,0,-10],[0,0,-10]],secondOffsets=[[22,0,-26],[0,0,-10],[22,0,-26],[30,0,-26]];
export class NativePlayerParticles {
  constructor({random,player,getPlayer=()=>player,coordinateZ=-1,floorAt=()=>null,ownerActivated=()=>false,onInvalidHandle=()=>{}}={}){
    Object.assign(this,{random,getPlayer,coordinateZ,floorAt,ownerActivated,onInvalidHandle});this.groups=new Map();this.nextId=0;this.lastBatch=-1;
    this.previousAnimation=0;this.previousFootFrame=0;this.previousFootPosition=[0,0,0];this.errors=[];
  }
  state(player=this.getPlayer()){
    if(!player)return null;const names=[...player.motions.keys()],id=name=>typeof name==='number'?name:names.indexOf(String(name).toLowerCase()),config=player.config||{};
    const keys=player.completedDraw??player;
    return {source:id(keys.sourceAnimation),sourceFrame:keys.sourceFrame,target:id(keys.animation),targetFrame:keys.targetFrame,
      position:[player.position.x,player.position.y,player.position.z*(player.coordinateZ??this.coordinateZ)],yaw:player.yawUnits,
      animations:['RunAni','RStrafeAni','LStrafeAni','BackAni'].map(k=>id(config[k])),ready:id(config.ReadyAni)};
  }
  spawnEmitter(record){
    const r={param1:0,param2:0,param3:0,param4:0,flags:0,...structuredClone(record)};r.min=r.min.map(f);r.max=r.max.map(f);
    const id=this.nextId++,kind=r.classId,slot=this.scheduler?this.scheduler.allocate(this.schedulerName,id,kind):(()=>{let i=0;while([...this.groups.values()].some(g=>g.slot===i))i++;return i;})();
    const g={id,slot,record:r,age:0,counter:0,capacity:kind===40?1:kind===43?2:0,position:r.min.slice(),velocity:(r.velocity||[0,0,0]).map(f),life:r.param1>>>0,fadeIn:r.param3>>>0,yaw:r.param4>>>0,handles:[],particles:[]};
    this.groups.set(id,g);
    if(kind===40){g.yaw=this.state()?.yaw??0;g.fadeIn=5;this.createFootprint(g);}
    else if(kind===43)this.createBreathParticle(g);
    return id;
  }
  createFootprint(g){
    const p=g.position,probe=a=>this.floorAt({x:a[0],y:a[1],z:a[2]*this.coordinateZ},{above:0,objectMask:1});
    const q=[p[0],f(p[1]+16),p[2]],hit=probe(q);if(hit)q[1]=f(hit.y);
    const angle=Math.trunc(f(g.yaw-16383.75)),dx=f(f(q[0]+48)-q[0]),dz=f(f(q[2]+48)-q[2]);
    const b=rotate([0,0,dz],angle).map((v,k)=>f(v+q[k])),c=rotate([dx,0,0],angle).map((v,k)=>f(v+q[k]));
    b[1]=f(b[1]+16);c[1]=f(c[1]+16);const hb=probe(b),hc=probe(c);if(hb)b[1]=f(hb.y);if(hc)c[1]=f(hc.y);
    //48d03b compares three stack-address differences (6,3,3), not heights.
    // Preserve the emitted geometry; this source bug does not reject slopes.
    const valid=!!(hit&&hb&&hc&&!hit.type&&hit.ownerEnabled!==false);
    const vertices=[q,b,c].map(v=>[v[0],f(v[1]+2),v[2]]);
    if(!valid)vertices[1]=vertices[2]=vertices[0].slice();
    g.owner=hit?.sourceOffset??hit?.owner??null;
    g.particles.push({kind:'footprint',vertices,rgba:Array(3).fill(valid?0x999999:0),uv:[[0,0],[255/256,0],[0,255/256]],drawn:true});
  }
  createBreathParticle(g){g.particles.push({position:g.position.slice(),velocity:g.velocity.slice(),acceleration:[0,0,0],age:0,lifetime:40,opacityRamp:0,size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false});}
  remove(id){if(!this.groups.has(id))return;this.groups.delete(id);this.scheduler?.release(this.schedulerName,id);}
  beginTick(){this.errors.length=0;}
  spawnFoot(g,offset,s){
    const position=rotate(offset,s.yaw).map((v,k)=>f(v+s.position[k]));
    const id=this.spawnEmitter({classId:40,min:position,max:position,param1:28});g.handles.push(this.groups.get(id).slot);if(g.handles.length>63)g.handles.shift();
  }
  renewFootprints(g){for(const slot of g.handles){
    const entry=this.scheduler?.slots[slot],manager=entry?this.scheduler.managers.get(entry.name):this;
    const child=entry?manager.groups.get(entry.id):[...this.groups.values()].find(g=>g.slot===slot);
    if(!child){const error={kind:'invalid-footprint-handle',slot};this.errors.push(error);this.onInvalidHandle(error);continue;}
    // Native copies the full descriptor back into this pooled slot, changing
    // only param1. Stale slot reuse may therefore affect another effect.
    child.record.param1=27;if('life'in child)child.life=27;
  }}
  stepFootprints(g,s){
    if(!s)return;
    if((s.source<5||s.source>7)&&this.previousAnimation>4&&this.previousAnimation<8){this.spawnFoot(g,[8,0,-10],s);this.spawnFoot(g,[22,0,-20],s);this.previousAnimation=2;return;}
    this.previousAnimation=s.source;
    for(let i=0;i<4;i++){
      for(const [motion,frame]of [[s.source,s.sourceFrame],[s.target,s.targetFrame]])if(motion===s.animations[i]){
        for(const [frames,offsets]of [[firstFrames,firstOffsets],[secondFrames,secondOffsets]])if(frame===frames[i]&&this.previousFootFrame!==frame){
          this.previousFootFrame=frame;this.spawnFoot(g,offsets[i],s);this.previousAnimation=s.source;this.previousFootPosition=s.position.slice();return;
        }
      }
    }
    this.renewFootprints(g);
  }
  stepBreathController(g,s){
    if(!s)return;g.age++;if(s.source!==s.ready)g.age=30;
    if(g.age>50&&f(f(this.random.next()/4294967296)*600)<10){
      g.age=0;const mouth=rotate([0,70,-30],s.yaw),v=rotate([120,90,-30],s.yaw);
      const length=f(Math.sqrt(f(f(f(v[2]*v[2])+f(v[1]*v[1]))+f(v[0]*v[0]))));
      if(length>0){const scale=f(1/length);for(let k=0;k<3;k++)v[k]=f(v[k]*scale);}
      const position=mouth.map((v,k)=>f(v+s.position[k]));this.spawnEmitter({classId:43,min:position,max:position,velocity:v});
    }
  }
  stepGroup(id,tick,player){
    const g=this.groups.get(id);if(!g)return;const kind=g.record.classId,s=kind===41||kind===44?this.state(player??this.getPlayer()):null;
    if(kind===41){this.stepFootprints(g,s);return;}if(kind===44){this.stepBreathController(g,s);return;}
    if(kind===40){
      if(g.life)g.life--;const p=g.particles[0],color=alpha=>{if(p.rgba[0]!==0)p.rgba.fill(((alpha<<24)|0x999999)>>>0);};
      if(g.life<25)color(Math.trunc(f(mul(g.life,.04)*255)));if(g.fadeIn){g.fadeIn--;color(Math.trunc(f((5-g.fadeIn)*51)));}
      if(g.owner!==null&&this.ownerActivated(g.owner))color(0);if(g.life===0)this.remove(id);return;
    }
    if(g.particles.length<2&&g.counter>2){this.createBreathParticle(g);g.counter=0;}g.counter++;g.age++;
    let dead=0;for(let i=0;i<g.particles.length;i++){
      const p=g.particles[i];for(let k=0;k<3;k++){p.position[k]=f(p.position[k]+p.velocity[k]);p.velocity[k]=f(p.velocity[k]+p.acceleration[k]);}p.age++;
      p.opacityRamp=p.opacityRamp<=.9?add(p.opacityRamp,.05):1;
      const alpha=p.age>=p.lifetime?0:f(f(f(1-f(p.age/p.lifetime))*p.opacityRamp)*255);if(p.age>=p.lifetime)dead++;
      p.size=p.age>=p.lifetime?0:f(f(mul(p.age,1.8)+16)*.5);p.rgba=((Math.trunc(alpha)<<24)|0xffffff)>>>0;
      p.rotation=[0,0,(((i&1)*2-1)*p.age&255)<<8];p.drawPosition=p.position.slice();p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawn=true;
    }if(dead>=g.particles.length)this.remove(id);
  }
  update(tick,player){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;this.errors=[];for(let slot=0;slot<512;slot++){const g=[...this.groups.values()].find(g=>g.slot===slot);if(g)this.stepGroup(g.id,tick,player);}}
  capture(){return structuredClone({groups:[...this.groups],nextId:this.nextId,lastBatch:this.lastBatch,previousAnimation:this.previousAnimation,previousFootFrame:this.previousFootFrame,previousFootPosition:this.previousFootPosition});}
  restore(s){const copy=structuredClone(s);this.groups=new Map(copy.groups);for(const k of ['nextId','lastBatch','previousAnimation','previousFootFrame','previousFootPosition'])this[k]=copy[k];this.errors=[];}
}
