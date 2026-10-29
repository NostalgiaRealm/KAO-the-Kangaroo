import {NATIVE_RENDER_LAYERS} from './render-passes.js';
import {setNativeParticleRenderOrder,applyNativeParticleRenderState} from './particle-render-order.js';
import { nativeCorkPose } from './game/projectiles.js';
const TAU=2*Math.PI;
/** Original attachment models and transforms; model key0 is held for the cloud.
 * Controllers supply source emitter-triangle anchors and native phase alpha. */
export async function createBossVisuals(scene,{signal}={}){
  const types=new Set(scene.enemies.actors.map(a=>a.specialType)),objects=new Map();
  for(const [type,path] of [[3,'charact/chmurka/output.bin'],[7,'charact/boss5/korek/output.bin']])if(types.has(type)){
    const object=await scene.model(path,signal);object.mesh.visible=false;if(type===3)scene.worldOwner?.(object.mesh,{kind:'character',sourceIndex:scene.data?.enemies?.length??scene.enemies.actors.length});if(type===7){object.mesh.layers.set(NATIVE_RENDER_LAYERS.particles);applyNativeParticleRenderState(object.mesh.material,{primitive:'model',blend:0});}scene.scene.add(object.mesh);scene.lightModel(object);object.animation.interpolated(0);objects.set(type,object);
  }
  const corks=new Map(),lights=[];
  let cloudVisible=false,cloudAlpha=255;
  function renderCloud(){const mesh=objects.get(3)?.mesh;if(!mesh)return;
    const alpha=scene.characterDistanceFade?.alpha('boss-cloud',cloudAlpha)??cloudAlpha;
    mesh.visible=cloudVisible&&alpha>0;mesh.material.opacity=alpha/255;
    const transparent=alpha<255;if(mesh.material.transparent!==transparent){mesh.material.transparent=transparent;mesh.material.needsUpdate=true;}
  }
  function removeCork(mesh){scene.removeModelDraw?.(mesh);mesh.removeFromParent();mesh.material.dispose();mesh.geometry.dispose();scene.resources.delete(mesh.material);scene.resources.delete(mesh.geometry);const index=scene.lighting.findIndex(l=>l.mesh===mesh);if(index>=0){scene.lighting[index].light.dispose();scene.lighting.splice(index,1);}}
  const pose=(mesh,p)=>{mesh.position.set(p.position.x,p.position.y,p.position.z);mesh.scale.setScalar(p.scale);mesh.rotation.set(p.rotation.x,p.rotation.y,p.rotation.z,p.rotation.order);};
  return {
    lights,
    consume(events){for(const event of events){const actor=event.actor;
      if(event.type==='boss-cloud'){const object=objects.get(3);if(!object)continue;const mesh=object.mesh;
        cloudVisible=event.visible&&!!event.anchor;cloudAlpha=event.alpha;
        if(!cloudVisible){renderCloud();continue;}
        mesh.position.set(actor.position.x,event.anchor.y+event.anchorYOffset,actor.position.z);mesh.scale.setScalar(actor.scale);
        mesh.rotation.set(-(actor.pitchIndex||0)*TAU/8192,actor.rotationY,(actor.rollIndex||0)*TAU/8192,'ZYX');
        renderCloud();
      }
      if(event.type==='boss-cork'){const mesh=objects.get(7)?.mesh;if(!mesh)continue;if(event.renderSlot>=0)setNativeParticleRenderOrder(mesh,event.renderSlot,'model');mesh.visible=event.visible&&!!event.anchors;if(mesh.visible)pose(mesh,nativeCorkPose(...event.anchors,event.scale,-1));}
    }},
    stepCharacterFade(view){const mesh=objects.get(3)?.mesh;if(mesh){scene.characterDistanceFade?.step('boss-cloud',mesh.position,view);renderCloud();}},
    // Class26 owns its mesh, procedural clock and light through the shared
    // particle pool. This attachment adapter retains no parallel shield.
    updateNativeTicks(){},
    updateProjectiles(items){const source=objects.get(7),seen=new Set();if(!source)return;
      for(const item of items){seen.add(item.id);let mesh=corks.get(item.id);if(!mesh){mesh=source.mesh.clone();mesh.geometry=scene.own(source.mesh.geometry.clone());mesh.material=scene.own(source.mesh.material.clone());scene.cloneModelDraw?.(source.mesh,mesh);mesh.material.opacity=1;applyNativeParticleRenderState(mesh.material,{primitive:'model',blend:0});mesh.visible=true;mesh.layers.set(NATIVE_RENDER_LAYERS.particles);scene.scene.add(mesh);scene.lightModel({...source,mesh});corks.set(item.id,mesh);}if(item.renderSlot!==undefined)setNativeParticleRenderOrder(mesh,item.renderSlot,'model');mesh.visible=item.renderVisible!==false;pose(mesh,item.pose);}
      for(const [id,mesh] of corks)if(!seen.has(id)){removeCork(mesh);corks.delete(id);}
    },
    dispose(){for(const mesh of corks.values())removeCork(mesh);corks.clear();for(const object of objects.values())object.mesh.removeFromParent();},
  };
}
