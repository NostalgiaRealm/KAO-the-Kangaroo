import {assetURL} from './assets.js';
import {layoutCreditsPage} from './credits.js';
import {ACTIONS} from './platform/input.js';

const f32=Math.fround;
const clamp=value=>Math.min(1,Math.max(0,Number.isFinite(value)?value:0));

export const NATIVE_BINDING_ACTIONS=Object.freeze(['forward','backward','turnLeft','turnRight','turnAround','checkpoint','look','punch','tail','glove','strafeLeft','strafeRight','jump','cameraHome']);
const SCAN_CODES=Object.freeze(Object.fromEntries([
  [1,'Escape'],[14,'Backspace'],[15,'Tab'],[28,'Enter'],[29,'ControlLeft'],[42,'ShiftLeft'],[54,'ShiftRight'],[56,'AltLeft'],[57,'Space'],[58,'CapsLock'],
  [69,'NumLock'],[70,'ScrollLock'],[71,'Numpad7'],[72,'Numpad8'],[73,'Numpad9'],[74,'NumpadSubtract'],[75,'Numpad4'],[76,'Numpad5'],[77,'Numpad6'],[78,'NumpadAdd'],[79,'Numpad1'],[80,'Numpad2'],[81,'Numpad3'],[82,'Numpad0'],[83,'NumpadDecimal'],[55,'NumpadMultiply'],
  [87,'F11'],[88,'F12'],[156,'NumpadEnter'],[157,'ControlRight'],[181,'NumpadDivide'],[184,'AltRight'],[199,'Home'],[200,'ArrowUp'],[201,'PageUp'],[203,'ArrowLeft'],[205,'ArrowRight'],[207,'End'],[208,'ArrowDown'],[209,'PageDown'],[210,'Insert'],[211,'Delete'],
  ...Array.from({length:10},(_,i)=>[i+2,`Digit${(i+1)%10}`]),
  ...Array.from({length:10},(_,i)=>[i+59,`F${i+1}`]),
  ...[...'QWERTYUIOP'].map((key,i)=>[16+i,`Key${key}`]),
  ...[...'ASDFGHJKL'].map((key,i)=>[30+i,`Key${key}`]),
  ...[...'ZXCVBNM'].map((key,i)=>[44+i,`Key${key}`]),
  [12,'Minus'],[13,'Equal'],[26,'BracketLeft'],[27,'BracketRight'],[39,'Semicolon'],[40,'Quote'],[41,'Backquote'],[43,'Backslash'],[51,'Comma'],[52,'Period'],[53,'Slash'],
].map(([scan,code])=>[code,scan])));

export function nativeKeyName(code,metadata) {
  if(!code)return metadata.keyNames['0'];
  return metadata.keyNames[SCAN_CODES[code]]??code.replace(/^Key|^Digit/,'').toUpperCase();
}

/** 458a90 removes the newly assigned key from every other original action.
 * Empty arrays intentionally represent UNDEF, rather than default bindings. */
export function assignNativeBinding(bindings,action,code) {
  if(!NATIVE_BINDING_ACTIONS.includes(action))throw new TypeError('Unknown native binding action');
  const result={...bindings};
  for(const name of NATIVE_BINDING_ACTIONS){
    const keys=bindings[name]??ACTIONS[name].keys;
    result[name]=name===action?(code?[code]:[]):keys.filter(key=>key!==code);
  }
  return result;
}

/** 458a90/459e40: ordinary linked pages share the credits collapse clock. */
export class NativeMenuTransition {
  constructor(metadata) { this.metadata=metadata.transition;this.active=null;this.tick=0; }
  begin(from,to,tick) {
    this.update(tick);
    if(this.active)return false;
    this.active={from,to,start:tick};return true;
  }
  update(tick) {
    if(!Number.isSafeInteger(tick)||tick<this.tick)throw new RangeError('Menu clock must be monotonic integer ticks');
    this.tick=tick;
    if(!this.active)return {transitioning:false,phase:1};
    const t=this.active,m=this.metadata,elapsed=tick-t.start;
    const page=elapsed<m.switchTick?t.from:t.to;
    if(elapsed>=m.completeTick){this.active=null;return {page,transitioning:false,phase:1,completed:true};}
    const angle=elapsed<m.switchTick?m.switchTick-1-elapsed:elapsed-(m.switchTick-1);
    return {page,transitioning:true,phase:f32(Math.sin(angle*m.sineStep*m.halfPi))};
  }
}

