import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import crypto from 'node:crypto';
import {nativeRescale} from '../src/native-rescale.js';
import {readPng} from './fixtures/png.js';

// evidence/native/image-rescale-emulated.json: the unchanged 004479d0 run in
// Unicorn at PC24 on the shipped art and on small random images.
const report=JSON.parse(fs.readFileSync(new URL('../evidence/native/image-rescale-emulated.json',import.meta.url)));
const rgb=(rgba)=>{const out=Buffer.alloc(rgba.length/4*3);for(let i=0,j=0;i<rgba.length;i+=4){out[j++]=rgba[i];out[j++]=rgba[i+1];out[j++]=rgba[i+2];}return out;};

test('nativeRescale matches 004479d0 on random sizes, up and down',()=>{
  assert.equal(report.function,'0x4479d0');
  for(const c of report.cases){
    const h=c.source.length,w=c.source[0].length,[dw,dh]=c.size,src=new Uint8ClampedArray(w*h*4);
    c.source.flat().forEach((p,i)=>{src.set([...p,255],i*4);});
    assert.deepEqual([...rgb(nativeRescale(src,w,h,dw,dh))],c.native.flat(2),`${w}x${h} -> ${dw}x${dh}`);
  }
});

test('nativeRescale reproduces the original 640x480 map, Titus and loading art exactly',()=>{
  for(const [name,row] of Object.entries(report.art)){
    const image=readPng(new URL(`../${row.source}`,import.meta.url));
    assert.deepEqual([image.width,image.height],row.sourceSize,name);
    const out=nativeRescale(image.data,image.width,image.height,640,480);
    assert.equal(crypto.createHash('sha256').update(rgb(out)).digest('hex'),row.rgbSha256,name);
  }
});
