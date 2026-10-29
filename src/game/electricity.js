/** Class10 electricity: constructors0047e300/0047d430, update0047dcc0,
 * strict sphere roots004920f0. Original00477270 updates this render batch once
 * per >=4 elapsed ticks. Here each four-tick batch runs, independent of FPS. */
import { damagePlayer } from './pickups.js';
const f=Math.fround, axes=['x','y','z'];
const point=a=>Array.isArray(a)?{x:a[0],y:a[1],z:a[2]}:{...a};
export function electricityHitsSphere(a,b,center,radius=32){
  const d=axes.map(k=>f(b[k]-a[k])),v=axes.map(k=>f(a[k]-center[k]));
  const aa=f(d.reduce((s,x)=>s+x*x,0)),bb=f(2*v.reduce((s,x,i)=>s+x*d[i],0));
  const disc=f(bb*bb-(v.reduce((s,x)=>s+x*x,0)-radius*radius)*aa*4);
  if(!(disc>0)||!aa)return false;const sqrt=f(Math.sqrt(disc)),den=f(aa+aa),hi=f((sqrt-bb)/den),lo=f((-bb-sqrt)/den);
  return (hi>0&&hi<1)||(lo>0&&lo<1);
}
export class NativeElectricity {
  constructor({random,coordinateZ=-1,bossAnchors,onBeamStep,spawnEffect}={}){this.random=random;this.coordinateZ=coordinateZ;this.bossAnchors=bossAnchors;this.onBeamStep=onBeamStep;this.spawnEffect=spawnEffect;this.beams=new Map();this.nextId=0;this.pending=new Set();this.events=[];this.lastBatch=-1;this.jitterY=new Float32Array(64);this.jitterWidth=new Float32Array(64);this.visualJitterY=new Float32Array(64);this.visualJitterWidth=new Float32Array(64);}
  spawn({origin,target,segments=32,color=0xffffff,mode=0,light=0,name=null,jitterExtent=0}){
    if(!origin||!target||segments<3||segments>63)throw new Error('Invalid original electricity descriptor');
    const id=this.nextId++,beam={id,name,origin:point(origin),target:point(target),segments,color:color===0xffffff?0x646eff:color,mode,light,age:0,active:true};
    this.scheduler?.allocate(this.schedulerName,id,10,{phase:'render'});
    if(mode===2&&this.random){beam.origin.x=f(beam.target.x+jitterExtent-this.random.next()/4294967296*jitterExtent*2);beam.origin.y=beam.target.y;beam.origin.z=f(beam.target.z+(jitterExtent-this.random.next()/4294967296*jitterExtent*2)*this.coordinateZ);}
    this.beams.set(id,beam);if(light)this.scheduler?.allocateLight(this.schedulerName,id);return id;
  }
  spawnEmitter(r){if(r.classId!==10){if(r.classId!==-1)this.pending.add(`particle class${r.classId}`);return null;}
    const convert=a=>({x:a[0],y:a[1],z:f(a[2]*this.coordinateZ)});
    return this.spawn({name:r.name,origin:convert(r.min),target:convert(r.max),segments:r.param1,color:r.color,mode:r.flags&255,light:r.param4,jitterExtent:r.param2});
  }
  remove(id){if(id!==null){this.beams.delete(id);this.scheduler?.release(this.schedulerName,id);}}
  lightFor(id){const b=this.beams.get(id);if(!b?.active||!b.light||!Number.isFinite(b.lightIntensity))return null;
    const a=b.renderOrigin||b.origin,target=b.renderTarget||b.target;return {position:b.mode===0?{x:f((a.x+target.x)*.5),y:f((a.y+target.y)*.5),z:f((a.z+target.z)*.5)}:{...target},radius:f(b.lightIntensity),color:[b.color>>>16&255,b.color>>>8&255,b.color&255]};
  }
  byName(name){return [...this.beams.values()].find(b=>b.name===name);}
  /** Boss controllers supply original anchors; all coordinates are prepared. */
  consume(events,player){for(const event of events){const a=event.actor,key=`boss:${a?.index}`;
    if(event.type==='boss-electricity-anchor')for(const name of event.emitterNames){const b=this.byName(name);const anchor=event.origin;if(b&&anchor)b.target=point(anchor);else if(b)this.pending.add('boss4 animated emitter anchor');}
    if(event.type==='boss-flying-beam'){
      let b=this.byName(key);if(!event.active){if(b)this.remove(b.id);continue;}if(!event.target)continue;
      if(!b){const [segments,jitterExtent,,light,color,mode]=event.parameters;const id=this.spawn({name:key,origin:event.origin,target:event.target,segments,jitterExtent,light,color,mode});b=this.beams.get(id);}
      b.origin=point(event.origin);b.target=point(event.target);
    }
    if(event.type==='boss-electricity-fire'){const [segments,jitterExtent,,light,color,mode]=event.parameters;
      const anchor=event.origin;if(!anchor){this.pending.add('boss4 animated beam origin');continue;}
      this.spawn({name:key,origin:point(anchor),target:{...player.position,y:f(player.position.y+32)},segments,jitterExtent,light,color,mode});}
    if(event.type==='boss-dive-end'||(event.type==='boss-electricity-hit'&&event.removeBeam)){
      const b=this.byName(key);if(b)this.remove(b.id);
    }
  }}
  update(tick,player){this.events.length=0;const batch=Math.floor((tick+1)/4);if(batch<=this.lastBatch||((tick+1)&3))return;
    this.lastBatch=batch;this.beginRenderBatch(tick);
    for(const b of this.beams.values())this.stepGroup(b.id,tick,player);
    this.endRenderBatch(tick);
  }
  beginRenderBatch(){this.visualJitterY.set(this.jitterY);this.visualJitterWidth.set(this.jitterWidth);}
  stepGroup(id,tick,player){const b=this.beams.get(id);if(!b?.active)return;
      if(b.mode===1&&player){if(player.health<1){this.remove(b.id);player.electricTilt=null;return;}
        if(this.random)player.electricTilt={pitch:this.random.next(),roll:this.random.next()};
        if(!player.invincible){player.health=Math.max(0,player.health-1);if(player.health===0)player.enemyContactUntil=tick+999999;}
        this.events.push({type:'electricity-drain',beam:b.id,tick,health:player.health});}
      b.age++; b.renderOrigin=point(b.origin); b.renderTarget=point(b.target);
      if(b.light&&this.random)b.lightIntensity=b.mode===0?b.light+this.random.next()/4294967296*b.light*.5:this.random.next()/4294967296*b.light;
      if(player){const center={...player.position,y:f(player.position.y+64)};
        if(b.mode!==1&&!(player.enemyContactUntil>tick)&&electricityHitsSphere(b.origin,b.target,center)){
          const applied=damagePlayer(player,20,{tick,direction:player.yawUnits});
          this.spawnEffect?.({classId:24,param1:16,flags:1},tick);player.enemyContactUntil=tick+260;
          this.events.push({type:'electricity-contact',beam:b.id,tick,applied,particles:[0x18]});}
        if(b.mode===1)b.target={...player.position,y:f(player.position.y+32)};
      }
      this.onBeamStep?.(b,player);
  }
  endRenderBatch(){
    // Shared visual tables regenerate AFTER all beam updates, even in a scene
    // without beam groups. Geometry consumes the prior tables for this batch.
    if(this.random){for(let i=0;i<64;i++)this.jitterY[i]=this.random.next()/4294967296*45-25;for(let i=0;i<64;i++)this.jitterWidth[i]=this.random.next()/4294967296*16-8;}
  }
  capture(){return {beams:structuredClone([...this.beams]),nextId:this.nextId,lastBatch:this.lastBatch,jitterY:[...this.jitterY],jitterWidth:[...this.jitterWidth],visualJitterY:[...this.visualJitterY],visualJitterWidth:[...this.visualJitterWidth]};}
  restore(s){this.beams=new Map(structuredClone(s.beams));this.nextId=s.nextId;this.lastBatch=s.lastBatch;this.jitterY.set(s.jitterY);this.jitterWidth.set(s.jitterWidth);this.visualJitterY.set(s.visualJitterY);this.visualJitterWidth.set(s.visualJitterWidth);this.events.length=0;}
}
