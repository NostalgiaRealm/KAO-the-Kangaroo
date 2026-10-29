import * as THREE from 'three';

/**448d60 calls each family once per world pass;4aa3b0 splits its first call
 * into these four object arrays. File WOBJ order is NOT this draw order. */
export const NATIVE_WORLD_FAMILIES=Object.freeze(['static','moving','pushable','proxy','pickup','billboard','character','hero','cutscene']);
export const NATIVE_HERO_SUBDRAWS=Object.freeze({glove:0,reflection:1,body:2,accessories:3,idleProp:4,angel:5});
const familyIndex=new Map(NATIVE_WORLD_FAMILIES.map((name,index)=>[name,index]));
const integer=(value,name)=>{if(!Number.isSafeInteger(value)||value<0)throw new RangeError(`Invalid native world ${name}`);return value;};
const alphaByte=value=>{integer(value,'alpha');if(value>255)throw new RangeError('Resolve native owner alpha to a byte before selecting draws');return value;};
const worldPass=pass=>{if(pass!==0&&pass!==1)throw new RangeError('Invalid native world pass');return pass;};

/**Tuple ordering avoids invented limits/bit packing for source indices.
 * index is the native family array index (not mesh allocation or depth).
 * subdraw orders complete owner draws, e.g. main then reflection; command
 * orders that draw's authored display blocks/command ranges. */
export function nativeWorldOrder({pass=0,family,index=0,subdraw=0,command=0}){
 worldPass(pass);if(!familyIndex.has(family))throw new TypeError(`Unknown native world family ${family}`);
 return{pass,family,index:integer(index,'index'),subdraw:integer(subdraw,'subdraw'),command:integer(command,'command')};
}
export function compareNativeWorldOrders(a,b){
 return a.pass-b.pass||familyIndex.get(a.family)-familyIndex.get(b.family)||a.index-b.index||a.subdraw-b.subdraw||a.command-b.command;
}
/**All world draws share one Three list, including blend0. This changes only
 * list membership; alphaTest, blending, depth and colors remain owner state. */
export function setNativeWorldRenderOrder(object,descriptor){
 const order=nativeWorldOrder(descriptor);object.userData.nativeWorldOrder=order;
 object.renderOrder=order.pass*NATIVE_WORLD_FAMILIES.length+familyIndex.get(order.family);
 for(const m of Array.isArray(object.material)?object.material:[object.material])if(m){if(!m.transparent){m.transparent=true;m.needsUpdate=true;}m.forceSinglePass=true;}
 return object;
}
/**Install for the world list only. Unannotated background objects retain
 * their explicit renderOrder; complete native tuples ignore depth/material. */
export function compareNativeWorldRenderItems(a,b){
 const x=a.object?.userData.nativeWorldOrder,y=b.object?.userData.nativeWorldOrder;
 return(x&&y?compareNativeWorldOrders(x,y):a.renderOrder-b.renderOrder)||a.id-b.id;
}

/**rdx6f10005760 maps state2 directly to D3DCMP. Original reciprocal Z uses
 * GREATER(EQUAL), hence LESS(EQUAL) with the port's standard depth buffer. */
export function nativeWorldPassState(pass){worldPass(pass);return{depthWrite:pass===0,depthFunc:pass===0?THREE.LessEqualDepth:THREE.LessDepth};}

/**46d8f0/470a50. Alpha below255 moves both authored block lists to pass1.
 * The strip byte is the uploaded alpha, WITHOUT ownerAlpha multiplication.
 * model=true selects cached T83d headers (cull2 rather than map cull3).
 * expanded triangles force no culling only in the deformed path. */
