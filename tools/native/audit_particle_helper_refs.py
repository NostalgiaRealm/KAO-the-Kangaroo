#!/usr/bin/env python3
"""Cross-check references to two retained creator helpers missed by function analysis."""
import argparse,hashlib,json,struct
from pathlib import Path
import pefile

def run(binary,target):
 pe=pefile.PE(data=binary);base=pe.OPTIONAL_HEADER.ImageBase;aliases={target};refs=[]
 while True:
  old=len(aliases)
  for section in pe.sections:
   if not section.Characteristics&0x20000000:continue
   data=section.get_data();start=base+section.VirtualAddress
   for i in range(len(data)-4):
    if data[i]==0xe9 and(start+i+5+struct.unpack_from('<i',data,i+1)[0])&0xffffffff in aliases:aliases.add(start+i)
  if old==len(aliases):break
 for section in pe.sections:
  data=section.get_data();start=base+section.VirtualAddress
  for i in range(len(data)-4):
   destination=(start+i+5+struct.unpack_from('<i',data,i+1)[0])&0xffffffff
   if section.Characteristics&0x20000000 and data[i] in[0xe8,0xe9] and destination in aliases and start+i not in aliases:refs.append({'from':hex(start+i),'to':hex(destination),'kind':'call' if data[i]==0xe8 else'jump'})
 pointers=[]
 for a in aliases:
  for section in pe.sections:
   data=section.get_data();start=base+section.VirtualAddress;needle=struct.pack('<I',a);i=data.find(needle)
   while i>=0:pointers.append({'from':hex(start+i),'to':hex(a)});i=data.find(needle,i+1)
 return{'target':hex(target),'aliases':[hex(v)for v in sorted(aliases)],'directBranchReferences':refs,'absolutePointerOccurrences':pointers}
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('exe',type=Path);a=p.parse_args();binary=a.exe.read_bytes();rows=[run(binary,v)for v in[0x41b2b0,0x46d550]]
 Path('evidence/native/particle-orphan-helper-references.json').write_text(json.dumps({'binarySha256':hashlib.sha256(binary).hexdigest(),'scope':'Bytewise E8/E9 scan in all executable sections, recursively follows direct jump thunks, and exact DWORD target bytes in all PE sections. Absence does not prove arbitrary computed calls impossible.','helpers':rows},indent=2)+'\n');print(rows)
