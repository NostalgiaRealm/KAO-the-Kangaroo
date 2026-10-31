import { assetURL } from './assets.js';
import { textureFrameAtNativeTick } from './texture-animation.js';
import { NativeHudHealth } from './game/hud-health.js';

/**0041aec0 formats7200 minus countdown/elapsed in125Hz units. */
export function nativeRaceText(counter){
  if(!counter||(!counter.countDownTicks&&counter.countStopped&&!counter.countResults))return null;
  const ticks=(7200-(counter.countDownTicks||counter.countElapsed))|0,seconds=Math.trunc(ticks/125),hundredths=Math.trunc((ticks%125)*100/125);
  return `${seconds}:${hundredths<0?'-'+String(-hundredths).padStart(1,'0'):String(hundredths).padStart(2,'0')}`;
}

/**46c1d3-46c2ae: the ride timer578de4 shows while riding outside bonus.26
 * (578df0) and, after leaving, while it stays positive. "%4i:%02i" at (320,10). */
export function nativeRideText(vehicles,sceneId){
  if(!vehicles)return null;const ticks=Math.trunc(vehicles.timer??0);
  if(!((vehicles.active&&sceneId!=='bonus.26')||ticks>0))return null;
  return `${String(Math.trunc(ticks/125)).padStart(4,' ')}:${String(Math.trunc((ticks%125)*100/125)).padStart(2,'0')}`;
}

/**40f2e0 draws the remaining boss icons from the original total's left edge.
 * 41d470 loads one static texture for types6/1/3/4; final type7 has none. */
export function nativeBossHud(bosses,width=640){
  let texture=null;
  for(const actor of bosses?.enemies?.actors??[]){
    const index=({6:1,1:2,3:3,4:4})[actor.specialType];
    if(index)texture=`images/misc/bosses/${index}.tga.png`;
  }
  if(!texture)return null;
  const remaining=Math.max(0,bosses.requiredHits-bosses.hits);
  return {texture,remaining,x:Math.trunc(width/2)-30*bosses.requiredHits,y:16,width:48,height:48,step:60};
}

/** Original640x480 inventory artwork and coordinates:0041ab90/00454010.
 * Wider views keep the edge anchors; portrait uses the same proportions within
 * the available game view. UI resolution is independent of the WebGL scale.
 * Health depletion is sampled on the fixed visual clock; drawing is pure. */
