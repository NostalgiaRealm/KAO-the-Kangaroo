#!/usr/bin/env python3
"""Execute original455200 loading and418a20 billboard geometry/pass submission.
The file reader, allocation, projection, texture leaves and draw backend are
captured hooks. Original loader, view transforms, gates, colors and UV run.
"""
import argparse,hashlib,json,struct
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_FPSW,UC_X86_REG_FPTAG
from emulate_particle_scheduler import machine

IDENTITY=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]
def packed(r):
 pos=r['position'];return struct.pack('<3fI8f8HH5H32s4I',pos[0],pos[1],-pos[2],r['difficulty'],*r['cornersRaw'],*r['uvRaw'],r['texture'],*r['unknown'][:5],r['name'].encode()[:31],*r['unknown'][5:])
def main():
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();u,put,word,ret,call=machine(binary);base=0x30020000;cursor=0;stream=b'';draws=[];views=[];states=[]
 u.reg_write(UC_X86_REG_FPSW,0);u.reg_write(UC_X86_REG_FPTAG,0xffff)
 def hook(uc,address,size,data):
  nonlocal cursor
  sp=u.reg_read(UC_X86_REG_ESP)
  if address==0x49a830:
   ptr,n=word(sp+4),word(sp+8);u.mem_write(ptr,stream[cursor:cursor+n]);cursor+=n;ret();return
  if address==0x49a540:u.mem_write(base,b'\0'*word(sp+4));ret(base);return
  if address==0x42ec60:raise RuntimeError('Original loader rejected record')
  if address==0x42cad0:ret();return
  if address==0x494f00:
   out,inp,n=word(sp+4),word(sp+8),word(sp+16)&255;v=[list(struct.unpack('<3f',u.mem_read(inp+i*16,12)))for i in range(n)];views.append(v)
   for i,xyz in enumerate(v):u.mem_write(out+i*32,struct.pack('<6f2I',*xyz,1,xyz[0],xyz[1],0,0))
   ret();return
  if address==0x30001000:states.append([word(sp+4),word(sp+8)]);ret();return
  if address==0x454550:ret(900);return
  if address==0x494c90:ret();return
  if address==0x439550:
   ptr,n=word(sp+4),word(sp+8);draws.append([{'rgba':word(ptr+i*32+24),'uv':list(struct.unpack('<2f',u.mem_read(ptr+i*32+16,8)))}for i in range(n)]);ret();return
 for address in[0x49a830,0x49a540,0x42ec60,0x42cad0,0x494f00,0x30001000,0x454550,0x494c90,0x439550]:u.hook_add(UC_HOOK_CODE,hook,begin=address,end=address)
 put(0x5ccda8,0x30001000);put(0x635728,0x30040000);u.mem_write(0x30040000,b'\0'*0x30000)
 for i in range(200):put(0x30040000+i*36+16,100+i);put(0x30040000+i*36+20,-1)
 put(0x635740,2);put(0x635744,0x30080000);put(0x30080000+0xfc,0x30090000);put(0x30090000+0x4c,0x30091000)
 u.mem_write(0x30091004,struct.pack('<3f',10,20,30));u.mem_write(0x30090010,struct.pack('<3f',110,220,330))
 manifest=json.loads(Path('public/assets/manifest.json').read_text());authored=[];inventory=[]
 for e in manifest['scenes']:
  d=json.loads((Path('public/assets')/e['url'].removeprefix('/assets/')).read_text())
  if d['billboards']:inventory.append({'scene':e['id'],'count':len(d['billboards']),'textures':[{**d['textures'][i],'index':i}for i in sorted({r['texture']for r in d['billboards']})]})
  for i,r in enumerate(d['billboards']):authored.append({'scene':e['id'],'index':i,'record':r})
 Path('evidence/native/authored-billboards-inventory.json').write_text(json.dumps({'count':len(authored),'scenes':inventory},indent=2)+'\n')
 loaded=[]
 def load(r):
  nonlocal cursor,stream
  cursor=0;stream=b'bb2d'+struct.pack('<I',1)+packed(r);call(0x455200,123)
  raw=bytes(u.mem_read(base,140));return {'vertexCount':raw[82],'orientation':raw[83],'blendMode':raw[126],'alpha':raw[125],'enabled':raw[124],'color':word(base+84),'texture':struct.unpack_from('<H',raw,80)[0],'uv':list(struct.unpack_from('<8f',raw,48)),'linked':bool(word(base+120))}
 for entry in authored:loaded.append({**entry,'native':load(entry['record'])})
 r={'name':'fixture','position':[1,2,-100],'difficulty':15,'texture':2,'cornersRaw':[-24,35.5,24,35.5,24,-35.5,-24,-35.5],'uvRaw':[250,5,5,5,5,250,250,250],'unknown':[260,65281,0,60652,236,0xffffffff,0xffffffff,0,0]}
 cases=[]
 for orientation in[0,1]:
  for blend in[0,1,2,3]:
   for alpha in[0,127,255]:
    for pass_ in[0,1]:
     cases.append({'record':{**r,'unknown':[4+(orientation<<8),blend+(alpha<<8),*r['unknown'][2:]]},'pass':pass_,'view':IDENTITY,'difficulty':2})
 for label,changes in [('pitched',{}),('near-crossing',{'position':[1,2,-16]}),('behind',{'position':[1,2,20]}),('linked',{'unknown':[*r['unknown'][:5],0,*r['unknown'][6:]]}),('packed-color',{'texture':0xbdef}),('wrong-difficulty',{'difficulty':1})]:
  cases.append({'name':label,'record':{**r,**changes},'pass':0 if label=='packed-color'else 1,'difficulty':2,'view':[1,0,0,0,0,.8,.6,0,0,-.6,.8,0,3,4,5,1]})
 for orientation in [0,1]:
  cases.append({'name':f'pc24-mixed-products-{orientation}','record':{**r,'position':[123.25,-17.125,24.75],'unknown':[4+(orientation<<8),*r['unknown'][1:]]},'pass':1,'difficulty':2,'view':[.8,.1,.6,0,-.2,.95,.05,0,-.6,-.2,.8,0,2,3,150,1]})
 for c in cases:
  load(c['record']);put(0x4d2d48,c['difficulty']);u.mem_write(0x57d728,struct.pack('<16f',*c['view']));draws.clear();views.clear();states.clear();call(0x418a20,c['pass']);c['native']={'views':views.copy(),'draws':draws.copy(),'states':states.copy()}
 result={'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':__doc__,'fpcw':'007f','nearPlane':struct.unpack('<f',u.mem_read(0x4c7134,4))[0],'loaded':loaded,'cases':cases};Path('evidence/native/authored-billboards-emulated.json').write_text(json.dumps(result,separators=(',',':'))+'\n');print('Captured',len(loaded),'original authored loads and',len(cases),'render calls')
if __name__=='__main__':main()
