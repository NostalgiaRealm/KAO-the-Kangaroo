import {vertexGroupIndex} from '../animation.js';
import {nativeHeroBoneMatrix} from '../player-accessories.js';
const f=Math.fround;

/**46a7b0 fourth-tick blink clock, then4695f0 visible-body snapshot. The RNG
 * is shared and is consumed only on an actual interval rollover. */
export class NativePlayerBonePresentation {
 constructor(player,data,{random=player.random}={}){
  this.player=player;this.data=data;this.random=random;this.close=data.motions.find(m=>m.name.toLowerCase()===String(player.config.CloseEyes).toLowerCase());
  if(!this.close)throw new Error('Original CloseEyes motion is required');
  this.noEyes=new Set(String(player.config.NoEyesAnims||'').split(',').map(s=>s.trim().toLowerCase()));
  this.min=Number(player.config.EyesTimeMin)*4;this.max=Number(player.config.EyesTimeMax)*4;
  if(!(this.min>=1&&this.max>=this.min))throw new Error('Original eye interval configuration is invalid');
  this.presentation={eyeActive:false,eyeFrame:0,headActive:false,headOffset:0};this.reset();
 }
 reset(){this.eyeFrame=0;this.eyeInterval=0;}
 /**Call immediately after graph/vehicle/death animation advancement, only
  * once for that logical tick. Source movement/controller phase follows it. */
 advance(){if(!this.player.quarterStep)return;
  if(this.noEyes.has(this.player.animation)||this.noEyes.has(this.player.sourceAnimation)){this.eyeFrame=this.close.frameCount;this.eyeInterval=this.eyeFrame*2;}
  else{this.eyeFrame++;if(this.eyeFrame>=this.eyeInterval){if(!this.random)throw new Error('Blink rollover requires shared native RNG');this.eyeFrame=0;this.eyeInterval=(this.random.next()%(this.max-this.min+1))+this.min;}}
 }
 snapshot({heroAlpha=this.player.deathAngel?.visualState.heroAlpha??255}={}){
  if(!heroAlpha)return this.presentation;
  const eyeActive=this.eyeInterval!==0&&this.eyeFrame<this.close.frameCount-1,headOffset=f(f(f(this.player.waterHeight??0)-f(Number(this.player.config.HeadY)))-f(this.player.position.y));
  this.presentation.eyeActive=eyeActive;if(eyeActive)this.presentation.eyeFrame=this.eyeFrame;
  this.presentation.headActive=!!this.player.underwater&&headOffset>0;
  //469873-4698a2 also write565a98, which freezes464b90's idle counter (464cd5).
  this.player.idleVerticalBlocked=this.presentation.headActive;
  if(this.presentation.headActive)this.presentation.headOffset=headOffset;
  return this.presentation;
 }
 capture(){return structuredClone({eyeFrame:this.eyeFrame,eyeInterval:this.eyeInterval,presentation:this.presentation});}
 restore(state){Object.assign(this,structuredClone(state));}
}

export function nativeBoneDescendants(data,bone){
 if(!Number.isInteger(bone)||bone<0||bone>=data.objects.length)throw new RangeError('Invalid original bone');
 const selected=new Set([bone]);for(let i=bone+1;i<data.objects.length;i++){const p=data.objects[i].parentIndex;if(p===undefined)throw new Error('Prepared model lacks original parentIndex');if(p>=bone&&selected.has(p))selected.add(i);}return selected;
}
function groupSample(data,motion,frame,bone){const n=motion.frameCount,wrapped=((frame%n)+n)%n,index=Math.floor(wrapped),a=motion.keys[index][bone],b=motion.keys[(index+1)%n][bone];return{a:data.objects[bone].groups[vertexGroupIndex(a)],b:data.objects[bone].groups[vertexGroupIndex(b)],t:f(wrapped-index)};}

/**4116a0 changes only the vertex-group shape selection. The object's rigid
 * transform continues to use the current hero keys.415b70 then adds a source
 * translation to Head and descendants. Call after the ordinary hero pose.
 * This mutates only hero.animation.vertices and uploads its command vertices. */
export function applyPlayerBonePresentation(hero,player,presentation){
 const data=hero.data,state=presentation.presentation??presentation,find=name=>data.objects.findIndex(o=>o.name.toLowerCase()===String(name).toLowerCase());
 const head=state.headActive?nativeBoneDescendants(data,find(player.config.Head)):new Set(),eyes=new Set();
 if(state.eyeActive)for(const key of['Eye1','Eye2'])for(const bone of nativeBoneDescendants(data,find(player.config[key])))eyes.add(bone);
 if(!eyes.size&&!head.size)return;
 const pose=player.visualState,source=data.motions.find(m=>m.name.toLowerCase()===pose.source),target=data.motions.find(m=>m.name.toLowerCase()===pose.target),close=data.motions.find(m=>m.name.toLowerCase()===String(player.config.CloseEyes).toLowerCase()),quarter=player.drawPhase*.25,vertices=hero.animation.vertices;
 let offset=0;
 for(let bone=0;bone<data.objects.length;bone++){
  const object=data.objects[bone];if(eyes.has(bone)&&object.vertexCount){const a=groupSample(data,close,state.eyeFrame,bone),b=groupSample(data,close,state.eyeFrame+1,bone),e=nativeHeroBoneMatrix(data,source,pose.sourceFrame,target,pose.targetFrame,pose.blend,bone).elements;
   for(let vi=0;vi<object.vertexCount;vi++){const v=[0,1,2].map(j=>{const left=f(f(f(a.b[vi][j]-a.a[vi][j])*a.t)+a.a[vi][j]),right=f(f(f(b.b[vi][j]-b.a[vi][j])*b.t)+b.a[vi][j]);return f(f(f(right-left)*quarter)+left);}),i=offset+vi*3;
    vertices[i]=f(f(f(f(v[0]*e[0])+f(v[1]*e[4]))+f(v[2]*e[8]))+e[12]);
    vertices[i+1]=f(f(f(f(v[2]*e[9])+f(v[1]*e[5]))+f(v[0]*e[1]))+e[13]);
    vertices[i+2]=-f(f(f(f(v[2]*e[10])+f(v[1]*e[6]))+f(v[0]*e[2]))+e[14]);
   }
  }
  if(head.has(bone))for(let vi=0;vi<object.vertexCount;vi++)vertices[offset+vi*3+1]=f(vertices[offset+vi*3+1]+state.headOffset);
  offset+=object.vertexCount*3;
 }
 hero.animation.updateGeometry();
}
