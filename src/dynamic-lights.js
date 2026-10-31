import { Box3,BufferAttribute,Matrix4,Vector3 } from 'three';
import {nativeParticlePlanes,adaptedParticlePlanes} from './particle-visibility.js';

const f=Math.fround,clamp=value=>Math.max(0,Math.min(255,value));
const point=value=>Array.isArray(value)?{x:value[0],y:value[1],z:value[2]}:value;

/** 00499be0 adds a truncated integer contribution to each baked color byte.
 * Attenuation uses distance/radius, with no face normal or shadow term. */
export function nativePointLightColor(base,position,lights,output=[]) {
  output[0]=base[0];output[1]=base[1];output[2]=base[2];
  for(const light of lights) {
    const radius=f(light.radius);if(!Number.isFinite(radius)||radius<=0)continue;
    const p=point(light.position),dx=f(position.x-p.x),dy=f(position.y-p.y),dz=f(position.z-p.z);
    //499cac uses gameplay PC24 at each arithmetic instruction, Z/X then Y.
    const squared=f(f(f(dz*dz)+f(dx*dx))+f(dy*dy));if(squared>f(radius*radius))continue;
    const distance=f(Math.sqrt(squared)),remaining=f(radius-distance);
    for(let channel=0;channel<3;channel++)output[channel]=clamp(output[channel]+Math.trunc(f(f(remaining*f(light.color[channel]))/radius)));
  }
  return output;
}

/** 0047dcc0 places mode0 light midway along the beam, other modes at its
 * target, before mode1 changes that target to follow the player. The field
 * named lightIntensity in the simulation is the native LIGHT radius. */
export function nativeElectricityLights(beams) {
  const lights=[];
  for(const b of beams) {
    if(!b.active||!b.light||!Number.isFinite(b.lightIntensity)||b.lightIntensity<=0)continue;
    const a=b.renderOrigin||b.origin,target=b.renderTarget||b.target;
    const position=b.mode===0?{x:f((a.x+target.x)*.5),y:f((a.y+target.y)*.5),z:f((a.z+target.z)*.5)}:{...target};
    lights.push({position,radius:f(b.lightIntensity),color:[(b.color>>>16)&255,(b.color>>>8)&255,b.color&255]});
  }
  return lights;
}

/**004a5800 tests a light sphere, with different PC24 operation order from
 * renderer-group AABBs. Inputs use native XYZ unless coordinateZ=-1 adapts
 * a prepared scene light. Near, far and all side boundaries are strict. */
export function nativeLightSphereVisible(position,radius,view,{farClip=32767,planes=nativeParticlePlanes(),coordinateZ=1}={}) {
  const p=point(position),xyz=[f(p.x),f(p.y),f(p.z*coordinateZ)],camera=[];radius=f(radius);
  for(let j=0;j<3;j++)camera.push(f(f(f(f(xyz[2]*view[8+j])+f(xyz[1]*view[4+j]))+f(xyz[0]*view[j]))+view[12+j]));
  if(camera[2]<=f(16-radius)||f(farClip+radius)<=camera[2])return false;
  for(let i=0;i<4;i++){
    const plane=planes[i],x=f(plane[0]*camera[0]),y=f(plane[1]*camera[1]),z=f(plane[2]*camera[2]);
    const distance=f((i===0?f(f(y+z)+x):f(f(y+x)+z))+plane[3]);
    if(distance>=radius)return false;
  }return true;
}
/** Responsive viewport adaptation keeps sphere distances normalized. The
 * native4:3 planes pass through unchanged, including their float32 bits. */
export function adaptedLightPlanes(planes,aspect=4/3){
  const adapted=adaptedParticlePlanes(planes,aspect);if(aspect===4/3)return adapted;
  return adapted.map(p=>{const length=Math.hypot(p[0],p[1],p[2]);return p.map(v=>f(v/length));});
}

/** Source00499720 restores baked colors each render, then applies dynamic
 * lights only to world objects (including animated proxies). Hero/enemy and
 * cinematic actors have a separate renderer and must not be registered. */
export class NativeDynamicLights {
  constructor(){this.records=[];this.scratch=[];this.position=new Vector3();}
  register(mesh,{flags=0}={}) {
    if(flags&0x80)return null;
    const position=mesh.geometry.getAttribute('position');if(!position)return null;
    let color=mesh.geometry.getAttribute('color');
    if(!color){const data=new Float32Array(position.count*3);data.fill(1);color=new BufferAttribute(data,3);mesh.geometry.setAttribute('color',color);}
    for(const material of Array.isArray(mesh.material)?mesh.material:[mesh.material])if(!material.vertexColors){material.vertexColors=true;material.needsUpdate=true;}
    const base=new Uint8Array(color.count*3);
    for(let i=0;i<color.count;i++)for(let j=0;j<3;j++)base[i*3+j]=Math.round(color.array[i*color.itemSize+j]*255);
    const record={mesh,base,color,dirty:false,version:-1,matrix:new Matrix4(),world:new Float32Array(position.count*3),bounds:new Box3()};
    this.records.push(record);return record;
  }
  update(lights,{view,...visibility}={}) {
    lights=[...lights].filter(l=>Number.isFinite(l.radius)&&l.radius>0&&(!view||nativeLightSphereVisible(l.position,l.radius,view,visibility)));
    for(const record of this.records) {
      const {mesh,base,color}=record;if(!mesh.visible||mesh.userData.nativeCulled)continue;
      if(!lights.length&&!record.dirty)continue;
      //PD133: no light reaches anything this proxy can pose; it adds nothing and reads nothing.
      if(record.reach&&!record.dirty){
       let reached=false;const {min,max}=record.reach;
       for(let i=0;i<lights.length&&!reached;i++){const light=lights[i],p=point(light.position),r=light.radius;reached=min.x<p.x+r&&p.x-r<max.x&&min.y<p.y+r&&p.y-r<max.y&&min.z<p.z+r&&p.z-r<max.z;}
       if(!reached)continue;
      }
      record.beforeRead?.();
      mesh.updateWorldMatrix(true,false);
      const positions=mesh.geometry.getAttribute('position');
      if(record.version!==positions.version||!record.matrix.equals(mesh.matrixWorld)) {
        const e=mesh.matrixWorld.elements;record.bounds.makeEmpty();
        for(let i=0;i<positions.count;i++) {
          this.position.fromBufferAttribute(positions,i);
          const {x,y,z}=this.position;
          this.position.set(f(e[0]*x+e[4]*y+e[8]*z+e[12]),f(e[1]*x+e[5]*y+e[9]*z+e[13]),f(e[2]*x+e[6]*y+e[10]*z+e[14]));
          this.position.toArray(record.world,i*3);record.bounds.expandByPoint(this.position);
        }
        record.version=positions.version;record.matrix.copy(mesh.matrixWorld);
      }
      const local=lights.filter(light=>{const p=point(light.position),r=light.radius,b=record.bounds;
        return b.min.x<f(p.x+r)&&f(p.x-r)<b.max.x&&b.min.y<f(p.y+r)&&f(p.y-r)<b.max.y&&b.min.z<f(p.z+r)&&f(p.z-r)<b.max.z;});
      if(!local.length&&!record.dirty)continue;
      for(let i=0;i<color.count;i++) {
        this.position.fromArray(record.world,i*3);
        nativePointLightColor(base.subarray(i*3,i*3+3),this.position,local,this.scratch);
        for(let j=0;j<3;j++)color.array[i*color.itemSize+j]=this.scratch[j]/255;
      }
      color.needsUpdate=true;record.dirty=local.length>0;
    }
  }
  dispose(){this.records.length=0;}
}
