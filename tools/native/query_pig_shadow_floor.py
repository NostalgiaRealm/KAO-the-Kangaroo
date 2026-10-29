#!/usr/bin/env python3
"""Original per-face floor query (00444990/00444b50) for the character-shadow
fixture's level.01 pig floor (owner 67094, face 3), using the same raw-map setup
as review_map_floor_queries.py. Prints the native height bits for each case."""
import json,struct
from pathlib import Path
from emulate_particle_scheduler import machine
ROOT=Path(__file__).resolve().parents[2]
f32=lambda v:struct.unpack('<f',struct.pack('<f',v))[0]
bits=lambda v:struct.unpack('<I',struct.pack('<f',v))[0]
fixture=json.loads((ROOT/'evidence/native/character-shadow-pose-emulated.json').read_text())
scene=json.loads((ROOT/'public/assets/scenes/level.01.json').read_text());data=(ROOT/'extracted/world/level.01/map-win.bin').read_bytes()
u,put,word,ret,call=machine((ROOT/'recovered-source/inputs/installed-kao.exe/kao.exe').read_bytes())
vertices,face,query,result=0x20000000,0x20080000,0x20081000,0x20082000
u.mem_map(vertices,0x100000);put(0x54dd68,query);put(0x54dd70,result)
owner=fixture['floor']['sourceOffset'];face_index=fixture['floor']['faceIndex']
flags,damage,count,n1,n2=struct.unpack_from('<5I',data,owner);vertex_offset=owner+88;face_offset=vertex_offset+count*16
raw_face=data[face_offset+face_index*32:face_offset+(face_index+1)*32];px,py,pz,d,a,b,c,e,face_type,_=struct.unpack('<4f4H2I',raw_face)
u.mem_write(vertices,data[vertex_offset:vertex_offset+count*16]);u.mem_write(face,raw_face)
entry=0x444b50 if face_type&0x40 else 0x444990;out=[]
for case in fixture['cases']:
    position=[f32(case['position'][0]),f32(case['position'][1]+10),f32(-case['position'][2])]  # floorAt(mesh.position,{above:10})
    u.mem_write(query,struct.pack('<3f',*position));put(0x54dd6c,bits(-1e30));put(0x54dd64,bits(1e30));u.mem_write(result,bytes(28))
    accepted=call(entry,face,face,0x12345678,vertices,int(py<0),0x56781234)
    out.append({'position':case['position'],'accepted':bool(accepted),'height':struct.unpack('<f',u.mem_read(0x54dd6c,4))[0] if accepted else None})
print(json.dumps({'owner':owner,'face':face_index,'entry':hex(entry),'fixtureY':fixture['floor']['y'],'native':out}))
