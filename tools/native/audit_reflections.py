#!/usr/bin/env python3
"""Read-only reflective polygon inventory and original444650 pickup probes.
Static vertices/planes are original parsed values in original object/face
order. Source broadphase grids are bypassed by the original no-grid flag;
object materialization callback is inert because vertices are already loaded.
"""
import sys,json,hashlib,struct,collections
from pathlib import Path
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools'))
from kao_formats import read_level
from emulate_particle_scheduler import machine

def polygons(part):
 first={}
 for i,fi in enumerate(part['faceIndices']):first.setdefault(fi,i)
 return[{'index':fi,'type':part['typesRaw'][i],'plane':part['planes'][i],'indices':list(reversed(part['polygons'][fi]))}for fi,i in first.items()]
def probe_scene(binary,parts,points):
 u,put,word,ret,call=machine(binary);base=0x33000000;u.mem_map(base,0x2000000);cursor=base+len(parts)*512
 callback=0x30001000;u.mem_write(callback,b'\xc3');put(0x635738,len(parts));put(0x63573c,base);face_ids={}
 for index,part in enumerate(parts):
  row=base+index*512;bounds=part['bounds'];lo,hi=bounds['min'],bounds['max'];u.mem_write(row+4,struct.pack('<6f',lo[0],lo[1],-hi[2],hi[0],hi[1],-lo[2]));put(row,part.get('runtimeFlags',0));put(row+32,callback);put(row+0x1bc,1)
  put(row+0x38,cursor);p=part['positions']
  for i in range(0,len(p),3):u.mem_write(cursor,struct.pack('<4f',p[i],p[i+1],-p[i+2],0));cursor+=16
  faces=polygons(part);put(row+0x4c,cursor);put(row+0x58,len(faces))
  for face in faces:
   a,b,c,d=face['plane'];indices=face['indices']+[0]*(4-len(face['indices']));u.mem_write(cursor,struct.pack('<4f4H2I',a,b,-c,d,*indices,face['type'],0xffffffff));face_ids[cursor]={'object':part['sourceOffset'],'face':face['index']};cursor+=32
 result=[]
 for point in points:
  p=point['position'];u.mem_write(0x30002000,struct.pack('<3f',p[0],p[1],-p[2]));hit=bool(call(0x444650,0x30002000));out=struct.unpack('<3f',u.mem_read(0x30002000,12));descriptor=word(0x54dd70);face=word(descriptor+16)
  result.append({**point,'hit':hit,'planeHeight':out[1] if hit else None,**(face_ids.get(face,{})if hit else{})})
 return result

def boundary_cases(binary):
 def surface(height,kind='quad',flags=0x2000,normal=1,owner_flags=0):
  points=[[-10,height,10],[-10,height,-10],[10,height,-10],[10,height,10]]
  ids=list(range(4 if kind=='quad'else 3))
  if normal<0:ids.reverse()
  return{'sourceOffset':int(height*100+10000),'bounds':{'min':[-10,height,-10],'max':[10,height,10]},'positions':sum(points,[]),'faceIndices':[0],
   'typesRaw':[flags|(0x40 if kind=='quad'else 0)],'planes':[[0,normal,0,-height*normal]],'polygons':[list(reversed(ids))],'runtimeFlags':owner_flags}
 specs=[
  ('first-low-reflective-before-high',[surface(10),surface(20)],30),
  ('first-high-reflective-before-low',[surface(20),surface(10)],30),
  ('opaque-occluder-ignored',[surface(20,flags=0),surface(10)],30),
  ('owner-disabled-hidden-ignored',[surface(10,owner_flags=0x61)],30),
  ('quad-equal-query-rejected',[surface(10)],10),
  ('triangle-equal-query-accepted',[surface(10,'triangle')],10),
  ('excluded-face-4000',[surface(10,flags=0x6000)],30),
  ('negative-normal-quad',[surface(10,normal=-1)],30),
  ('negative-normal-triangle',[surface(10,'triangle',normal=-1)],30),
  ('minimum-height-sentinel',[surface(-999999)],30),
 ]
 return[{'name':name,'queryY':y,'parts':parts,'native':probe_scene(binary,parts,[{'position':[0,y,0]}])[0]}for name,parts,y in specs]

def main():
 import argparse
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);args=p.parse_args();binary=args.exe.read_bytes();rows=[]
 for path in sorted((ROOT/'extracted/world').glob('*/map-win.bin')):
  raw=path.read_bytes();data=read_level(raw,str(path.relative_to(ROOT)));owners=[]
  for part in data['collisions']:
   faces=[face for face in polygons(part)if face['type']&0x2000]
   if not faces:continue
   eligible=[face for face in faces if not(face['type']&0x4000)and abs(face['plane'][1])>1e-5]
   blocks=[{'texture':data['textures'][block['texture']]['name'],'pass':block['displayPass'],'blendMode':block['blendMode'],'alphaValues':sorted(set(block['alphaBytes'])),'doubleSided':block['doubleSided']}for block in data['meshes']if block['sourceOffset']==part['sourceOffset']]
   owners.append({'name':part['name'],'kind':part['kind'],'sourceOffset':part['sourceOffset'],'bounds':part['bounds'],'polygonCount':len(faces),'probeEligibleCount':len(eligible),'nonHorizontalCount':sum(abs(face['plane'][0])+abs(face['plane'][2])>0 for face in eligible),'minNormalY':min(face['plane'][1]for face in faces),'maxNormalY':max(face['plane'][1]for face in faces),'faces':faces,'displayBlocks':blocks})
  if not owners:continue
  points=[{'pickupIndex':i,'type':item['type'],'difficulty':item['difficulty'],'position':item['position']}for i,item in enumerate(data['bonuses'])]
  probes=probe_scene(binary,[part for part in data['collisions']if part['kind']=='static'],points)
  rows.append({'scene':path.parent.name,'sourceSha256':hashlib.sha256(raw).hexdigest(),'owners':owners,'pickupProbes':probes})
 out={'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':__doc__,'fpcw':'007f','boundaryCases':boundary_cases(binary),'maps':rows,'summary':[{'scene':row['scene'],'owners':len(row['owners']),'reflectivePolygons':sum(o['polygonCount']for o in row['owners']),'eligiblePolygons':sum(o['probeEligibleCount']for o in row['owners']),'pickupProbes':len(row['pickupProbes']),'reflectedPickups':sum(p['hit']for p in row['pickupProbes'])}for row in rows]}
 (ROOT/'evidence/native/reflection-audit.json').write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out['summary'],indent=2))
if __name__=='__main__':main()
