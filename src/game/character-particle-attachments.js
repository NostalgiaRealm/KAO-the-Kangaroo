import {clonePlain} from './clone-plain.js';
import {nativeActorEmitterVertices} from './actor-anchors.js';
const f=Math.fround,vec=value=>String(value??'0,0,0').split(',').map(n=>f(Number(n)));
function color(value){const parts=String(value??0).split(',').map(Number);return parts.length===3?((parts[0]&255)<<16)|((parts[1]&255)<<8)|(parts[2]&255):Number(value)>>>0;}
/** Enemy configuration416/chr43cb50 attachments. Groups themselves are the
 * existing original17 trail kernel; this owns activation and pose sampling. */
export class NativeCharacterParticleAttachments {
  constructor(enemies,{spawn,update,remove,coordinateZ=enemies.coordinateZ??-1,vertices=nativeActorEmitterVertices,initialActive=true}={}){
    Object.assign(this,{enemies,spawn,updateDescriptor:update,remove,coordinateZ,vertices});this.records=new Map();
    for(const a of enemies.actors){const c=a.config;if(String(c['particle class']).toLowerCase()!=='class_swietlik')continue;
      const raw=c['particle anim'],animation=String(raw).toLowerCase()==='all'?-2:typeof raw==='number'?raw:a.model.motions.findIndex(m=>m.name.toLowerCase()===String(raw).toLowerCase());
      this.records.set(a.index,{actorIndex:a.index,animation,active:initialActive,pending:initialActive,handle:null,min:vec(c['emiter min']),max:vec(c['emiter max']),
        descriptor:{classId:17,name:`character-${a.name||a.index}`,position:[0,0,0],min:[0,0,0],max:[0,0,0],param1:c['emiter param1']||0,param2:c['emiter param2']||0,param3:c['emiter param3']||0,param4:c['emiter param4']||0,color:color(c['emiter color']),flags:0}});
    }
  }
  on(index){const r=this.records.get(index);if(r&&!r.active){r.active=true;r.pending=true;}}
  off(index){const r=this.records.get(index);if(!r?.active)return;if(r.pending){r.pending=false;r.active=false;return;}this.remove?.(r.handle,false);r.handle=null;r.active=false;}
  /**40c800 calls this after animation and alpha, outside its near-distance
   * branch. Frozen/zone-disabled records skip that whole source path. */
  afterActor(a){const r=this.records.get(a.index);if(!r)return;
    if((a.motion===r.animation||r.animation===-2)&&![5,6,255].includes(a.state)&&(a.flags&3)===3)this.on(a.index);else this.off(a.index);
  }
  update(tick){if(tick&3)return;
    for(const r of this.records.values())if(r.active){
      //PD154: the actor's other fields are read through, not copied.
      const a=this.enemies.actors[r.actorIndex],pose=Object.create(a);pose.motion=a.blendFrames?a.sourceMotion:a.motion;pose.frame=Math.trunc(a.blendFrames?a.sourceFrame:a.frame);
      //43cb50 samples only the first/source integer pose with416440; it
      // deliberately does not interpolate the two rendered poses.
      const v=this.vertices(pose,0,{coordinateZ:this.coordinateZ});if(!v)continue;
      const position=[0,1,2].map(k=>f(f(f(v[2][k]+v[1][k])+v[0][k])*f(1/3)));
      r.descriptor.position=position;r.descriptor.min=position.map((n,k)=>f(n+r.min[k]));r.descriptor.max=position.map((n,k)=>f(n+r.max[k]));
      if(r.pending){r.handle=this.spawn?.(clonePlain(r.descriptor));r.pending=false;}
      else this.updateDescriptor?.(r.handle,clonePlain(r.descriptor));
    }
  }
  capture(){return structuredClone([...this.records]);}
  restore(snapshot,{nativeWorld=false}={}){this.records=new Map(structuredClone(snapshot));if(nativeWorld)for(const r of this.records.values()){r.pending=r.active;r.handle=null;}}
  /**Full443340 reset runs43d1a0, then40e5f0 re-enables all configured
   * attachments before initial scripts. No group is created until43cb50. */
  resetNative({resetActors=true}={}){for(const r of this.records.values()){r.active=resetActors;r.pending=resetActors;r.handle=null;}}
}
