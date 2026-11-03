/** Startup-video convenience control. Timing is wall time, independent of the
 * native simulation and media playback position. Each skip group needs a new hold.
 * Tap mode (touch screens): the button stays hidden and one fresh press anywhere
 * on `surface` skips at once; that press's pointerup/click are swallowed so it
 * cannot also activate whatever appears underneath. */
export class MovieSkipControl {
  constructor({root,button,progress,target=window,document:doc=document,surface=doc,
    isTapMode=()=>false,canTap=()=>true,swallowMs=700,
    now=()=>performance.now(),requestFrame=fn=>requestAnimationFrame(fn),cancelFrame=id=>cancelAnimationFrame(id),duration=2000}) {
    Object.assign(this,{root,button,progress,doc,now,requestFrame,cancelFrame,duration,isTapMode,canTap,swallowMs});
    this.callback=null;this.hold=null;this.frame=null;this.keysDown=new Set();this.listeners=[];this.swallowUntil=-Infinity;
    const listen=(node,type,fn,capture=false)=>{node.addEventListener(type,fn,capture);this.listeners.push(()=>node.removeEventListener(type,fn,capture));};
    const consume=e=>{e.preventDefault();e.stopImmediatePropagation();};
    listen(surface,'pointerdown',e=>{
      if(!this.callback||doc.hidden||e.isPrimary===false||(e.button!=null&&e.button!==0))return;
      if(!this.isTapMode(e)||!this.canTap(e))return;
      consume(e);this.swallowUntil=this.now()+this.swallowMs;
      const callback=this.callback;this.end();callback();
    },true);
    for(const type of ['pointerup','click','contextmenu'])listen(surface,type,e=>{if(this.now()<this.swallowUntil){consume(e);if(type==='click')this.swallowUntil=-Infinity;}},true);
    listen(target,'keydown',e=>{
      const allowed=e.code==='KeyE'||(e.target===button&&['Enter','Space'].includes(e.code));
      if(!this.keysDown.has(e.code)&&(!this.callback||!allowed))return;
      consume(e);
      this.keysDown.add(e.code);
      // A fresh keydown also recovers a keyup delivered outside this window.
      if(this.callback&&allowed&&!e.repeat&&!doc.hidden)this.start(`key:${e.code}`);
    },true);
    listen(target,'keyup',e=>{
      if(!this.keysDown.delete(e.code))return;
      consume(e);if(this.hold?.source===`key:${e.code}`)this.cancel();
    },true);
    listen(button,'pointerdown',e=>{
      if(!this.callback||doc.hidden||e.button!==0||e.isPrimary===false)return;
      consume(e);if(this.hold)return;
      this.start(`pointer:${e.pointerId}`,e.pointerId);
      button.setPointerCapture(e.pointerId);
    });
    const release=e=>{if(this.hold?.pointerId===e.pointerId)this.cancel();};
    for(const type of ['pointerup','pointercancel','pointerleave','lostpointercapture'])listen(button,type,release);
    listen(button,'pointermove',e=>{
      if(this.hold?.pointerId!==e.pointerId)return;
      const r=button.getBoundingClientRect();
      // Pointer capture suppresses ordinary leave events on touch devices.
      if(!(e.buttons&1)||e.clientX<r.left||e.clientX>r.right||e.clientY<r.top||e.clientY>r.bottom)this.cancel();
    });
    listen(button,'click',consume); // A tap never bypasses the hold duration.
    listen(button,'contextmenu',consume);
    listen(button,'blur',()=>this.cancel());
    for(const type of ['blur','orientationchange'])listen(target,type,()=>this.cancel());
    listen(doc,'visibilitychange',()=>{if(doc.hidden)this.cancel();});
    this.end();
  }
  begin(callback) {
    this.end();this.callback=callback;this.root.hidden=!!this.isTapMode();
  }
  start(source,pointerId) {
    if(!this.callback||this.hold)return;
    const hold=this.hold={source,pointerId,start:this.now()};this.button.classList.add('held');
    this.frame=this.requestFrame(()=>this.advance(hold));
  }
  advance(hold) {
    if(hold!==this.hold)return;
    this.frame=null;
    if(!this.hold||!this.callback)return;
    if(this.doc.hidden){this.cancel();return;}
    const elapsed=Math.max(0,this.now()-this.hold.start);
    this.render(Math.min(this.duration,elapsed));
    if(elapsed>=this.duration){const callback=this.callback;this.end();callback();}
    else this.frame=this.requestFrame(()=>this.advance(hold));
  }
  cancel() {
    const pointerId=this.hold?.pointerId;this.hold=null;
    if(this.frame!==null)this.cancelFrame(this.frame);this.frame=null;
    this.render(0);this.button.classList.remove('held');
    if(pointerId!==undefined&&this.button.hasPointerCapture(pointerId))this.button.releasePointerCapture(pointerId);
  }
  /** Held milliseconds; PD160 draws them as the ring's filled share. */
  render(held) {
    const progress=this.progress;progress.value=held;
    if(progress.style)progress.style.strokeDashoffset=String(100*(1-held/this.duration));
    progress.closest?.('[role=progressbar]')?.setAttribute('aria-valuenow',String(Math.round(100*held/this.duration)));
  }
  end() {
    this.callback=null;this.cancel();this.root.hidden=true;
    // Keep physical keys blocked through a movie boundary until keyup.
  }
  dispose() {this.end();for(const remove of this.listeners)remove();}
}
