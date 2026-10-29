/** Dynamic player particle handles:004daae4 for movement/manual effects and
 *005660b0 for lava. Source0046a7b0,0046d4b0,0045f4b0,00460600. */
export class NativePlayerEffectEmitters {
 constructor(player,{spawn,remove,difficulty=2}={}){this.player=player;this.spawn=spawn;this.remove=remove;this.difficulty=difficulty;this.movementHandle=null;this.lavaHandle=null;player.effectEmitters=this;}
 create(classId,mode){const record={classId,name:`player-${classId}-${mode}`,position:[0,0,0],min:[0,0,0],max:[0,0,0],param1:mode,param2:20,param3:0,param4:0,color:0xffffffff,flags:0};return {classId,id:this.spawn(record)};}
 drop(field,immediate){const h=this[field];if(h!==null){this.remove(h.id,h.classId,immediate);this[field]=null;}}
 /**Immediately after mode selection, before controls and frame advancement.
  * Switching1↔3 keeps the existing handle: the native code does not replace it. */
 movement(previous,next){if(previous===0&&this.movementHandle===null){if(next===1)this.movementHandle=this.create(42,0);else if(next===3)this.movementHandle=this.create(18,0);}
  else if((previous===1||previous===3)&&next===0)this.drop('movementHandle',true);}
 /**0046d4b0 used by DW2 replay chunks1c/1d. */
 manual(enable,smoke=false){if(!enable)this.drop('movementHandle',true);else if(this.movementHandle===null)this.movementHandle=this.create(smoke?18:42,0);}
 /**Call after the damage attempt, preserving health from before that attempt.
  * Above the ten-unit floor gate retains existing lava smoke, even on a miss. */
 surface({nearFloor,material,healthBeforeDamage}){if(!nearFloor)return;
  if(material===9){const threshold=this.difficulty===1?15:this.difficulty===2?20:25;
   if((healthBeforeDamage>>>0)<threshold)this.drop('lavaHandle',false);else if(this.lavaHandle===null)this.lavaHandle=this.create(18,2);
  }else this.drop('lavaHandle',false);
 }
 clearLava(){this.drop('lavaHandle',false);}
 death(){this.drop('movementHandle',true);}
 //00460600 only writes both handles=-1. Archive loading already destroyed
 //groups and may have reused those slot IDs for freshly restored emitters.
 reset(){this.movementHandle=null;this.lavaHandle=null;}
 capture(){return structuredClone({movementHandle:this.movementHandle,lavaHandle:this.lavaHandle});}
 restore(snapshot){this.movementHandle=structuredClone(snapshot?.movementHandle??null);this.lavaHandle=structuredClone(snapshot?.lavaHandle??null);}
}
