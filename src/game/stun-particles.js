/** Class45 orbiting stars:48eb10/48e7d0/48e960. Undefined initial heap
 * phase is deliberately initialized to zero. */
import{nativeMultiply as mul,nativeAdd as add}from'./native-float.js';
const f=Math.fround,sin=q=>!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
export class NativeStunParticles{
 constructor({coordinateZ=-1,sounds,getPlayer,getTick=()=>0,spawnParticle}={}){Object.assign(this,{coordinateZ,sounds,getPlayer,getTick,spawnParticle});this.groups=new Map();this.nextId=0;this.lastBatch=-1;this.latch=0;}
 initialize(g,p){const r=g.record;if(r.flags===1){const player=this.getPlayer?.();if(player){const q=(player.yawUnits&65535)>>>3;r.position=[f(player.position.x+f(-44*sin(q))),f(player.position.y),f(f(player.position.z*this.coordinateZ)+f(-44*sin((q+2048)&8191)))];}}
  const phase=mul(p.index,.7850000000000001),angle=f(mul(p.age,.10466666666666667)+phase),angleY=f(mul(p.age,.15700000000000003)+phase);p.position=[f(mul(Math.sin(angle),28.80000114440918)+r.position[0]),f(add(mul(Math.sin(angleY),12.000000476837158),30)+r.position[1]),f(mul(Math.cos(angle),28.80000114440918)+r.position[2])];p.lifetime=0;p.growth=16;p.color=0xffffff;return p;}
 spawnEmitter(record){if(record.classId!==45)return null;const r={param1:0,param2:1100,flags:0,...structuredClone(record),param1:100};r.position=(r.position||[0,0,0]).map(f);const id=this.nextId++,g={id,record:r,age:0,capacity:8,lifetime:128,particles:[]};this.groups.set(id,g);this.scheduler?.allocate(this.schedulerName,id,45);
  for(let i=0;i<8;i++)g.particles.push(this.initialize(g,{index:0,age:0,size:0,rgba:0,rotation:[0,0,0],drawPosition:[0,0,0],drawFlags:1,drawn:false}));this.latch=1;if(r.param2===1100)this.sounds?.play('engine/cwirki',this.getTick());return id;}
 updateEmitter(id,r){const g=this.groups.get(id);if(!g)return false;Object.assign(g.record,structuredClone(r));if(r.position)g.record.position=r.position.map(f);return true;}
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 resetForLevel(){this.latch=0;}
 /**477610 producer tail, after simulation slot traversal; suspension does
  * not suppress this tail, but gameplay/player-enabled does. */
 afterSimulationBatch(tick,player=this.getPlayer?.(),{gameplay=true,spawnParticle=this.spawnParticle}={}){
  if((tick&3)||!gameplay||!player||player.enabled===false)return;
  const keys=player.completedDraw??player;
  const names=[...player.motions.keys()],index=value=>typeof value==='number'?value:names.indexOf(String(value).toLowerCase()),source=index(keys.sourceAnimation),frame=keys.sourceFrame;
  const position=[f(player.position.x),f(player.position.y),f(player.position.z*this.coordinateZ)];
  if(source>=0&&source===index(player.config.SplashAni)&&!this.latch&&frame<8){
   this.spawnEmitter({classId:45,position:[0,0,0],param2:1100,flags:1});
   spawnParticle?.({classId:46,position,flags:1,param1:25,param2:80,param3:400,param4:16});
  }
  if(source>=0&&[index(player.config.PainFAni),index(player.config.PainBAni)].includes(source)&&!this.latch&&frame===6){const q=(player.yawUnits&65535)>>>3;
   spawnParticle?.({classId:46,position:[f(position[0]+f(44*sin(q))),position[1],f(position[2]+f(44*sin((q+2048)&8191)))],flags:0,param1:16,param2:64,param3:400,param4:32});
  }
 }
 stepGroup(id){const g=this.groups.get(id);if(!g)return;++g.age;const alpha=Math.trunc(mul(f(1-f((g.record.param1>>>0)/(g.record.param2|0))),255));for(let i=0;i<8;i++){const p=g.particles[i];p.size=p.growth;p.drawPosition=p.position.slice();p.rotation=[0,0,0];p.drawFlags|=0x1c;p.rgba=((alpha<<24)|p.color)>>>0;p.drawn=p.drawPosition.every(Number.isFinite);p.index=i;p.age=g.age;this.initialize(g,p);}
  g.record.param1=(g.record.param1+30)>>>0;if(g.record.param1>=(g.record.param2>>>0)){this.remove(id);this.latch=0;}}
 update(tick){if(tick&3)return;const batch=tick>>>2;if(batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id);}
 capture(){return{groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch,latch:this.latch};}
 restore(s){this.groups=new Map(structuredClone(s.groups));this.nextId=s.nextId;this.lastBatch=s.lastBatch;this.latch=s.latch;}
}
