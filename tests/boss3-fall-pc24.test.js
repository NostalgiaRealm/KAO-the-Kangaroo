import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {nativeMultiply,nativeAdd} from '../src/game/native-float.js';
//Exact dyadic reference: value = m * 2^e (BigInt m), PC24 = round-half-even to 24 bits.
const buf=new DataView(new ArrayBuffer(8));
function dyadic(x){if(x===0)return {m:0n,e:0};buf.setFloat64(0,x);const hi=buf.getUint32(0),lo=buf.getUint32(4);const sign=hi>>>31?-1n:1n,exp=(hi>>>20)&2047;
  let m=(BigInt(hi&0xfffff)<<32n)|BigInt(lo);let e;if(exp){m|=1n<<52n;e=exp-1075;}else e=-1074;return {m:sign*m,e};}
const toNumber=({m,e})=>Number(m)*2**e;
function round24({m,e}){if(m===0n)return {m,e};const s=m<0n?-1n:1n;let a=m*s;const bits=a.toString(2).length;if(bits<=24)return {m,e};
  const shift=BigInt(bits-24),q=a>>shift,r=a-(q<<shift),half=1n<<(shift-1n);let out=q;if(r>half||(r===half&&(q&1n)))out++;return {m:s*out,e:e+Number(shift)};}
const mulX=(a,b)=>round24({m:a.m*b.m,e:a.e+b.e});
function subX(a,b){const e=Math.min(a.e,b.e);return round24({m:(a.m<<BigInt(a.e-e))-(b.m<<BigInt(b.e-e)),e});}
const D=.3333333333333333,f=Math.fround;
//004200e9-004200f8: FLD y; FILD t; FMUL double D; FSUBP; FSTP float.
const reference=(y,t)=>toNumber(subX(dyadic(y),mulX(dyadic(t),dyadic(D))));
test('boss3 fall step matches the exact PC24 sequence',()=>{
  assert.equal(reference(f(28.57716941833496),58),9.24383544921875);
  let seed=7;const next=()=>((seed=(Math.imul(seed,0x343fd)+0x269ec3)>>>0)/4294967296);
  for(let i=0;i<20000;i++){const y=f(next()*600-50),t=1+Math.trunc(next()*90);
    assert.equal(nativeAdd(y,-nativeMultiply(t,D)),reference(y,t),`${y} ${t}`);}
  let y=f(292),t=0;while(y>8){t++;y=reference(y,t);}assert.equal(y,5.000000953674316);
});
test('boss-flying uses the PC24 helpers for the fall',()=>{
  assert.match(fs.readFileSync(new URL('../src/game/boss-flying.js',import.meta.url),'utf8'),/a\.position\.y=add\(a\.position\.y,-mul\(a\.flyTimer,\.3333333333333333\)\)/);
});
