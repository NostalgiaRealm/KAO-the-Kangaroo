import { assetURL } from './assets.js';
import { nativeRescaleImage } from './native-rescale.js';

/** Original map artwork, native regions, counters and directional selection.
 * Direct pointer entry is a requested browser adaptation: the supplied Windows
 * map accepts arrows and Return, with no mouse hit testing. */
export class WorldMapView {
  constructor(root, metadata, { select, start, menu }) {
    this.root=root;this.metadata=metadata;this.canvas=root.querySelector('canvas');this.context=this.canvas.getContext('2d');
    this.images=new Map();this.pixels=new Map();this.glyphs=new Map();this.state=null;this.select=select;this.start=start;this.activating=false;
    const buttons=root.querySelector('.map-regions');
    this.buttons=metadata.levels.map(level=>{
      const b=document.createElement('button'),[x,y,w,h]=level.map.logicalRect;
      b.type='button';b.setAttribute('aria-label',level.scene.toUpperCase());b.style.cssText=`left:${x/6.4}%;top:${y/4.8}%;width:${w/6.4}%;height:${h/4.8}%`;
      b.onclick=()=>this.activate(level.index);buttons.append(b);return b;
    });
    root.querySelector('[data-map=menu]').onclick=menu;
  }
  async activate(index=this.state?.selected) {
    if(this.activating||!Number.isInteger(index)||!this.state?.unlocked[index])return false;
    this.activating=true;
    try {
      if(this.select(index)===false)return false;
      return (await this.start())!==false;
    } finally {this.activating=false;}
  }
  focusSelected() {
    const button=this.buttons[this.state?.selected];
    if(!button||button.disabled)return false;
    button.focus();return true;
  }
  async load(fonts) {
    this.fonts=fonts;
    const fetchImage=async url=>{const image=new Image();image.src=assetURL(url);await image.decode();return image;};
    for(const [key,url] of Object.entries(this.metadata.map.images)){
      // 004ad790 resizes each 768x576 picture to the screen with 004479d0.
      const pixels=nativeRescaleImage(await fetchImage(url)),canvas=document.createElement('canvas');canvas.width=640;canvas.height=480;canvas.getContext('2d').putImageData(pixels,0,0);
      this.images.set(key,canvas);this.pixels.set(key,pixels);
    }
    await Promise.all(['mul','slash',...'0123456789'].map(async key=>this.glyphs.set(key,await fetchImage(fonts[key].url))));
  }
  show(state) {
    this.state=state;
    for(const [index,button] of this.buttons.entries()) { button.disabled=!state.unlocked[index];button.setAttribute('aria-pressed',String(index===state.selected)); }
    this.root.querySelector('.map-description').textContent=`${state.sceneId.toUpperCase()}. Coins ${state.collected.coins} of ${state.required?.coins ?? 0}.`;
  }
  /** 4addf0 state2: (unlocked*alpha+selected*(255-alpha))/255, truncated per byte. */
  selection([x,y,w,h],alpha) {
    const unlocked=this.pixels.get('unlocked').data,selected=this.pixels.get('selected').data,out=new ImageData(w,h);
    for(let j=0;j<h;j++)for(let i=0;i<w;i++){
      const o=((y+j)*640+x+i)*4,p=(j*w+i)*4;
      for(let k=0;k<3;k++)out.data[p+k]=Math.trunc((unlocked[o+k]*alpha+selected[o+k]*(255-alpha))/255);
      out.data[p+3]=255;
    }
    return out;
  }
  text(text,x,y,center=false) {
    const c=this.context,scale=.6,chars=Array.from(text,letter=>letter==='*'?'mul':letter==='/'?'slash':letter);
    if(center)x-=Math.trunc(chars.reduce((sum,ch)=>sum+(this.fonts[ch]?.advance||0)*scale,0)/2);
    for(const key of chars) {
      const glyph=this.fonts[key],image=this.glyphs.get(key);if(!glyph||!image)continue;
      c.drawImage(image,glyph.left,0,glyph.advance+2,48,x,y,Math.trunc((glyph.advance+2)*scale),Math.trunc(48*scale));x=Math.trunc(x+glyph.advance*scale);
    }
  }
  draw(milliseconds) {
    if(!this.state||!this.images.size)return;
    const c=this.context,state=this.state;c.globalAlpha=1;c.drawImage(this.images.get('unlocked'),0,0);
    const region=(key,level)=>{const r=level.map.logicalRect;c.drawImage(this.images.get(key),...r,...r);};
    for(const level of this.metadata.levels)if(!state.unlocked[level.index])region('locked',level);
    // Exact triangle wave; original protected timer's millisecond units are inferred.
    let timer=Math.floor(milliseconds)&2047;if(timer>1023)timer=2048-timer;
    const rect=this.metadata.levels[state.selected].map.logicalRect;c.putImageData(this.selection(rect,(timer*255)>>10),rect[0],rect[1]);
    for(const [kind,point] of Object.entries(this.metadata.map.inventoryText))this.text(`*${state.inventory[kind]}`,...point);
    for(const [kind,point] of Object.entries(this.metadata.map.selectedText)){
      const total=state.required?.[kind]??0;this.text(total>=0?`${state.collected[kind]}/${total}`:`*${state.collected[kind]}`,...point,total>=0);
    }
  }
}
