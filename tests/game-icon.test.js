import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {spawnSync} from 'node:child_process';

// PD157: the favicon is kao.exe's own icon group 114, rebuilt as a standard .ico.
const icon=fs.readFileSync(new URL('../public/assets/kao.ico',import.meta.url));
test('PD157: the page links the game icon',()=>{
 assert.match(fs.readFileSync(new URL('../index.html',import.meta.url),'utf8'),/<link rel="icon" href="\.\/assets\/kao\.ico" type="image\/x-icon">/);
});
test('PD157: kao.ico holds the two original 32×32 images back to back',()=>{
 assert.deepEqual([icon.readUInt16LE(0),icon.readUInt16LE(2),icon.readUInt16LE(4)],[0,1,2]);
 let next=6+16*2;
 const entries=[0,1].map(i=>{const at=6+16*i;return {width:icon[at],height:icon[at+1],colors:icon[at+2],planes:icon.readUInt16LE(at+4),bits:icon.readUInt16LE(at+6),bytes:icon.readUInt32LE(at+8),offset:icon.readUInt32LE(at+12)};});
 assert.deepEqual(entries.map(e=>[e.width,e.height,e.colors,e.planes,e.bits,e.bytes]),[[32,32,16,1,4,744],[32,32,0,1,8,2216]]);
 for(const e of entries){
  assert.equal(e.offset,next);next+=e.bytes;
  // Each image is a DIB: a 40-byte BITMAPINFOHEADER, height doubled for the AND mask.
  assert.deepEqual([icon.readUInt32LE(e.offset),icon.readInt32LE(e.offset+4),icon.readInt32LE(e.offset+8),icon.readUInt16LE(e.offset+14)],[40,32,64,e.bits]);
 }
 assert.equal(next,icon.length);
});
const exe='/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe';
test('PD157: the exporter reproduces kao.ico from the original executable',{skip:!fs.existsSync(exe)&&'original installation not present'},()=>{
 const dir=fs.mkdtempSync(path.join(os.tmpdir(),'kao-icon-')),out=path.join(dir,'kao.ico');
 const run=spawnSync('python3',['-I','tools/native/export_icon.py',exe,'--output',out],{encoding:'utf8'});
 assert.equal(run.status,0,run.stderr);assert.equal(JSON.parse(run.stdout).group,114);
 assert.deepEqual(fs.readFileSync(out),icon);fs.rmSync(dir,{recursive:true,force:true});
});
