import { Mesh,Vector3 } from 'three';

const f=Math.fround,sine=new Float32Array(10240);
for(let i=0;i<8192;i++)sine[i]=Math.sin(i*.0007669904152862728);
for(const [i,n] of [[0,0],[2048,1],[4096,0],[6144,-1]])sine[i]=n;
sine.set(sine.subarray(0,2048),8192);
const sin=angle=>sine[(angle&65535)>>>3],cos=angle=>sine[((angle&65535)>>>3)+2048];

/** 004a8e20, in native Y-up axes. Keep its unusual first rotation's use
 * of sin(Y) in the Y term: the original instructions do this as well. */
export function nativeExplodedTriangle(vertices,index,bounds,elapsed,{speed=.3,spread=1,gravity=.2,rate=1}={}) {
  const time=Math.trunc(f(elapsed*f(rate))),t=f(time),tt=f(Math.imul(time,time));
  const ax=Math.trunc(f(f(sin(index*1000+20000)*t)*f(65.536)));
  const ay=Math.trunc(f(f(sin(index*2000+40000)*t)*f(131.072)));
  const az=Math.trunc(f(f(sin(index*3000+60000)*t)*f(196.608)));
  const sx=sin(ax),cx=cos(ax),sy=sin(ay),cy=cos(ay),sz=sin(az),cz=cos(az);
  const center=[0,1,2].map(axis=>f(f(f(vertices[2][axis]+vertices[1][axis])+vertices[0][axis])*f(1/3)));
  let direction=[f(center[0]-f(f(bounds.min[0]+bounds.max[0])*.5)),f(center[1]-f(bounds.min[1]-100)),f(center[2]-f(f(bounds.min[2]+bounds.max[2])*.5))];
  const lengthSquared=f(f(f(direction[2]*direction[2])+f(direction[1]*direction[1]))+f(direction[0]*direction[0]));
  if(lengthSquared>0){const reciprocal=f(1/f(Math.sqrt(lengthSquared)));direction=direction.map(n=>f(n*reciprocal));}
  // Gameplay x87 precision is24 bits even for values retained in registers.
  direction=direction.map(n=>f(n*10));
  return vertices.map(vertex=>{
    const x=f(vertex[0]-center[0]),y=f(vertex[1]-center[1]),z=f(vertex[2]-center[2]);
    const firstY=f(f(y*cx)-f(z*sy)),firstZ=f(f(y*sx)+f(z*cy)),secondX=f(f(firstZ*sy)+f(x*cy));
    const rotatedX=f(f(f(secondX*cz)-f(firstY*sz))+center[0]),rotatedY=f(f(f(firstY*cz)+f(secondX*sz))+center[1]);
    return [f(f(f(t*f(speed))*direction[0])+rotatedX),f(f(f(f(direction[1]*t)-f(f(tt*f(gravity))*.5))*f(spread))+rotatedY),f(f(f(t*f(speed))*direction[2])+f(f(f(firstZ*cy)-f(x*sy))+center[2]))];
  });
}

/** Per-command fan/strip triangles are regrouped opaque-before-alpha by
 * original455f30. This map keeps original flight angles on proxy triangles. */
export function nativeProxyExplosionOrder(data) {
  let triangle=0;const groups=[[],[],[],[]];
  for(const command of data.commands||[]) {
    const group=(command.alpha===255?0:2)+(command.doubleSided?1:0);
    for(let i=0;i<command.vertices.length-2;i++)groups[group].push(triangle++);
  }
  const order=[];groups.flat().forEach((source,index)=>order[source]=index);return order;
}

/** Render clones leave animated source geometry and collision untouched.
 * beforeRender/afterRender temporarily substitute the original object mesh. */
export class NativeObjectExplosionVisuals {
  constructor(scene){this.scene=scene;this.records=new Map();this.hidden=[];this.point=new Vector3();}
  register(mesh,descriptor,{triangleOrder}={}) {
    let record=this.records.get(descriptor.id);if(!record){record={descriptor,parts:[],count:0};this.records.set(descriptor.id,record);}
    const part={mesh,start:record.count,triangleOrder};record.parts.push(part);record.count+=mesh.geometry.index.count/3;return part;
  }
  beforeRender(tick) {
    for(const [id,record] of this.records) {
      //A clone is drawn only when this frame actually substitutes its source.
      //Hidden sources/missing bounds must not retain a prior exploded draw.
      for(const part of record.parts)if(part.clone)part.clone.visible=false;
      const state=this.scene.objectStates.get(id);
      if(!state||state.activatedTick<0||!this.scene.objectStates.isVisible(state)||
        (state.kind!=='proxy'&&!(state.nativeFlags&0x8600))) {
        continue;
      }
      const bounds=this.scene.objectBounds(state);if(!bounds)continue;
      const nativeBounds={min:[bounds.min[0],bounds.min[1],-bounds.max[2]],max:[bounds.max[0],bounds.max[1],-bounds.min[2]]};
      for(const part of record.parts) {
        const {mesh}=part;if(!mesh.visible)continue;
        if(!part.clone) {
          part.clone=new Mesh(mesh.geometry.toNonIndexed(),mesh.material);part.clone.frustumCulled=false;
          this.scene.cloneModelDraw?.(mesh,part.clone);
          if(mesh.userData.nativeWorldOwner)part.clone.userData.nativeWorldOwner={...mesh.userData.nativeWorldOwner,exploded:true};
          this.scene.reflections?.registerExplodedProxy?.(mesh,part.clone);
          part.clone.name=`${mesh.name}:original-explosion`;this.scene.scene.add(part.clone);
        }
        mesh.updateWorldMatrix(true,false);part.clone.material=mesh.material;part.clone.visible=true;
        const source=mesh.geometry.getAttribute('position'),destination=part.clone.geometry.getAttribute('position'),indices=mesh.geometry.index;
        const sourceColor=mesh.geometry.getAttribute('color'),destinationColor=part.clone.geometry.getAttribute('color');
        const sourceUV=mesh.geometry.getAttribute('uv'),destinationUV=part.clone.geometry.getAttribute('uv');
        for(let i=0;i<indices.count;i+=3) {
          const vertices=[];
          for(let k=0;k<3;k++){this.point.fromBufferAttribute(source,indices.getX(i+k)).applyMatrix4(mesh.matrixWorld);vertices.push([f(this.point.x),f(this.point.y),f(-this.point.z)]);}
          const result=nativeExplodedTriangle(vertices,part.triangleOrder?.[i/3]??part.start+i/3,nativeBounds,tick-state.activatedTick,state.explosion);
          for(let k=0;k<3;k++){destination.setXYZ(i+k,result[k][0],result[k][1],-result[k][2]);
            if(sourceUV&&destinationUV){const n=indices.getX(i+k);destinationUV.setXY(i+k,sourceUV.getX(n),sourceUV.getY(n));}
            if(sourceColor&&destinationColor){const n=indices.getX(i+k);destinationColor.setXYZ(i+k,sourceColor.getX(n),sourceColor.getY(n),sourceColor.getZ(n));}}
        }
        destination.needsUpdate=true;if(destinationColor)destinationColor.needsUpdate=true;if(destinationUV)destinationUV.needsUpdate=true;
        this.hidden.push(mesh);mesh.visible=false;
      }
    }
  }
  afterRender(){for(const mesh of this.hidden)mesh.visible=true;this.hidden.length=0;}
  dispose(){this.afterRender();for(const record of this.records.values())for(const part of record.parts)if(part.clone){this.scene.removeModelDraw?.(part.clone);part.clone.removeFromParent();part.clone.geometry.dispose();}this.records.clear();}
}