export function nativeBrightnessGamma(value,metadata) {
  return f32(clamp(value)*metadata.brightness.gammaScale+metadata.brightness.gammaOffset);
}

/** Native texture mode1 keys exact black before tint/filtering. */
export function keyMenuTexture(pixels) {
  for(let i=0;i<pixels.length;i+=4)if(pixels[i]===0&&pixels[i+1]===0&&pixels[i+2]===0)pixels[i+3]=0;
  return pixels;
}

/** 45a1c0/459e40 skip headings, unavailable rows AND type2 key bindings on
 * page entry. The controls page therefore initially selects its Menu row. */
export function frontendInitialSelection(rows,cachedIndex=0) {
  const start=Math.max(0,Math.min(rows.length-1,Number.isInteger(cachedIndex)?cachedIndex:0));
  for(let i=start;i<rows.length;i++)if(rows[i].enabled&&rows[i].type!==2)return i;
  return rows[start]?.enabled?start:-1;
}

/** Replaces native slot table placeholders with filenames, without inventing
 * progression summaries or visible slot numbers (45990f/449b50). */
export function frontendRows(kind,metadata,{slots=[],values={},disabled=[],bindings={},captureAction=null}={}) {
  const page=metadata[kind];if(!page)throw new TypeError(`Unknown front-end page: ${kind}`);
  return page.rows.map(source=>{
    const row={...source,selectable:false,enabled:source.selectable};
    if(source.type===3){
      const slot=slots.find(slot=>slot.slot===source.argument);
      row.text=slot?.exists?`KAO${source.argument}.SAV`:metadata.emptySlot;
      row.action='slot';row.slot=source.argument;row.enabled=kind==='save'||!!slot?.exists;
      row.accessibleName=`Slot ${row.slot}: ${row.text}`;
    }else if(kind==='pause'||kind==='mapPause'){
      row.action=({4:'resume',19:'resume',13:'backMap',20:'options',9:'mainMenu',18:'mainMenu',15:'load'})[source.command]||(source.target===metadata.save.address?'save':'back');
    }else if(source.type===2){
      row.action='bind';row.bindingAction=NATIVE_BINDING_ACTIONS[source.argument];
      row.keyText=(bindings[row.bindingAction]??ACTIONS[row.bindingAction].keys).map(code=>nativeKeyName(code,metadata)).join(' / ')||metadata.keyNames['0'];
      row.capturing=captureAction===row.bindingAction;row.accessibleName=`${row.text}: ${row.capturing?'Press a key':row.keyText}`;
    }else if(source.command===24)row.action='customize';
    else if(source.command===25)row.action='restore';
    else if(source.type===4||source.type===5){
      row.action=source.command===21?'musicVolume':source.command===22?'effectsVolume':'brightness';
      row.value=clamp(values[row.action]??(row.action==='brightness'?0.2:1));
    }else if(source.selectable)row.action='back';
    if(disabled.includes(row.action))row.enabled=false;
    return row;
  });
}

