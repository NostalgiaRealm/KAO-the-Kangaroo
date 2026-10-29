const f=Math.fround;
const identity=()=>[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1];
const sine=q=>!(q&2047)?[0,1,0,-1][(q>>>11)&3]:f(Math.sin((q&8191)*.0007669904152862728));
function multiply(a,b){const result=identity();for(let r=0;r<4;r++)for(let c=0;c<3;c++){
 const sum=f(f(f(a[r*4+1]*b[4+c])+f(a[r*4]*b[c]))+f(a[r*4+2]*b[8+c]));result[r*4+c]=r===3?f(sum+b[12+c]):sum;
 }return result;}
/**484040: the original scale/rotation matrix, with quantized sine-table
 * helpers and PC24 arithmetic. Position and returned matrix are native XYZ. */
export function nativeElectricHurtMatrix(position,delta){
 const [x,y,z]=delta,horizontal=f(Math.sqrt(f(f(x*x)+f(z*z))));
 const pitch=Math.trunc(f(f(1.5707963705062866-Math.atan2(y,horizontal))*10430.37806021874))&65535;
 const yaw=Math.trunc(f(Math.atan2(x,z)*10430.37806021874))&65535;
 let matrix=identity();matrix[0]=matrix[10]=f(.2);matrix[5]=f(.3);
 for(const [axis,angle]of[[0,pitch],[1,yaw]]){if(!angle)continue;const r=identity(),q=angle>>>3,s=sine(q),c=sine(q+2048);
  if(axis===0){r[5]=c;r[6]=s;r[9]=-s;r[10]=c;}else{r[0]=c;r[2]=-s;r[8]=s;r[10]=c;}matrix=multiply(matrix,r);
 }matrix.splice(12,3,...position);return {matrix,angles:[pitch,yaw]};
}
/** Class24 is presentation after electrical/shield damage. It deals no extra
 * damage and uses the shared512-slot simulation phase and particle RNG. */
export class NativeElectricHurt {
 constructor({random,coordinateZ=-1,getPlayer=()=>null,sounds,getTick=()=>0}={}){this.random=random;this.coordinateZ=coordinateZ;this.getPlayer=getPlayer;this.sounds=sounds;this.getTick=getTick;this.groups=new Map();this.nextId=0;this.lastBatch=-1;}
 uniform(){return f(this.random.next()/4294967296);}
 player(value){const p=value||this.getPlayer();if(!p?.position)throw new Error('Original electrical hurt24 requires the current player position and yaw');return p;}
 spawnEmitter(record){if(record.classId!==24)return null;const player=this.player(),id=this.nextId++,r={flags:0,...structuredClone(record)},g={id,record:r,age:0,capacity:r.param1,particles:[]};
  this.scheduler?.allocate(this.schedulerName,id,24,{phase:'simulation',fast:false});this.groups.set(id,g);
  const angle=f(f(f((player.yawUnits&65535)*1.5259021896696422e-5)*360)*.017472222222222222),sin=f(Math.sin(angle)),cos=f(Math.cos(angle));
  for(let i=0;i<g.capacity;i++){
   //483f00 overwrites the first position, but still consumes its three draws.
   this.uniform();this.uniform();this.uniform();
   const offset=[f(f(this.uniform()*64)*sin),f(f(this.uniform()*32)+8),f(f(this.uniform()*64)*cos)];
   g.particles.push({id:i,offset,rgba:0x80969f9f,drawFlags:1,blendMode:1,matrix:null,angles:[]});
  }
  this.sounds?.play('engine/porazeni',this.getTick());return id;
 }
 remove(id){if(this.groups.delete(id))this.scheduler?.release(this.schedulerName,id);}
 stepGroup(id,tick,player){const g=this.groups.get(id);if(!g)return;if(++g.age>=46){this.remove(id);return;}player=this.player(player);
  const origin=[f(player.position.x),f(player.position.y),f(player.position.z*this.coordinateZ)];
  for(const p of g.particles){const position=origin.map((v,i)=>f(v+p.offset[i])),delta=position.map(v=>f(f(f(f(this.uniform()*100)+v)-50)-v));
   Object.assign(p,nativeElectricHurtMatrix(position,delta));p.drawFlags=0x41;
   const alpha=Math.trunc(f(255-f(g.age*5.666666666666667)));p.rgba=((alpha<<24)|(g.record.flags===1?0x4040ff:0xff4040))>>>0;
  }
 }
 update(tick,player){const batch=Math.floor(tick/4);if((tick&3)||batch<=this.lastBatch)return;this.lastBatch=batch;for(const id of this.groups.keys())this.stepGroup(id,tick,player);}
 capture(){return {groups:structuredClone([...this.groups]),nextId:this.nextId,lastBatch:this.lastBatch};}
 restore(s){this.groups=new Map(structuredClone(s?.groups||[]));this.nextId=s?.nextId||0;this.lastBatch=s?.lastBatch??-1;}
}