export class InventoryHUD {
  constructor(canvas, coinCanvas = null) {
    this.canvas = canvas;
    //PD146/PD153: drawn off screen, then handed to small strips only when it changed. A visible
    //2D canvas is re-produced every frame, and a full-view layer is blended over every pixel.
    //Browsers without OffscreenCanvas (Safari before 16.4) copy to the strips' own 2D contexts.
    const offscreen = typeof OffscreenCanvas === 'function' && typeof ImageBitmapRenderingContext === 'function';
    this.strips = canvas.querySelectorAll ? [...canvas.querySelectorAll('[data-hud-strip]')].map(element => ({ element, name: element.dataset.hudStrip, presenter: offscreen ? element.getContext('bitmaprenderer') : null, context: offscreen ? null : element.getContext('2d'), top: 0, height: 0 })) : [];
    this.surface = !this.strips.length ? canvas : offscreen ? new OffscreenCanvas(1, 1) : document.createElement('canvas');
    if (this.strips.length && offscreen) { this.stripSurface = new OffscreenCanvas(1, 1); this.stripContext = this.stripSurface.getContext('2d'); }
    this.context = this.surface.getContext('2d'); this.coinCanvas = coinCanvas; this.coinContext = coinCanvas?.getContext('2d'); this.images = new Map(); this.lifeStart = 0x80000000; this.health = new NativeHudHealth(); }
  update(player,tick){this.health.update(player,tick);}
  enter(player,tick){this.health.sample(player,tick);}
  //463690 calls41aea0 after every accepted hurt, including invincible hits.
  damage(tick){this.lifeStart=tick>>>0;}
  //41be00 is a level reset field, unlike454010's process-owned health easing.
  resetLevel(){this.lifeStart=0x80000000;}
  async load(manifest) {
    this.coin = manifest.pickupTextures[0];
    this.glyphs = manifest.fontGlyphs;
    this.life = { frames: [10, 3, 3, 5].map((delay, i) => ({ delay, url: `images/bonus/pictgrms/zycie-${i}.bmp.keyed.png` })) };
    const urls = ['images/bonus/pictgrms/glove.bmp.keyed.png', 'images/bonus/pictgrms/chkpnt.bmp.keyed.png', 'images/misc/heart.bmp.keyed.png',
      ...[1,2,3,4].map(index=>`images/misc/bosses/${index}.tga.png`),
      ...this.life.frames.map(f => f.url), ...this.coin.frames.map(f => f.url), ...'0123456789'.split('').concat('mul','div','minus').map(d => this.glyphs[d].url)];
    await Promise.all(urls.map(async url => { const image = new Image(); image.src = assetURL(url); await image.decode(); this.images.set(url, image); }));
  }
  resize(rect) {
    this.width = rect.width; this.height = rect.height;
    Object.assign(this.canvas.style, { left: `${rect.left}px`, top: `${rect.top}px`, width: `${rect.width}px`, height: `${rect.height}px` });
    if (!this.strips.length) { this.canvas.width = Math.ceil(rect.width * devicePixelRatio); this.canvas.height = Math.ceil(rect.height * devicePixelRatio); }
    if (this.strips.length) {
      const scale = Math.min(rect.width / 640, rect.height / 480), logicalHeight = rect.height / scale, toPixels = scale * devicePixelRatio;
      this.surface.width = Math.ceil(rect.width * devicePixelRatio); this.surface.height = Math.ceil(rect.height * devicePixelRatio);
      //Logical rows the HUD draws in: the top row, the pause text at y200 and the bottom row.
      const rows = { top: [0, 80], middle: [190, 260], bottom: [logicalHeight - 76, logicalHeight] };
      for (const strip of this.strips) {
        const [from, to] = rows[strip.name]; strip.top = Math.max(0, Math.floor(from * toPixels)); strip.height = Math.min(this.surface.height - strip.top, Math.ceil(to * toPixels) - strip.top);
        strip.element.width = this.surface.width; strip.element.height = Math.max(1, strip.height);
        Object.assign(strip.element.style, { top: `${strip.top / devicePixelRatio}px`, height: `${strip.height / devicePixelRatio}px` });
      }
    }
    this.drawn = null; //Resizing clears the canvas.
    if (this.coinCanvas) {
      //PD114/PD119: the coin's logical rectangle from draw() below, as a window on a strip of its frames.
      const scale = Math.min(rect.width / 640, rect.height / 480), w = rect.width / scale, h = rect.height / scale;
      this.coinSize = 42 * scale;
      Object.assign(this.coinCanvas.parentElement.style, { left: `${rect.left + (w - 240) * scale}px`, top: `${rect.top + (h - 54) * scale}px`, width: `${this.coinSize}px`, height: `${this.coinSize}px` });
      this.coinStrip = false; this.coinDrawn = -1;
    }
  }
  /** PD119: every coin frame side by side; only a CSS transform changes afterwards. */
  drawCoinStrip() {
    const frames = this.coin.frames, images = frames.map(frame => this.images.get(frame.url)); if (images.some(image => !image)) return false;
    const cell = Math.ceil(this.coinSize * devicePixelRatio), canvas = this.coinCanvas;
    canvas.width = cell * frames.length; canvas.height = cell;
    Object.assign(canvas.style, { display: 'block', width: `${this.coinSize * frames.length}px`, height: `${this.coinSize}px` });
    images.forEach((image, i) => this.coinContext.drawImage(image, i * cell, 0, cell, cell));
    return this.coinStrip = true;
  }
  /** PD102: the empty-heart backdrop, dimmed once. Same result as a brightness(0.392157) filter, which Safari's 2D canvas lacks. */
  dimmedHeart(image) {
    if (this.heartBackdrop) return this.heartBackdrop;
    const canvas = document.createElement('canvas'); canvas.width = image.naturalWidth || image.width || 48; canvas.height = image.naturalHeight || image.height || 48;
    const c = canvas.getContext('2d'); c.drawImage(image, 0, 0, canvas.width, canvas.height);
    c.globalCompositeOperation = 'source-atop'; c.fillStyle = `rgba(0,0,0,${1 - 0.392157})`; c.fillRect(0, 0, canvas.width, canvas.height);
    return this.heartBackdrop = canvas;
  }
  draw(player, tick, sceneId, counter, bosses, {pauseFont=null,rideVisible=false}={}) {
    this.canvas.hidden = !player; if (this.coinCanvas) this.coinCanvas.parentElement.hidden = !player; if (!player || !this.coin) return;
    const c = this.context, scale = Math.min(this.width / 640, this.height / 480), w = this.width / scale, h = this.height / scale;
    //PD102: everything drawn below derives from these values, so equal values mean equal pixels.
    const bossHud=nativeBossHud(bosses,w),boss=sceneId.startsWith('boss'),fill=this.health.draw(player.health),ride=rideVisible?nativeRideText(counter,sceneId):null,race=nativeRaceText(counter);
    const lifeTick = (tick - this.lifeStart)>>>0, lifeFrame = lifeTick < this.life.frames.reduce((n,f)=>n+f.delay,0)*4 ? textureFrameAtNativeTick(this.life, lifeTick) : 0, coinFrame = textureFrameAtNativeTick(this.coin, tick);
    //PD114/PD119: the coin spins at 15 Hz on its own strip, so nothing is redrawn or re-uploaded.
    if (this.coinCanvas && coinFrame !== this.coinDrawn && (this.coinStrip || this.drawCoinStrip())) { this.coinDrawn = coinFrame; this.coinCanvas.style.transform = `translateX(${-coinFrame * this.coinSize}px)`; }
    const signature=`${player.health}|${player.lives}|${player.gloves}|${player.coins}|${player.checkpoints}|${lifeFrame}|${this.coinCanvas ? '' : coinFrame}|${fill.visible}|${fill.v}|${fill.y}|${fill.height}|${bossHud?`${bossHud.texture}|${bossHud.remaining}`:''}|${boss}|${ride}|${race}|${!!pauseFont}|${this.images.size}|${this.surface.width}|${this.surface.height}`;
    if(signature===this.drawn)return;this.drawn=signature;
    c.setTransform(1, 0, 0, 1, 0, 0); c.clearRect(0, 0, this.surface.width, this.surface.height);
    c.scale(this.surface.width / w, this.surface.height / h);
    const image = (url, x, y, width, height) => { const i = this.images.get(url); if (i) c.drawImage(i, x, y, width, height); };
    const number = (value, x, y) => { for (const d of ['mul', ...String(Math.max(0, value))]) {
      const { left, advance, url } = this.glyphs[d], glyph = this.images.get(url);
      if (glyph) c.drawImage(glyph, left, 0, advance + 2, 48, x, y, Math.trunc((advance + 2) * .55), 26);
      x = Math.trunc(x + advance * .55);
    } };
    if(bossHud)for(let i=0;i<bossHud.remaining;i++)image(bossHud.texture,bossHud.x+i*bossHud.step,bossHud.y,bossHud.width,bossHud.height);
    image(this.life.frames[lifeFrame].url, 0, 10, 64, 64); number(player.lives, 50, 25);
    const heart = 'images/misc/heart.bmp.keyed.png', heartImage=this.images.get(heart);
    if(heartImage)c.drawImage(this.dimmedHeart(heartImage), w - 58, 8, 48, 48);
    if(heartImage&&fill.visible&&fill.height>0){const iw=heartImage.naturalWidth||heartImage.width||48,ih=heartImage.naturalHeight||heartImage.height||48;c.drawImage(heartImage,0,fill.v*ih,iw,(1-fill.v)*ih,w-58,fill.y,48,fill.height);}
    //0041ab90 compares four bytes with original literal "boss" at004cf11c.
    if (!boss) { image('images/bonus/pictgrms/glove.bmp.keyed.png', w - 340, h - 70, 64, 64); number(player.gloves, w - 286, h - 48); }
    if (!this.coinCanvas) image(this.coin.frames[coinFrame].url, w - 240, h - 54, 42, 42); number(player.coins, w - 200, h - 48);
    if (!boss) { image('images/bonus/pictgrms/chkpnt.bmp.keyed.png', w - 120, h - 70, 64, 64); number(player.checkpoints, w - 56, h - 48); }
    //457bf0 mode0 with monospace digits: centred at x320; spaces advance only.
    const timerText=text=>{const keys=[...text].map(ch=>ch===':'?'div':ch==='-'?'minus':ch),advance=key=>key===' '?14:/^\d$/.test(key)?32:this.glyphs[key].advance;
      let x=Math.trunc(w/2)-Math.trunc(keys.reduce((sum,key)=>sum+advance(key),0)/2);
      for(const key of keys){const width=advance(key);if(key!==' '){const glyph=this.glyphs[key],dx=/^\d$/.test(key)?(32-glyph.advance)*.5:0;
        c.drawImage(this.images.get(glyph.url),glyph.left,0,glyph.advance+2,48,x+dx,10,glyph.advance+2,48);}x+=width;}
    };
    //46bfc0 (pass1) draws the ride timer before 448d60 calls41aec0's race timer.
    if(ride)timerText(ride);
    if(race)timerText(race);
    //451e10: "PAUSE" at (320,200), scale1, untinted, centred (457bf0 mode0),
    //only while the P pause bit is set and no menu is visible.
    if(pauseFont)pauseFont.draw(c,'PAUSE',Math.trunc(w/2),200,1,[255,255,255],'center');
    for (const strip of this.strips) {
      strip.element.hidden = strip.name === 'middle' && !pauseFont; if (strip.element.hidden || strip.height < 1) continue;
      if (!strip.presenter) { strip.context.clearRect(0, 0, strip.element.width, strip.element.height); strip.context.drawImage(this.surface, 0, -strip.top); continue; }
      this.stripSurface.width = this.surface.width; this.stripSurface.height = strip.height;
      this.stripContext.drawImage(this.surface, 0, -strip.top);
      strip.presenter.transferFromImageBitmap(this.stripSurface.transferToImageBitmap());
    }
    this.canvas.setAttribute('aria-label', `${pauseFont?'Paused; ':''}Health ${player.health}; lives ${player.lives}; gloves ${player.gloves}; coins ${player.coins}; checkpoints ${player.checkpoints}${bossHud?`; boss hits remaining ${bossHud.remaining}`:''}${race?`; timer ${race}`:''}${ride?`; ride ${ride.trim()}`:''}`);
  }
}