export function layoutFrontendPage(rows,metadata,creditsMetadata,{selected=-1,phase=1,centerY=330}={}) {
  const layout=layoutCreditsPage({rows:rows.map((r,i)=>({...r,selectable:r.enabled&&i===selected}))},
    {...creditsMetadata,layout:{...creditsMetadata.layout,center:[320,centerY],selectedScale:rows[selected]?.type===2?metadata.controlsLayout.selectedScale:creditsMetadata.layout.selectedScale}},phase);
  return {...layout,rows:layout.rows.map((r,i)=>{
    const source=rows[i];
    return {...r,source,lines:r.lines.map(line=>({...line,
      x:source.type===2?metadata.controlsLayout.labelX:source.type===4||source.type===5?metadata.slider.labelX:line.x,
      align:source.type===2||source.type===4||source.type===5?'left':'center',
      binding:source.type===2?{text:source.keyText,x:metadata.controlsLayout.keyX,color:source.capturing?metadata.controlsLayout.captureColor:line.color}:null,
      color:!source.enabled&&source.type!==1?[120,120,120]:line.color,
      slider:source.type===4||source.type===5?{
        x:metadata.slider.x,y:line.y,width:metadata.slider.width*phase,height:48*line.scaleY,
        thumbX:metadata.slider.x+clamp(source.value)*metadata.slider.travel,
        thumbWidth:metadata.slider.thumbWidth*phase,value:source.value,
      }:null}))};
  })};
}

/** Transparent original-art layer plus accessible hit targets. Root fills the
 * fitted 4:3 viewport; caller owns showModal, background, music and navigation.
 * The modern settings entry belongs outside this original table. */
