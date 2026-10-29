/** Character-instance43cb50 state, separate from enemy actor alpha.
 * Advance once EACH logical tick after enemy update, unless checkpoint
 * selective suspension skips43cb50. Particle attachment quarter gates do
 * not apply here. The source uses camera-space Z, not radial distance. */
const f=Math.fround,STEP=f(.01);
export function nativeCharacterFadeStep(record,depth,min,max){
 switch(record.state){
  case 0:record.factor=depth>max?0:1;record.state=1;break;
  case 1:if(record.factor===0){if(depth<min)record.state=2;}else if(depth>max)record.state=3;break;
  case 2:if(record.factor<1){record.factor=f(record.factor+STEP);if(record.factor>=1){record.factor=1;record.state=1;}}break;
  case 3:if(record.factor>0){record.factor=f(record.factor-STEP);if(record.factor<=0){record.factor=0;record.state=1;}}break;
 }
 return record;
}
export function nativeCharacterFadeAlpha(alpha,factor){return Math.trunc(f((alpha&255)*factor))&255;}
export function nativeCharacterViewDepth(position,view,coordinateZ=1){
 const e=view.elements||view;return f(f(f(f(position.x*e[2])+f(position.y*e[6]))+f(f(position.z*coordinateZ)*e[10]))+e[14]);
}
export class NativeCharacterDistanceFade{
 constructor({min=1024,max=2048,coordinateZ=-1}={}){this.min=f(Math.min(min,max));this.max=f(Math.max(min,max));this.coordinateZ=coordinateZ;this.records=new Map();}
 register(id){if(!this.records.has(id))this.records.set(id,{state:0,factor:0});return this.records.get(id);}
 step(id,position,nativeViewMatrix,{removed=false}={}){const record=this.register(id);if(!removed)nativeCharacterFadeStep(record,nativeCharacterViewDepth(position,nativeViewMatrix,this.coordinateZ),this.min,this.max);return record;}
 alpha(id,alpha){return nativeCharacterFadeAlpha(alpha,this.register(id).factor);}
 capture(){return structuredClone([...this.records]);}
 /**Replay only. Native death/checkpoint restoration retains these character
  * instance fields; a newly loaded scene constructs fresh records. */
 restore(snapshot){this.records=new Map(structuredClone(snapshot));}
}
