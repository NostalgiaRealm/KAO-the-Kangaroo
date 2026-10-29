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
  constructor(canvas) { this.canvas = canvas; this.context = canvas.getContext('2d'); this.images = new Map(); this.lifeStart = 0x80000000; this.health = new NativeHudHealth(); }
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
    this.canvas.width = Math.ceil(rect.width * devicePixelRatio); this.canvas.height = Math.ceil(rect.height * devicePixelRatio);
  }
  draw(player, tick, sceneId, counter, bosses, {pauseFont=null,rideVisible=false}={}) {
    this.canvas.hidden = !player; if (!player || !this.coin) return;
    const c = this.context, scale = Math.min(this.width / 640, this.height / 480), w = this.width / scale, h = this.height / scale;
    c.setTransform(1, 0, 0, 1, 0, 0); c.clearRect(0, 0, this.canvas.width, this.canvas.height);
    c.scale(this.canvas.width / w, this.canvas.height / h);
    const image = (url, x, y, width, height) => { const i = this.images.get(url); if (i) c.drawImage(i, x, y, width, height); };
    const number = (value, x, y) => { for (const d of ['mul', ...String(Math.max(0, value))]) {
      const { left, advance, url } = this.glyphs[d], glyph = this.images.get(url);
      if (glyph) c.drawImage(glyph, left, 0, advance + 2, 48, x, y, Math.trunc((advance + 2) * .55), 26);
      x = Math.trunc(x + advance * .55);
    } };
    const bossHud=nativeBossHud(bosses,w);
    if(bossHud)for(let i=0;i<bossHud.remaining;i++)image(bossHud.texture,bossHud.x+i*bossHud.step,bossHud.y,bossHud.width,bossHud.height);
    const lifeTick = (tick - this.lifeStart)>>>0, lifeFrame = lifeTick < this.life.frames.reduce((n,f)=>n+f.delay,0)*4 ? textureFrameAtNativeTick(this.life, lifeTick) : 0;
    image(this.life.frames[lifeFrame].url, 0, 10, 64, 64); number(player.lives, 50, 25);
    const heart = 'images/misc/heart.bmp.keyed.png', fill=this.health.draw(player.health);
    c.filter = 'brightness(0.392157)'; image(heart, w - 58, 8, 48, 48); c.filter = 'none';
    const heartImage=this.images.get(heart);
    if(heartImage&&fill.visible&&fill.height>0){const iw=heartImage.naturalWidth||heartImage.width||48,ih=heartImage.naturalHeight||heartImage.height||48;c.drawImage(heartImage,0,fill.v*ih,iw,(1-fill.v)*ih,w-58,fill.y,48,fill.height);}
    //0041ab90 compares four bytes with original literal "boss" at004cf11c.
    if (!sceneId.startsWith('boss')) { image('images/bonus/pictgrms/glove.bmp.keyed.png', w - 340, h - 70, 64, 64); number(player.gloves, w - 286, h - 48); }
    image(this.coin.frames[textureFrameAtNativeTick(this.coin, tick)].url, w - 240, h - 54, 42, 42); number(player.coins, w - 200, h - 48);
    if (!sceneId.startsWith('boss')) { image('images/bonus/pictgrms/chkpnt.bmp.keyed.png', w - 120, h - 70, 64, 64); number(player.checkpoints, w - 56, h - 48); }
    //457bf0 mode0 with monospace digits: centred at x320; spaces advance only.
    const timerText=text=>{const keys=[...text].map(ch=>ch===':'?'div':ch==='-'?'minus':ch),advance=key=>key===' '?14:/^\d$/.test(key)?32:this.glyphs[key].advance;
      let x=Math.trunc(w/2)-Math.trunc(keys.reduce((sum,key)=>sum+advance(key),0)/2);
      for(const key of keys){const width=advance(key);if(key!==' '){const glyph=this.glyphs[key],dx=/^\d$/.test(key)?(32-glyph.advance)*.5:0;
        c.drawImage(this.images.get(glyph.url),glyph.left,0,glyph.advance+2,48,x+dx,10,glyph.advance+2,48);}x+=width;}
    };
    //46bfc0 (pass1) draws the ride timer before 448d60 calls41aec0's race timer.
    const ride=rideVisible?nativeRideText(counter,sceneId):null;if(ride)timerText(ride);
    const race=nativeRaceText(counter);
    if(race)timerText(race);
    //451e10: "PAUSE" at (320,200), scale1, untinted, centred (457bf0 mode0),
    //only while the P pause bit is set and no menu is visible.
    if(pauseFont)pauseFont.draw(c,'PAUSE',Math.trunc(w/2),200,1,[255,255,255],'center');
    this.canvas.setAttribute('aria-label', `${pauseFont?'Paused; ':''}Health ${player.health}; lives ${player.lives}; gloves ${player.gloves}; coins ${player.coins}; checkpoints ${player.checkpoints}${bossHud?`; boss hits remaining ${bossHud.remaining}`:''}${race?`; timer ${race}`:''}${ride?`; ride ${ride.trim()}`:''}`);
  }
}
