import test from 'node:test';
import assert from 'node:assert/strict';
import * as THREE from 'three';
import {FrameLimiter,fastSrgbOutput} from '../src/render-quality.js';
import {renderDimensions,TOUCH_AUTO_PIXELS} from '../src/platform/settings.js';

test('PD103: the fast sRGB curve stays within 0.41 of a byte of three\'s exact curve',()=>{
 const patched=fastSrgbOutput(THREE.ShaderChunk.colorspace_pars_fragment);assert.notEqual(patched,THREE.ShaderChunk.colorspace_pars_fragment);assert.ok(patched.includes('sqrt( value.rgb )'));
 let worst=0;
 for(let i=0;i<=200000;i++){const v=i/200000;
  const exact=v<=.0031308?v*12.92:Math.pow(v,.41666)*1.055-.055,fast=v<=.0031308?v*12.92:Math.max(.585122381*Math.sqrt(v)+.783140355*Math.sqrt(Math.sqrt(v))-.368262736*Math.sqrt(Math.sqrt(Math.sqrt(v))),0);
  worst=Math.max(worst,Math.abs(exact-fast)*255);}
 assert.ok(worst<.41,`worst ${worst}`);
 assert.throws(()=>fastSrgbOutput('other'));
});
test('PD104: at most one presented frame per 60 Hz interval, without catching up',()=>{
 const limiter=new FrameLimiter();let shown=0;for(let t=0;t<1000;t+=1000/120)if(limiter.ready(t))shown++;
 assert.ok(shown>=58&&shown<=62,`${shown}`);
 const slow=new FrameLimiter();assert.equal(slow.ready(0),true);assert.equal(slow.ready(100),true);assert.equal(slow.ready(101),false);assert.equal(slow.ready(116.7),true);
});
test('PD101/PD134: the touch budget limits Auto; Full screen resolution and presets ignore it',()=>{
 const opts={autoPixels:TOUCH_AUTO_PIXELS};
 assert.deepEqual([TOUCH_AUTO_PIXELS],[854*480]);
 const auto=renderDimensions({resolution:'auto'},800,360,2,16384,undefined,opts);assert.equal(auto.budgeted,true);assert.ok(auto.width*auto.height<=TOUCH_AUTO_PIXELS+2000);assert.ok(Math.abs(auto.aspect-800/360)<1e-9);
 const full=renderDimensions({resolution:'full'},800,360,2,16384,undefined,opts);assert.deepEqual([full.width,full.height,full.budgeted],[1600,720,false]);
 const preset=renderDimensions({resolution:'1920x1080'},800,360,2,16384,undefined,opts);assert.deepEqual([preset.width,preset.height],[1920,1080]);
});
