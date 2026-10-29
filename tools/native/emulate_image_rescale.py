#!/usr/bin/env python3
"""Original 004479d0 image rescale (32-bit source path) on shipped full-screen art.

004538e0 (Titus/X-Ray/scr images), 00451ed0 (loading screens) and 004ad790
(world map) all resize their source into the 640x480 screen buffer with
004479d0 before the back-buffer copy 004471e0. The unchanged executable runs in
Unicorn at FPCW 0x007f; the routine calls only __ftol. Outputs are recorded as
SHA-256 of the RGB bytes for the shipped art, and in full for small random cases.
"""
import argparse,hashlib,json,random,struct,zlib
from pathlib import Path
import numpy as np
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_EIP,UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

ROOT=Path(__file__).resolve().parents[2]
EXE=ROOT/'recovered-source/inputs/installed-kao.exe/kao.exe'
ART={'map-locked':'images/misc/worldmap.win/01.tga.png','map-unlocked':'images/misc/worldmap.win/02.tga.png','map-selected':'images/misc/worldmap.win/03.tga.png',
     'titus':'images/misc/start.win/titus.bmp.png','loading-level.01':'images/world/level.01/loading.bmp.png','loading-bonus':'images/misc/bonus.bmp.png'}

def png(path):
    data=Path(path).read_bytes();assert data[:8]==b'\x89PNG\r\n\x1a\n'
    pos=8;idat=b'';w=h=None
    while pos<len(data):
        n=struct.unpack('>I',data[pos:pos+4])[0];kind=data[pos+4:pos+8];body=data[pos+8:pos+8+n];pos+=12+n
        if kind==b'IHDR':w,h,depth,color,_,_,interlace=struct.unpack('>IIBBBBB',body);assert depth==8 and interlace==0 and color in (2,6)
        elif kind==b'IDAT':idat+=body
    bpp=3 if color==2 else 4;raw=zlib.decompress(idat);stride=w*bpp;out=np.zeros((h,stride),np.uint8);prev=np.zeros(stride,np.int32)
    for y in range(h):
        f=raw[y*(stride+1)];line=np.frombuffer(raw[y*(stride+1)+1:(y+1)*(stride+1)],np.uint8).astype(np.int32);cur=np.zeros(stride,np.int32)
        for x in range(stride):
            a=cur[x-bpp] if x>=bpp else 0;b=prev[x];c=prev[x-bpp] if x>=bpp else 0
            if f==0:v=line[x]
            elif f==1:v=line[x]+a
            elif f==2:v=line[x]+b
            elif f==3:v=line[x]+((a+b)>>1)
            else:
                p=a+b-c;pa,pb,pc=abs(p-a),abs(p-b),abs(p-c);v=line[x]+(a if pa<=pb and pa<=pc else b if pb<=pc else c)
            cur[x]=v&255
        out[y]=cur;prev=cur
    img=out.reshape(h,w,bpp)
    if bpp==3:img=np.concatenate([img,np.full((h,w,1),255,np.uint8)],axis=2)
    return img

class Rescaler:
    def __init__(self,binary):
        self.u,self.put,_,_,_=machine(binary);self.src,self.dst=0x31000000,0x33000000
        self.u.mem_map(self.src,0x2000000);self.u.mem_map(self.dst,0x2000000)
    def __call__(self,rgba,dw,dh):
        h,w,_=rgba.shape;self.u.mem_write(self.src,np.ascontiguousarray(rgba[...,[2,1,0,3]]).tobytes())
        self.u.mem_write(self.dst,bytes(dw*dh*4));self.u.reg_write(UC_X86_REG_FPCW,0x007f)
        sp=0x10000000+0xff000;self.put(sp,0x30000000,self.dst,dw,dh,self.src,0,w,h);self.u.reg_write(UC_X86_REG_ESP,sp)
        self.u.emu_start(0x4479d0,0x30000000,timeout=0,count=0);assert self.u.reg_read(UC_X86_REG_EIP)==0x30000000
        return np.frombuffer(bytes(self.u.mem_read(self.dst,dw*dh*4)),np.uint8).reshape(dh,dw,4)[...,[2,1,0]]

def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out',default=str(ROOT/'evidence/native/image-rescale-emulated.json'))
    ap.add_argument('--save-art',help='Optional directory for the rescaled shipped art as .npy')
    a=ap.parse_args();binary=EXE.read_bytes();scale=Rescaler(binary);art={}
    for name,rel in ART.items():
        src=png(ROOT/'public/assets'/rel);out=scale(src,640,480)
        art[name]={'source':'public/assets/'+rel,'sourceSize':[src.shape[1],src.shape[0]],'size':[640,480],'rgbSha256':hashlib.sha256(out.tobytes()).hexdigest()}
        if a.save_art:Path(a.save_art).mkdir(parents=True,exist_ok=True);np.save(Path(a.save_art)/f'{name}.npy',out)
    r=random.Random(20261028);cases=[]
    for i in range(24):
        sw,sh=r.randint(1,9),r.randint(1,9);dw,dh=r.randint(1,12),r.randint(1,12)
        if i<4:sw,sh,dw,dh=[(4,3,4,3),(5,4,10,8),(9,7,3,2),(1,1,3,2)][i]
        src=np.array([[[r.randint(0,255) for _ in range(3)]+[255] for _ in range(sw)] for _ in range(sh)],np.uint8)
        cases.append({'source':src[...,:3].tolist(),'size':[dw,dh],'native':scale(src,dw,dh).tolist()})
    report={'format':'kao-image-rescale-emulation-v1','binarySha256':hashlib.sha256(binary).hexdigest(),'function':'0x4479d0','fpcw':'0x007f',
            'tool':'tools/native/emulate_image_rescale.py','art':art,'cases':cases}
    Path(a.out).write_text(json.dumps(report,separators=(',',':'))+'\n');print(json.dumps(art,indent=1))

if __name__=='__main__':main()
