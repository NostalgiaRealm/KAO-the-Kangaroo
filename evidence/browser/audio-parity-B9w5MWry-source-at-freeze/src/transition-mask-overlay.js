import {loadJSON} from './assets.js';
import {nativeMaskProjectedVertices} from './game/transition-presentation.js';

export const TRANSITION_MASK_MODELS=['models/misc/mask-denis/output.bin.json','models/misc/mask-gameover/output.bin.json'];
/**The two source meshes terminate at rectangular outer boundaries. Expanded
 * viewports need opaque coverage beyond those boundaries; preserve every
 * authored vertex and append only outside bands, never resize the aperture. */
export function nativeMaskViewportBands(xy,{width=640,height=480}={}){
  let left=Infinity,right=-Infinity,top=Infinity,bottom=-Infinity;
  for(let i=0;i<xy.length;i+=2){left=Math.min(left,xy[i]);right=Math.max(right,xy[i]);top=Math.min(top,xy[i+1]);bottom=Math.max(bottom,xy[i+1]);}
  const s=Math.min(width/640,height/480),x=(640-width/s)/2,y=(480-height/s)/2,x2=640-x,y2=480-y,bands=[];
  if(left>x)bands.push([x,y,Math.min(left,x2),y2]);if(right<x2)bands.push([Math.max(right,x),y,x2,y2]);
  if(top>y)bands.push([x,y,x2,Math.min(top,y2)]);if(bottom<y2)bands.push([x,Math.max(bottom,y),x2,y2]);
  return bands;
}
export function nativeMaskTrianglePath(data,scale,projection,viewport){
  const xy=nativeMaskProjectedVertices(data.mesh.positions,scale,projection),index=data.mesh.indices;let path='';
  for(let i=0;i<index.length;i+=3){const a=index[i]*2,b=index[i+1]*2,c=index[i+2]*2;path+=`M${xy[a]} ${xy[a+1]}L${xy[b]} ${xy[b+1]}L${xy[c]} ${xy[c+1]}Z`;}
  for(const [x,y,x2,y2]of nativeMaskViewportBands(xy,viewport))path+=`M${x} ${y}L${x2} ${y}L${x2} ${y2}L${x} ${y2}Z`;
  return path;
}
/**Opaque original geometry above DOM HUD; no new WebGL context. SVG uses a
 * single nonzero-fill path so adjacent triangles do not acquire canvas seams.
 * Native640x480 framing expands at the sides on wide views, vertically on tall
 * views. SVG edge rasterization is a presentation adaptation, not pixel parity. */
export async function createNativeTransitionMaskOverlay({container,document:doc=globalThis.document,load=loadJSON,signal,zIndex=6}={}){
  const models=await Promise.all(TRANSITION_MASK_MODELS.map(path=>load(path,signal)));signal?.throwIfAborted();
  const element=doc.createElementNS('http://www.w3.org/2000/svg','svg'),path=doc.createElementNS('http://www.w3.org/2000/svg','path');
  element.setAttribute('viewBox','0 0 640 480');element.setAttribute('preserveAspectRatio','xMidYMid meet');element.setAttribute('aria-hidden','true');element.setAttribute('data-native-transition-mask','');
  Object.assign(element.style,{position:'absolute',pointerEvents:'none',zIndex:String(zIndex),overflow:'hidden',display:'none'});
  path.setAttribute('fill','#000');path.setAttribute('fill-rule','nonzero');element.appendChild(path);container?.appendChild(element);
  let disposed=false,lastKey='',lastFrame=null,lastOptions={},viewport={width:640,height:480};
  const api={element,path,models,
    resize(rect){if(disposed)return;const parent=container?.getBoundingClientRect?.()??{left:0,top:0};Object.assign(element.style,{left:`${rect.left-parent.left}px`,top:`${rect.top-parent.top}px`,width:`${rect.width}px`,height:`${rect.height}px`});
      if(rect.width>0&&rect.height>0){viewport={width:rect.width,height:rect.height};api.update(lastFrame,lastOptions);}},
    update(frame,options={}){if(disposed)return;lastFrame=frame;lastOptions=options;const{projection}=options,mask=frame?.mask; if(!mask){element.style.display='none';return;}
      const key=`${mask.model}/${mask.scale}/${projection?.focalX??320}/${projection?.focalY??300}/${viewport.width}/${viewport.height}`;
      if(key!==lastKey){path.setAttribute('d',nativeMaskTrianglePath(models[mask.model],mask.scale,projection,viewport));lastKey=key;}element.style.display='block';
    },
    dispose(){if(disposed)return;disposed=true;element.remove();path.removeAttribute('d');models.length=0;lastFrame=null;lastOptions={};},
  };
  return api;
}
