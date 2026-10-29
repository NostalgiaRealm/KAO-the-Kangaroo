/** Script and environmental damage from0043e8a0..0043ea30,
 * 0045f4b0 and004603e0. Geometry and moving-object flags remain caller-owned. */
import {damagePlayer} from './pickups.js';
import {finishIceFloor} from './player-ice.js';
const inside=(p,min,max)=>p.x>=min[0]&&p.x<=max[0]&&p.y>=min[1]&&p.y<=max[1]&&p.z>=min[2]&&p.z<=max[2];
export class NativePlayerEffects {
  constructor(player,{difficulty=2}={}){this.player=player;this.difficulty=difficulty;this.events=[];}
  resolve(command){if(String(command.object).toLowerCase()!=='c_denis')return;
    const p=this.player,name=command.method.toLowerCase(),args=command.args||[];
    if(name==='balive')return ()=>p.health>0;
    if(['bvisible','benable','vactivate','vvisible','vremove'].includes(name))return ()=>true;
    if(name==='vkill'||name==='vhurt')return ()=>{this.hurt(name==='vkill'?100:Number(args[0]||0));return true;};
  }
  hurt(amount,{tick=this.player.tick,direction=0,shortInterval=false}={}){
    const applied=damagePlayer(this.player,amount,{tick,direction,shortInterval});
    if(applied)this.events.push({type:'environment-damage',amount,tick});return applied;
  }
  /** Invoke during collision.move, before the fourth-tick animation advance.
   * surfaceFlags is the native polygon ushort at+0x18. Ground query already
   * selected the polygon; this function does not infer it from texture names. */
  applySurface({floorHeight,surfaceFlags=0,objectDamage=0,position=this.player.position,grounded,groundObject}, {tick=this.player.tick}={}){
    const p=this.player,height=position.y,found=Number.isFinite(floorHeight),material=found?(surfaceFlags&0x3c)>>>2:0;
    //45f4b0's no-gravity early return clears565914 but retains the named
    //material booleans,565a6c inertia and566198 ground-contact state.
    finishIceFloor(p,{found});
    if(p.noGravity?.has(p.animation)){p.surfaceMaterial=0;return;}
    p.surfaceAnimationMaterial=material;
    p.surfaceGrounded=grounded??(found&&height<=floorHeight+10);
    p.surfaceMaterial=found?material:p.animation===String(p.config?.SnowbordAni).toLowerCase()?5:0;
    p.lavaActive=found&&height<=floorHeight+10&&material===9;
    const healthBeforeDamage=p.health;
    if(p.lavaActive)this.hurt(this.difficulty===1?15:this.difficulty===2?20:25,{tick,shortInterval:true});
    p.effectEmitters?.surface({nearFloor:Number.isFinite(floorHeight)&&height<=floorHeight+10,material,healthBeforeDamage});
    if(Number.isFinite(floorHeight)&&height<=floorHeight+1){
      const amount=surfaceFlags&0x1000?20:objectDamage;
      //45ffbb-45ffcc: an applied floor hit records an animated floor owner (565a2c).
      if(amount&&this.hurt(amount,{tick})&&groundObject!==undefined)this.onDamageOwner?.(groundObject);
    }
  }
  /**004603e0 tests recently activated damaging objects, even when hidden.
   * object fields: bounds={min,max}, damage, nativeFlags, activatedTick. */
  applyRecentObjects(objects,{tick=this.player.tick,position=this.player.position}={}){
    const p={...position,y:Math.fround(position.y+50)}; //4603fc: FADD 50.0
    for(const o of objects){if(!o.damage||!(o.nativeFlags&0x8600)||o.activatedTick<0||!(((tick-62)>>>0)<(o.activatedTick>>>0)))continue;
      const {min,max}=o.bounds,half=min.map((v,i)=>(max[i]-v)*.5);
      if(inside(p,min.map((v,i)=>v-half[i]),max.map((v,i)=>v+half[i])))this.hurt(o.damage,{tick,direction:32768});
    }
  }
}
