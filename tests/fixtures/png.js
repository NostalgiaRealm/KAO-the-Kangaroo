import fs from 'node:fs';
import zlib from 'node:zlib';
/** Minimal decoder for the pipeline's 8-bit, non-interlaced RGB/RGBA PNGs; returns RGBA. */
export function readPng(url){
  const data=fs.readFileSync(url);let pos=8,width,height,color;const idat=[];
  while(pos<data.length){
    const n=data.readUInt32BE(pos),kind=data.toString('latin1',pos+4,pos+8),body=data.subarray(pos+8,pos+8+n);pos+=12+n;
    if(kind==='IHDR'){width=body.readUInt32BE(0);height=body.readUInt32BE(4);color=body[9];if(body[8]!==8||body[12]!==0||![2,6].includes(color))throw new Error('Unsupported PNG');}
    else if(kind==='IDAT')idat.push(body);
  }
  const bpp=color===2?3:4,stride=width*bpp,raw=zlib.inflateSync(Buffer.concat(idat)),out=new Uint8ClampedArray(width*height*4);
  let prev=new Uint8Array(stride);
  for(let y=0;y<height;y++){
    const filter=raw[y*(stride+1)],line=raw.subarray(y*(stride+1)+1,(y+1)*(stride+1)),cur=new Uint8Array(stride);
    for(let x=0;x<stride;x++){
      const a=x>=bpp?cur[x-bpp]:0,b=prev[x],c=x>=bpp?prev[x-bpp]:0;let v=line[x];
      if(filter===1)v+=a;else if(filter===2)v+=b;else if(filter===3)v+=(a+b)>>1;
      else if(filter===4){const p=a+b-c,pa=Math.abs(p-a),pb=Math.abs(p-b),pc=Math.abs(p-c);v+=pa<=pb&&pa<=pc?a:pb<=pc?b:c;}
      cur[x]=v&255;
    }
    for(let x=0;x<width;x++)for(let k=0;k<4;k++)out[(y*width+x)*4+k]=k<bpp?cur[x*bpp+k]:255;
    prev=cur;
  }
  return {width,height,data:out};
}
