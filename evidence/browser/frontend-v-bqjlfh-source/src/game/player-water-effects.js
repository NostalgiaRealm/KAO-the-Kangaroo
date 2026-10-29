import {nativeSeaHeight} from './fall-recovery.js';
const f=Math.fround;
const point=p=>Array.isArray(p)?p:[p.x,p.y,p.z];
const object=p=>({x:p[0],y:p[1],z:p[2]});

/**45f4b0 material7 water-height cache and4689f0 player entry/wading effects.
 * Floor callbacks use prepared coordinates; particle descriptors use native
 * coordinates and preserve the precise pre-collision player position. */
export class NativePlayerWaterEffects {
  constructor(player,{random,sea={},floorAt,spawn,sounds,waterEnabled=true}={}){
    Object.assign(this,{player,random,sea,floorAt,spawn,sounds,waterEnabled});
    this.coordinateZ=player.coordinateZ??1;this.waterHeight=0;this.lastProbeTick=0;this.events=[];
    player.waterEffects=this;this.reset();
  }
  reset(){this.previousMaterial=0;this.seaInside=false;this.wadingInside=false;this.loopSound=null;this.player.underwater=false;this.player.waterHeight=this.waterHeight;}
  native(p){return point(p).map((n,k)=>f(k===2?n*this.coordinateZ:n));}
  probe(position,above){return this.floorAt?.(object(position),{above,objectMask:0});}
  /**Call after floor resolution, before4689f0 and the movement sphere. The
   * source retains the cached height on misses or a non-water polygon. */
  floor({position,preGravityPosition=position,surfaceFlags=0,noGravity=false},tick=this.player.tick){
    if(noGravity){this.previousMaterial=0;return;}
    const material=(surfaceFlags&0x3c)>>>2;
    if(material===7&&(this.previousMaterial!==7||((tick-this.lastProbeTick)>>>0)>31)){
      const hit=this.probe(point(preGravityPosition),150);
      if(hit&&((hit.surfaceFlags&0x3c)>>>2)===6)this.waterHeight=f(hit.y);
      this.lastProbeTick=tick;
    }
    this.previousMaterial=material;
    this.player.underwater=!!this.waterEnabled&&material===7&&point(position)[1]<this.waterHeight;
    this.player.waterHeight=this.waterHeight;
  }
  emit(record){const r={name:`player-water-${record.classId}`,param1:0,param2:0,param3:0,param4:0,color:0,flags:0,min:[0,0,0],max:[0,0,0],...record};
    this.events.push(r);
    //477a10 class27 has no constructor, allocation or RNG use.
    if(r.classId===27)return null;
    return this.spawn?.(r);
  }
  step(position=this.player.position,tick=this.player.tick){
    this.events.length=0;if(!this.player.health)return;
    const p=this.native(position),water=nativeSeaHeight(p,{...this.sea,tick});
    if(water===null)this.seaInside=false;
    else{if(!this.seaInside)this.emit({classId:25,position:p.slice(),max:[p[0],f(water+10),p[2]],heroPosition:p.slice()});this.seaInside=true;}
    if(!this.player.underwater){
      this.wadingInside=false;
      if(this.loopSound!==null&&(this.sounds?.active?.has(this.loopSound)??true)){
        this.sounds?.stop(this.loopSound,tick);this.loopSound=null;this.sounds?.play('engine/splash',tick);
      }
    }else{
      if(!this.wadingInside){
        this.emit({classId:25,position:p.slice(),max:[p[0],this.waterHeight,p[2]],heroPosition:p.slice()});
        this.loopSound=this.sounds?.play('engine/brodzeni',tick)??'player-water-loop';
      }
      this.wadingInside=true;
    }
    if(tick%20===0&&this.player.underwater){
      const query=[point(position)[0],this.waterHeight,point(position)[2]],hit=this.probe(query,50);
      if(hit&&point(position)[1]<hit.y){
        const surface=[p[0],f(hit.y),p[2]];
        this.emit({classId:6,position:surface,param1:32,param2:130,param3:30});
        if(tick%200!==0){
          const count=Math.trunc(f(f(this.random.next()/4294967296)*2))+2;
          this.emit({classId:5,position:surface.slice(),min:[f(p[0]-20),p[1],f(p[2]-20)],max:[f(surface[0]+20),surface[1],f(surface[2]+20)],param1:count,param2:1,param4:1});
        }
      }
    }
    if(tick===0)this.emit({classId:27,position:p.slice(),handledNoOp:true});
  }
  capture(){return structuredClone({waterHeight:this.waterHeight,lastProbeTick:this.lastProbeTick,previousMaterial:this.previousMaterial,seaInside:this.seaInside,wadingInside:this.wadingInside,loopSound:this.loopSound,underwater:this.player.underwater});}
  restore(snapshot){const {underwater,...state}=structuredClone(snapshot);Object.assign(this,state);this.player.underwater=underwater;this.player.waterHeight=this.waterHeight;this.events.length=0;}
}