export function nativeMapBlockState(part,ownerAlpha=255,{pass=ownerAlpha===255?part.displayPass:1,exploded=false,model=false}={}){
 alphaByte(ownerAlpha);worldPass(pass);worldPass(part.displayPass);
 const visible=ownerAlpha===255?part.displayPass===pass:pass===1;
 const raw=part.rawDisplayInfo??((part.blendMode<<1)|Number(part.doubleSided)),untextured=!model&&!!(part.texture&0x8000);
 let blendMode=untextured?0:(raw>>1)&3;if(!untextured&&blendMode===0&&ownerAlpha!==255)blendMode=2;
 const doubleSided=!!(raw&1)||exploded;
 return{pass,visible,blendMode,doubleSided,nativeCullMode:doubleSided?1:model?2:3,untextured,
  fog:blendMode===0||blendMode===2,stripAlphaMultiplier:1,...nativeWorldPassState(pass)};
}

/**Material state for a previously selected native draw. A common transparent
 * list does not imply alpha blending. Optional side is supplied by the owning
 * mesh adapter because prepared winding and mirrored matrices differ. */
export function applyNativeWorldDrawState(material,{blendMode,depthWrite,depthFunc,fog,side}){
 if(!Number.isInteger(blendMode)||blendMode<0||blendMode>3)throw new RangeError('Unknown native world blend mode');
 if(!material.transparent){material.transparent=true;material.needsUpdate=true;}material.forceSinglePass=true;
 material.blending=blendMode===0?THREE.NoBlending:THREE.CustomBlending;material.blendEquation=THREE.AddEquation;
 material.blendSrc=[THREE.OneFactor,THREE.OneFactor,THREE.SrcAlphaFactor,THREE.ZeroFactor][blendMode];
 material.blendDst=[THREE.ZeroFactor,THREE.OneFactor,THREE.OneMinusSrcAlphaFactor,THREE.SrcColorFactor][blendMode];
 material.depthWrite=depthWrite;material.depthFunc=depthFunc;
 if(fog!==undefined&&material.fog!==fog){material.fog=fog;material.needsUpdate=true;}
 if(side!==undefined&&material.side!==side){material.side=side;material.needsUpdate=true;}
 return material;
}

/**Owner CALL descriptors, before4142f0 filters individual command alpha.
 * Apply policy:'owner', descriptor actorAlpha/passMask, and the explicit draw
 * state after the model adapter update. hasAlpha is native model+ac, based on
 * original command bytes. Visibility/frustum/texture crossfade remain callers.
 * Proxy special cases intentionally preserve source4aa480 behavior. */
export function nativeWorldModelPasses(kind,alpha=255,{hasAlpha=true,reflected=false,deformed=false,activated=false,hurtOverlay=false}={}){
 alphaByte(alpha);
 const draw=(pass,passMask,actorAlpha,blendMode,extra={})=>({pass,passMask,actorAlpha,blendMode,reflected,policy:'owner',fog:blendMode===0||blendMode===2,...nativeWorldPassState(pass),...extra});
 if(kind==='character')return alpha===0?[]:alpha===255?[draw(0,1,255,0),...(hasAlpha?[draw(1,2,255,2)]:[])]:[draw(1,3,alpha,2)];
 if(kind==='proxy'){
  const passes=alpha===255?[0,...(hasAlpha?[1]:[])]:[1];
  if(deformed||activated)return alpha===255?passes.map(pass=>draw(pass,1,255,pass?2:0,{innerPass:0,expanded:activated})):[];
  return passes.map(pass=>draw(pass,1<<pass,reflected?alpha:255,pass?2:0));
 }
 if(kind==='cutscene')return[draw(0,1,255,0),draw(1,2,255,0)];
 if(kind==='pickup'||kind==='glove')return[draw(0,3,255,0)];
 if(kind==='angel')return alpha?[draw(0,3,alpha,2)]:[];
 if(kind==='hero'||kind==='idle-prop'){
  if(!alpha)return[];
  if(hurtOverlay)return alpha===255?[]:[draw(1,3,255-alpha,2,{color:0xff0000})];
  return[draw(0,3,alpha,alpha===255?0:2)];
 }
 if(kind==='accessory')return alpha?[draw(0,3,alpha,2)]:[];
 throw new TypeError(`Unknown native world model owner ${kind}`);
}
