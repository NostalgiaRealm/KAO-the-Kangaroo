import {nativeRescaleImage} from './native-rescale.js';
import {assetURL} from './assets.js';
import {layoutCreditsPage} from './credits.js';

// The original 453dd0 fades use byte alpha and the measured 125 Hz timer.
export function splashOpacity(tick, timing) {
  const {fadeInTicks: enter, holdTicks: hold, fadeOutTicks: leave} = timing;
  if (tick < enter) return Math.floor(Math.max(0,tick)*255/enter)/255;
  if (tick < enter+hold) return 1;
  return (255-Math.min(255,Math.floor((tick-enter-hold)*255/leave)))/255;
}

export function loadingImage(id, manifest, metadata) {
  const path=id.startsWith('bonus.') ? metadata.loading.bonusImage : `images/world/${id}/loading.bmp.png`;
  return manifest.records.some(r=>r.outputs.includes(path)) ? path : null;
}

/** Native cropped glyphs, spacing and tint, at logical 640x480 coordinates. */
export function glyphKey(letter) {
  return ({'°':'deg', '.':'stop', ',':'coma', '-':'minus', '/':'slash', '*':'mul', '?':'question', "'":'apostrof'})[letter] ?? letter.toLowerCase();
}

export class OriginalFont {
  constructor(fonts) { this.fonts=fonts; this.images=new Map(); this.tinted=new Map(); }
  async load() {
    await Promise.all(Object.keys(this.fonts).map(async key=>{
      const image=new Image(); image.src=assetURL(this.fonts[key].url);
      await image.decode(); this.images.set(key,image);
    }));
  }
  width(text,scale) {
    return [...text].reduce((x,letter)=>Math.trunc(x+(letter===' '?14:this.fonts[glyphKey(letter)]?.advance??14)*scale),0);
  }
  glyph(key,color) {
    const id=`${key}:${color.join(',')}`;
    if(this.tinted.has(id))return this.tinted.get(id);
    const image=this.images.get(key); if(!image)return null;
    const canvas=document.createElement('canvas');canvas.width=canvas.height=48;
    const c=canvas.getContext('2d');c.drawImage(image,0,0);
    const pixels=c.getImageData(0,0,48,48);
    for(let i=0;i<pixels.data.length;i+=4)for(let ch=0;ch<3;ch++)pixels.data[i+ch]=Math.round(pixels.data[i+ch]*color[ch]/255);
    c.putImageData(pixels,0,0);this.tinted.set(id,canvas);return canvas;
  }
  draw(c,text,x,y,scale,color=[255,255,255],align='left') {
    const width=this.width(text,scale);
    x-=align==='right'?width:align==='center'?Math.trunc(width/2):0;
    for(const letter of text){
      const key=glyphKey(letter),info=this.fonts[key],image=letter===' '?null:this.glyph(key,color);
      if(info&&image)c.drawImage(image,info.left,0,info.advance+2,48,x,y,Math.trunc((info.advance+2)*scale),Math.trunc(48*scale));
      x=Math.trunc(x+(letter===' '?14:info?.advance??14)*scale);
    }
  }
}

/** Keep real accessible buttons for keyboard, gamepad and pointer navigation;
 * draw their labels using the same native layout as the credits menu arrays. */
export class OriginalMenu {
  constructor(root,buttons,rows,font,metadata) {
    this.root=root;this.buttons=buttons;this.rows=rows;this.font=font;this.metadata=metadata;
    this.canvas=document.createElement('canvas');this.canvas.width=640;this.canvas.height=480;
    this.canvas.className='original-menu-canvas';this.canvas.setAttribute('aria-hidden','true');root.prepend(this.canvas);
    buttons.forEach((button,i)=>{
      button.setAttribute('aria-label',rows[i].text);button.textContent='';
      button.addEventListener('pointermove',event=>{if(!button.disabled&&(event.movementX||event.movementY))button.focus({preventScroll:true});});
    });
  }
  draw({phase=1}={}) {
    const selected=this.buttons.indexOf(document.activeElement);
    const key=`${phase}:${selected}:${this.buttons.map(b=>Number(b.disabled)).join('')}`;
    if(key===this.last)return;this.last=key;
    const page={rows:this.rows.map((r,i)=>({...r,selectable:i===selected&&!this.buttons[i].disabled}))};
    const layout=layoutCreditsPage(page,this.metadata,phase);
    const c=this.canvas.getContext('2d');c.clearRect(0,0,640,480);
    layout.rows.forEach((row,i)=>{
      const line=row.lines[0],button=this.buttons[i],width=this.font.width(line.text,line.scaleX);
      c.save();c.translate(0,line.y);c.scale(1,phase);this.font.draw(c,line.text,line.x,0,line.scaleX,button.disabled?[120,120,120]:line.color,'center');c.restore();
      Object.assign(button.style,{left:`${(line.x-Math.trunc(width/2))/6.4}%`,top:`${line.y/4.8}%`,width:`${(width+2)/6.4}%`,height:`${Math.trunc(48*line.scaleY)/4.8}%`});
    });
  }
}

export class OriginalLoading {
  constructor(canvas,font,metadata) { this.canvas=canvas;this.font=font;this.metadata=metadata;this.generation=0; }
  async show(id,manifest) {
    const generation=++this.generation,c=this.canvas.getContext('2d'),m=this.metadata.loading;
    const drawLabel=()=>this.font.draw(c,m.text,m.x,m.y,m.scale,[255,255,255],m.align);
    c.fillStyle='#000';c.fillRect(0,0,640,480);drawLabel();
    const path=loadingImage(id,manifest,this.metadata);
    if(!path)return;
    const image=new Image();image.src=assetURL(path);await image.decode();
    if(generation!==this.generation)return;
    // 451ed0 resizes the bitmap with 004479d0, then halves bytes on even rows.
    const pixels=nativeRescaleImage(image,640,480);
    for(let y=0;y<480;y+=2)for(let x=0;x<640;x++)for(let ch=0;ch<3;ch++)pixels.data[(y*640+x)*4+ch]>>=1;
    c.putImageData(pixels,0,0);drawLabel();
  }
}
