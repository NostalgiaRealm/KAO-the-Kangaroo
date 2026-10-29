/**45c740 prepares the complete film before playback.45c630 selects the next
 * cached shot; it does not perform another asynchronous scene load. Resource
 * ownership is transferred to the caller with take(), so leaving a film can
 * dispose unused shots without disposing its currently displayed scene. */
export class PreparedFilmCollection {
  constructor({createScene,prepareScene=async()=>{}}) {
    this.createScene=createScene;this.prepareScene=prepareScene;
    this.scenes=[];this.controller=new AbortController();this.ready=false;this.disposed=false;
  }
  async load(shots,{signal,difficulty=2}={}) {
    if(this.loading||this.ready||this.disposed)throw new Error('Film collection cannot be loaded twice');
    this.loading=true;
    const abort=()=>this.controller.abort(signal.reason);
    if(signal?.aborted)abort();else signal?.addEventListener('abort',abort,{once:true});
    const localSignal=this.controller.signal;
    try {
      if(!shots.length)throw new Error('Film collection has no shots');
      let filmConfig;
      //Sequential scene preparation bounds temporary parsing/upload pressure.
      //No prepared scene is activated, including shot zero, until all succeed.
      for(const shot of shots){
        localSignal.throwIfAborted();
        const scene=this.createScene();this.scenes.push(scene);
        try{
          await scene.load(shot.scene,localSignal,{difficulty,deferActivation:true,filmConfig});
          localSignal.throwIfAborted();
          filmConfig??={...scene.props};
          await this.prepareScene(scene,shot,localSignal);
          localSignal.throwIfAborted();
        }catch(error){
          //Texture decoding cannot always be interrupted. dispose() may have
          //already released this scene while load was awaiting it; release any
          //resources created after that first cleanup once loading has settled.
          scene.dispose();this.scenes=this.scenes.filter(item=>item!==scene);
          throw error;
        }
      }
      localSignal.throwIfAborted();this.ready=true;return this;
    }catch(error){this.dispose();throw error;}
    finally{signal?.removeEventListener('abort',abort);this.loading=false;}
  }
  take(index) {
    if(!this.ready||this.disposed)throw new Error('Film collection is not ready');
    const scene=this.scenes[index];
    if(!scene)throw new Error(`Film shot ${index} is unavailable`);
    this.scenes[index]=null;return scene;
  }
  dispose() {
    if(this.disposed)return;
    this.disposed=true;this.controller.abort();
    for(const scene of this.scenes)scene?.dispose();
    this.scenes.length=0;
  }
}
