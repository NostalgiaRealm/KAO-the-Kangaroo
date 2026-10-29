/** Original49ffc0 grid and4a0470 wave/UV generation. Coordinates here are
 * native XYZ; the renderer reflects Z exactly once. */
const f=Math.fround;
const numeric=(p,k,d)=>f(p[k]===undefined?d:Number.parseFloat(p[k]));
const vector=(p,k)=>String(p[k]??'0,0,0').split(',').map(v=>f(Number(v)));
export function nativeSeaDescriptor(properties={}){
 const rgb=String(properties['sea.color']??'53,135,244').split(',').map(Number);
 return {enabled:!['0','false','f'].includes(String(properties['sea.enable']??0).toLowerCase()),
  point1:vector(properties,'sea.point1'),point2:vector(properties,'sea.point2'),
  uTile:numeric(properties,'sea.utile',.5),vTile:numeric(properties,'sea.vtile',.3),
  alpha:Math.trunc(numeric(properties,'sea.alpha',200)),color:(0xff000000|rgb[0]<<16|rgb[1]<<8|rgb[2])>>>0,
  texture:String(properties['sea.texname']??'722').toLowerCase()};
}
const length=p=>f(Math.sqrt(f(f(f(p[2]*p[2])+f(p[1]*p[1]))+f(p[0]*p[0]))));
export function nativeSeaGrid({enabled=true,point1,point2,alpha=200,color=0xff3587f4}){
 if(!enabled)return {columns:0,rows:0,vertices:[]};
 point1=point1.map(f);point2=point2.map(f);
 let u=point2.map((v,i)=>f(v-point1[i])),columns=16;const distance=length(u);
 if(distance>=1){const multiplier=f(1024/distance);u=u.map(v=>f(v*multiplier));columns=(Math.trunc(f(distance+1024))>>10)+16;}
 else u=[1,0,0];
 //466840 quarter-turn preserves Y, including the authored sloping level29.
 const v=[u[2],u[1],-u[0]],vertices=[];
 for(let row=-8;row<=8;row++)for(let col=0;col<=columns;col++){
  const position=u.map((n,i)=>f(f(f(n*(col-8))+point1[i])+f(v[i]*row)));
  const d=col<8?length(position.map((n,i)=>f(n-point1[i]))):col>columns-7?length(position.map((n,i)=>f(n-point2[i]))):Math.abs(row)*1024;
  const opacity=Math.max(0,Math.min(255,Math.trunc(f(f(1-f(d/8192))*alpha))));
  vertices.push({position,color:((opacity<<24)|(color&0xffffff))>>>0});
 }
 return {columns,rows:16,vertices};
}
export function nativeSeaQuads(grid,{uTile=.5,vTile=.3}={}){
 const quads=[];uTile=f(uTile);vTile=f(vTile);
 for(let row=0;row<grid.rows;row++)for(let col=0;col<grid.columns;col++){
  const a=row*(grid.columns+1)+col,indices=[a,a+1,a+grid.columns+2,a+grid.columns+1];
  if(!indices.some(i=>(grid.vertices[i].color>>>24)!==0))continue;
  const x=f(col*uTile),x2=f((col+1)*uTile),y=f(row*vTile),y2=f((row+1)*vTile),ox=Math.floor(Math.min(x,x2)),oy=Math.floor(Math.min(y,y2));
  quads.push(indices.map((index,i)=>({index,uv:[f((i===0||i===3?x:x2)-ox),f((i<2?y:y2)-oy)],color:grid.vertices[index].color})));
 }
 return quads;
}
export function nativeSeaWave(tick){
 const q=Math.imul(tick,25)&8191;
 const sin=!(q&2047)?[0,1,0,-1][q>>>11]:f(Math.sin(q*.0007669904152862728));
 return f(sin*10);
}