export class FrontendMenuView {
  constructor(root,{font,metadata,creditsMetadata,activate=()=>{},change=()=>{},focus=()=>{}}) {
    Object.assign(this,{root,font,metadata,creditsMetadata,activate,change,onFocus:focus});
    this.canvas=document.createElement('canvas');this.canvas.width=640;this.canvas.height=480;
    this.canvas.className='frontend-menu-canvas';this.canvas.setAttribute('aria-hidden','true');
    this.layer=document.createElement('div');this.layer.className='frontend-menu-controls';
    root.classList.add('frontend-menu');root.append(this.canvas,this.layer);
    this.images=new Map();this.tinted=new Map();this.controls=[];this.rows=[];
  }
  async load() {
    await Promise.all(['volumeImage','brightnessImage','thumbImage'].map(async key=>{
      const image=new Image();image.src=assetURL(this.metadata.slider[key]);await image.decode();this.images.set(key,image);
    }));
  }
  setPage(kind,options={}) {
    this.kind=kind;this.root.dataset.page=kind;this.root.scrollTop=0;this.rows=frontendRows(kind,this.metadata,options);this.controls=[];
    this.layer.replaceChildren();this.root.setAttribute('aria-label',this.rows[0].text);
    this.rows.forEach((row,index)=>{
      if(row.type===1)return;
      const slider=row.type===4||row.type===5;
      const control=document.createElement(slider?'input':'button');
      control.className=slider?'frontend-menu-range':'frontend-menu-button';
      control.dataset.menuRow=String(index);control.dataset.frontendAction=row.action;
      control.setAttribute('aria-label',row.accessibleName||row.text);control.disabled=!row.enabled;
      if(slider){
        control.type='range';control.min='0';control.max='1';control.step='0.01';control.value=String(row.value);
        control.addEventListener('input',()=>{row.value=Number(control.value);this.draw();this.change(row.action,row.value);});
      }else{
        control.type='button';control.addEventListener('click',()=>this.activate(row.action,row.bindingAction??row.slot));
      }
      control.addEventListener('focus',()=>{this.draw();this.onFocus(row.action,row.bindingAction??row.slot);});
      control.addEventListener('pointermove',event=>{if(!control.disabled&&(event.movementX||event.movementY))control.focus({preventScroll:true});});
      this.controls[index]=control;this.layer.append(control);
    });
    this.draw();return this;
  }
  setCapture(action){
    for(const row of this.rows)if(row.type===2){row.capturing=row.bindingAction===action;this.controls[this.rows.indexOf(row)].setAttribute('aria-label',`${row.text}: ${row.capturing?'Press a key':row.keyText}`);}
    this.draw();
  }
  focusInitial(cachedIndex=this.metadata[this.kind].defaultIndex){const index=frontendInitialSelection(this.rows,cachedIndex);this.controls[index]?.focus({preventScroll:true});return index;}
  focusFirst(){this.controls.find(control=>control&&!control.disabled)?.focus({preventScroll:true});}
  image(key,color){
    const cache=`${key}:${color.join(',')}`;if(this.tinted.has(cache))return this.tinted.get(cache);
    const image=this.images.get(key);if(!image)return null;
    const canvas=document.createElement('canvas');canvas.width=image.width;canvas.height=image.height;
    const c=canvas.getContext('2d');c.drawImage(image,0,0);const pixels=c.getImageData(0,0,canvas.width,canvas.height);keyMenuTexture(pixels.data);
    for(let i=0;i<pixels.data.length;i+=4)for(let channel=0;channel<3;channel++)pixels.data[i+channel]=Math.round(pixels.data[i+channel]*color[channel]/255);
    c.putImageData(pixels,0,0);this.tinted.set(cache,canvas);return canvas;
  }
  draw({phase=this.phase??1,centerY=this.centerY??330,transitioning=this.transitioning??false}={}) {
    Object.assign(this,{phase,centerY,transitioning});
    const selected=this.controls.indexOf(this.root.ownerDocument.activeElement);
    let layout=layoutFrontendPage(this.rows,this.metadata,this.creditsMetadata,{selected,phase,centerY});
    const portrait=this.kind?.startsWith('controls')&&matchMedia('(orientation:portrait)').matches;
    this.root.classList.toggle('portrait-controls',portrait);
    const width=this.root.getBoundingClientRect().width||640,rowHeight=Math.max(74,44*640/width);
    const height=portrait?Math.ceil(160+14*rowHeight):480;
    if(this.canvas.height!==height)this.canvas.height=height;
    this.root.style.setProperty('--menu-content-height',`${height*width/640}px`);
    this.canvas.style.height=this.layer.style.height=portrait?'var(--menu-content-height)':'100%';
    if(portrait)layout={...layout,rows:layout.rows.map(row=>({...row,lines:row.lines.map(line=>{
      const binding=!!line.binding,scale=binding?(row.index===selected?0.66:0.6):row.index===0?0.9:0.8;
      const y=row.index===0?12:binding?96+(row.index-1)*rowHeight:height-56;
      return {...line,x:binding?24:320,y:height/2+(y-height/2)*phase,scaleX:scale,scaleY:scale*phase,binding:binding?{...line.binding,x:388}:null};
    })}))};
    const c=this.canvas.getContext('2d');c.clearRect(0,0,640,height);
    this.layer.inert=transitioning;
    for(const row of layout.rows)for(const line of row.lines){
      if(phase>0){c.save();c.translate(0,line.y);c.scale(1,phase);this.font.draw(c,line.text,line.x,0,line.scaleX,line.color,line.align);if(line.binding)this.font.draw(c,line.binding.text,line.binding.x,0,line.scaleX,line.binding.color,'left');c.restore();}
      const slider=line.slider,control=this.controls[row.index];
      if(slider){
        const track=this.image(row.source.type===5?'brightnessImage':'volumeImage',line.color),thumb=this.image('thumbImage',line.color);
        if(track&&slider.height>0)c.drawImage(track,slider.x,slider.y,slider.width,slider.height);
        if(thumb&&slider.height>0)c.drawImage(thumb,slider.thumbX,slider.y,slider.thumbWidth,slider.height);
      }
      if(control){
        const width=portrait?592:line.binding?560:slider?this.metadata.slider.width:this.font.width(line.text,line.scaleX);
        const left=portrait?24:line.binding?this.metadata.controlsLayout.labelX:slider?this.metadata.slider.x:line.x-Math.trunc(width/2);
        Object.assign(control.style,{left:`${left/6.4}%`,top:`${(line.y-(portrait?16:0))/height*100}%`,width:`${(width+2)/6.4}%`,height:`${(portrait?rowHeight:Math.max(1,Math.trunc(48*line.scaleY)))/height*100}%`});
      }
    }
    return layout;
  }
  dispose(){this.canvas.remove();this.layer.remove();this.images.clear();this.tinted.clear();}
}
