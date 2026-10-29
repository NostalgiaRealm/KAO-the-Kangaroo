import {setNativeParticleRenderOrder} from './particle-render-order.js';
import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import * as THREE from 'three';
import {applyNativeColorModulation} from './model-lighting.js';
export const WEATHER_TEXTURES={1:'/assets/images/particle/snow.bmp.png',9:'/assets/images/particle/smoke.bmp.png',100:'/assets/images/particle/okr2.bmp.png'};
const corners=[[-.5,.5,0,0],[.5,.5,1,0],[.5,-.5,1,1],[-.5,-.5,0,1]],triangles=[0,1,2,0,2,3];
/** Native4973e0 billboards: rotations Z,X,Y; bits4/8 select inverse-camera
 * pitch/yaw, with authored rotations otherwise. One draw per source group. */
export async function createWeatherVisuals(scene,{signal,textures=WEATHER_TEXTURES}={}) {
 const maps=Object.fromEntries(await Promise.all(Object.entries(textures).map(async([key,url])=>[key,await scene.texture(url)])));signal?.throwIfAborted();
 const entries=new Map(),cameraAngles=new THREE.Euler(0,0,0,'YXZ'),rotation=new THREE.Euler(0,0,0,'YXZ'),matrix=new THREE.Matrix4(),vertex=new THREE.Vector3();
 function remove(key){const e=entries.get(key);e.mesh.removeFromParent();e.geometry.dispose();e.material.dispose();if(e.lines){e.lines.removeFromParent();e.lineGeometry.dispose();e.lineMaterial.dispose();}entries.delete(key);}
 return {entries,
  update(manager){const seen=new Set();cameraAngles.setFromQuaternion(scene.camera.quaternion,'YXZ');
   for(const group of manager?.groups.values()||[]){seen.add(group.id);let e=entries.get(group.id);
    if(!e){const geometry=new THREE.BufferGeometry(),count=group.capacity*6;
     geometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(count*3),3));geometry.setAttribute('uv',new THREE.BufferAttribute(new Float32Array(count*2),2));geometry.setAttribute('color',new THREE.BufferAttribute(new Float32Array(count*4),4));
     const material=applyNativeColorModulation(new THREE.MeshBasicMaterial({map:maps[group.record.classId]||null,vertexColors:true,transparent:true,depthWrite:false,depthTest:true,side:THREE.DoubleSide,
      blending:THREE.CustomBlending,blendSrc:THREE.OneFactor,blendDst:THREE.OneFactor,blendEquation:THREE.AddEquation,fog:false,toneMapped:false}));material.forceSinglePass=true;
     const mesh=new THREE.Mesh(geometry,material);mesh.name=`original-weather-${group.record.name}`;mesh.frustumCulled=false;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);entries.set(group.id,e={mesh,geometry,material});
     if(group.record.classId===0||group.kind==='rainSplash'){const lineGeometry=new THREE.BufferGeometry();lineGeometry.setAttribute('position',new THREE.BufferAttribute(new Float32Array(group.capacity*6),3));lineGeometry.setAttribute('color',new THREE.BufferAttribute(new Float32Array(group.capacity*8),4));
      const lineMaterial=applyNativeColorModulation(new THREE.LineBasicMaterial({vertexColors:true,transparent:true,depthWrite:false,depthTest:true,blending:THREE.CustomBlending,blendSrc:THREE.SrcAlphaFactor,blendDst:THREE.OneMinusSrcAlphaFactor,blendEquation:THREE.AddEquation,fog:true,toneMapped:false}));
      const lines=new THREE.LineSegments(lineGeometry,lineMaterial);lines.name=`original-rain-lines-${group.id}`;lines.frustumCulled=false;lines.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(lines);Object.assign(e,{lines,lineGeometry,lineMaterial});}
    }
    if(group.renderSlot!==undefined){setNativeParticleRenderOrder(e.mesh,group.renderSlot,'billboard',group.renderDescriptorOffset??0);if(e.lines)setNativeParticleRenderOrder(e.lines,group.renderSlot,'line');}
    e.mesh.visible=group.renderVisible!==false;if(e.lines)e.lines.visible=e.mesh.visible;
    if(!e.mesh.visible)continue;
    const positions=e.geometry.getAttribute('position'),uv=e.geometry.getAttribute('uv'),colors=e.geometry.getAttribute('color');let n=0,lineCount=0;
    for(const p of group.particles){if(!p.drawn)continue;
     if(group.record.classId===0||p.kind==='line'){for(let end=0;end<2;end++){const rgba=p.lineColors[end];e.lineGeometry.getAttribute('position').setXYZ(lineCount,p.line[end*3],p.line[end*3+1],p.line[end*3+2]*manager.coordinateZ);e.lineGeometry.getAttribute('color').setXYZW(lineCount,(rgba>>>16&255)/255,(rgba>>>8&255)/255,(rgba&255)/255,(rgba>>>24)/255);lineCount++;}continue;}
     const angles=p.rotation.map(a=>(a&~7)*Math.PI/32768),sign=manager.coordinateZ;
     rotation.set((p.drawFlags&4)?cameraAngles.x:angles[0]*sign,(p.drawFlags&8)?cameraAngles.y:angles[1]*sign,(p.drawFlags&16)?cameraAngles.z:angles[2],'YXZ');matrix.makeRotationFromEuler(rotation);
     const rgba=[(p.rgba>>>16&255)/255,(p.rgba>>>8&255)/255,(p.rgba&255)/255,(p.rgba>>>24)/255];
     for(const index of triangles){const c=corners[index];vertex.set(c[0]*p.size,c[1]*p.size,0).applyMatrix4(matrix);positions.setXYZ(n,vertex.x+p.drawPosition[0],vertex.y+p.drawPosition[1],vertex.z+p.drawPosition[2]*sign);uv.setXY(n,c[2],1-c[3]);colors.setXYZW(n,...rgba);n++;}
    }
    if(e.lines){e.lineGeometry.setDrawRange(0,lineCount);e.lineGeometry.getAttribute('position').needsUpdate=true;e.lineGeometry.getAttribute('color').needsUpdate=true;}
    e.geometry.setDrawRange(0,n);positions.needsUpdate=true;uv.needsUpdate=true;colors.needsUpdate=true;
   }
   for(const key of entries.keys())if(!seen.has(key))remove(key);
  },dispose(){for(const key of entries.keys())remove(key);},
 };
}
