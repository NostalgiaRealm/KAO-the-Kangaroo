/** Autoplay is a browser permission boundary, not an extra game screen. Each
 * instance owns one movie; stale play promises must never touch its successor. */
export class StartupVideoPlayback {
  constructor(element,{isCurrent=()=>true,canPlay=()=>true,onMuted=()=>{}}={}) {
    this.element=element;this.isCurrent=isCurrent;this.canPlay=canPlay;this.onMuted=onMuted;
    this.generation=0;this.disposed=false;
  }
  current(generation){return !this.disposed&&generation===this.generation&&this.isCurrent();}
  async play(){
    const generation=++this.generation;
    if(!this.current(generation)||!this.canPlay()||this.element.ended)return 'cancelled';
    const attempt=async muted=>{
      this.element.muted=muted;this.onMuted(muted);
      await this.element.play();
      if(!this.current(generation))return 'cancelled';
      if(!this.canPlay()){this.element.pause();return 'cancelled';}
      return 'playing';
    };
    try{return await attempt(false);}
    catch(error){
      if(!this.current(generation)||!this.canPlay())return 'cancelled';
      if(error.name!=='NotAllowedError')throw error;
      try{return await attempt(true);}
      catch(fallbackError){
        if(!this.current(generation)||!this.canPlay())return 'cancelled';
        if(fallbackError.name==='NotAllowedError')return 'blocked';
        throw fallbackError;
      }
    }
  }
  unlock(){return this.play();}
  pause(){this.generation++;if(!this.disposed&&this.isCurrent())this.element.pause();}
  dispose(){this.generation++;this.disposed=true;}
}

/** Register before capture listeners which consume skip keys. Both attempts
 * start inside the trusted event: awaiting WebAudio first loses activation. */
export function installStartupAudioUnlock({target,document,unlockAudio,getVideo=()=>null,onError=()=>{}}){
  const attempt=action=>{try{Promise.resolve(action()).catch(onError);}catch(error){onError(error);}};
  const unlock=event=>{
    if(!event.isTrusted||document.hidden||(event.type==='keydown'&&event.repeat))return;
    attempt(unlockAudio);attempt(()=>getVideo()?.unlock());
  };
  const types=['pointerdown','pointerup','keydown'];
  for(const type of types)target.addEventListener(type,unlock,true);
  return()=>{for(const type of types)target.removeEventListener(type,unlock,true);};
}
