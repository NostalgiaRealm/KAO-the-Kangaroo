const f=Math.fround,sine=new Float32Array(10240);
for(let i=0;i<8192;i++)sine[i]=Math.sin(i*.0007669904152862728);
for(const [i,value]of[[0,0],[2048,1],[4096,0],[6144,-1]])sine[i]=value;
sine.set(sine.subarray(0,2048),8192);
function yawVector([x,y,z],yaw){const index=(yaw&65535)>>>3,s=sine[index],c=sine[index+2048];return[f(f(x*c)+f(z*s)),y,f(f(z*c)-f(x*s))];}
/** Original class18 player trails. Modes0/1/2 select dust, snow and dark
 * smoke; position/counter in the emitter record are mutable native state. */
export class NativeDenisSmoke {
 constructor({random,coordinateZ=-1,getPlayer=()=>null}={}){this.random=random;this.coordinateZ=coordinateZ;this.getPlayer=getPlayer;this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 uniform(){return f(this.random.next()/4294967296);}
 player(value){const p=value||this.getPlayer();if(!p?.position)throw new Error('Original DenisSmoke18 requires the current player position and yaw');return p;}
 init(group,id,player,previous){const r=group.record,origin=[f(player.position.x),f(player.position.y),f(player.position.z*this.coordinateZ)],delta=origin.map((n,i)=>f(n-r.position[i]));
  const distance=f(Math.sqrt(f(f(f(delta[2]*delta[2])+f(delta[1]*delta[1]))+f(delta[0]*delta[0])))),p={id,position:origin.slice(),age:0,lifetime:0,growth:0,color:0,acceleration:[0,f(.2),0],
   drawPosition:previous?.drawPosition?.slice()||[0,0,0],size:previous?.size||0,rgba:previous?.rgba||0,rotation:previous?.rotation?.slice()||[0,0,0],drawFlags:previous?.drawFlags||1,drawn:previous?.drawn||false};
  if(distance>1&&(r.param4>>>0)<15){p.color=r.param1===2?0x101010:0x808080;r.param4++;}else if(distance===0)r.param4=0;
  const inverse=distance>0?f(1/distance):1;p.velocity=delta.map(n=>f(f(f(n*inverse)*-2.5)*.25));
  const side=yawVector([-10,0,0],player.yawUnits),sign=f(this.uniform()*100)<50?1:-1;p.position[1]=f(p.position[1]+8);p.position=p.position.map((n,i)=>f(n+sign*side[i]));
  p.velocity[1]=f(this.uniform()+6);p.lifetime=Math.trunc(f(f(this.uniform()*10)+3));p.growth=f(f(this.uniform()*.5)+1);
  if(r.param1===2){p.growth=f(f(this.uniform()*.30000001192092896)+.2);p.lifetime=Math.trunc(f(f(this.uniform()*10)+20));const forward=yawVector([0,0,8],player.yawUnits);p.position=p.position.map((n,i)=>f(n+forward[i]));p.velocity=forward.map(n=>f(n*f(.1)));}
  r.position=origin;return p;
 }
 spawnEmitter(record){if(record.classId!==18)return null;if(![0,1,2].includes(record.param1))throw new RangeError(`Original DenisSmoke18 texture mode is undefined: ${record.param1}`);
  const player=this.player(),r={param2:0,param3:0,param4:0,flags:0,...structuredClone(record)};r.position=(r.position||r.min||[0,0,0]).map(f);
  const id=this.nextId++,g={id,record:r,capacity:10,age:0,counter:0,particles:[]};this.scheduler?.allocate(this.schedulerName,id,18,{phase:'simulation',fast:false});this.groups.set(id,g);for(let i=0;i<2;i++)g.particles.push(this.init(g,i,player));return id;
 }
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;player=this.player(player);g.age++;
  if(g.particles.length<g.capacity&&g.counter>3){g.particles.push(this.init(g,g.particles.length,player));g.counter=0;}g.counter++;
  for(let i=0;i<g.particles.length;i++){let p=g.particles[i];p.position=p.position.map((n,k)=>f(n+p.velocity[k]));p.velocity=p.velocity.map((n,k)=>f(n+p.acceleration[k]));p.age++;
   if(p.age>p.lifetime){p=this.init(g,p.id,player,p);g.particles[i]=p;}const alpha=Math.max(0,f(f(1-f(p.age/p.lifetime))*255));p.size=f(f(f(p.age*p.growth)*6)+32);p.rotation=[0,0,(p.age&127)*512];p.drawFlags=(p.drawFlags&0xef)|0xc;p.drawPosition=p.position.slice();p.rgba=((Math.trunc(alpha)<<24)|(p.color&0xffffff))>>>0;p.drawn=true;
  }
 }
 update(tick,player){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(snapshot){this.groups=new Map(structuredClone(snapshot?.groups||[]));this.nextId=snapshot?.nextId||0;this.lastBatch=snapshot?.lastBatch??-1;}
}
