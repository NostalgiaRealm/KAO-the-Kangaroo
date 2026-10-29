#!/usr/bin/env python3
"""Bounded original translation sampler on prepared Level11/12 moving keys.

This isolates sampling arithmetic: supplied prepared tangents are rounded to
native float32 records; native track loading/tangent generation is not tested.
No Wine, process attachment, input, save or product mutation.
"""
import argparse, hashlib, json, struct
from pathlib import Path
from emulate_particle_scheduler import machine

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('exe',type=Path)
    parser.add_argument('--scene',type=Path,default=Path('.local/reference/validated-D7-wt8RR-site/assets/scenes/level.12.json'))
    parser.add_argument('--output',type=Path,default=Path('evidence/native/level12-motion-sampler.json'))
    args=parser.parse_args(); binary=args.exe.read_bytes(); scene=json.loads(args.scene.read_text())
    digest=hashlib.sha256(binary).hexdigest()
    if digest!='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754':raise ValueError('Unknown native executable')
    if scene['id'] not in ('level.11','level.12'):raise ValueError('Expected Level11 or Level12')
    u,put,word,ret,call=machine(binary);u.mem_map(0x20000000,0x10000)
    output=0x20000000; keybase=0x20000100; cases=[]
    for obj in scene['motionObjects']:
        for index,track in enumerate(obj['tracks']):
            keys=track['positionKeys']; records=[]
            for key in keys:
                native=lambda vector:[vector[0],vector[1],-vector[2]]
                values=native(key['position'])+native(key['incoming'])+native(key['outgoing'])+[key['tension'],key['continuity'],key['bias'],key['easeIn'],key['easeOut']]
                records.append(struct.pack('<i14f',key['frame'],*values))
            u.mem_write(keybase,b''.join(records))
            frames=sorted(set([0,1,track['frameCount']-1]+[key['frame'] for key in keys]+[(a['frame']+b['frame'])//2 for a,b in zip(keys,keys[1:])]))
            for frame in frames:
                for quarter in [0,1,3]:
                    call(0x44ff50,output,keybase,len(keys),frame,quarter,track['positionMode'],track['frameCount'],int(track['loop']))
                    position=list(struct.unpack('<3f',u.mem_read(output,12)));position[2]=-position[2]
                    cases.append({'object':obj['name'],'track':index,'frame':frame,'quarter':quarter,'native':position})
    result={'scope':__doc__,'binarySha256':digest,'fpcw':'007f','functions':['0044ff50','0044fc00','0044fe20','00450100'],
        'scene':str(args.scene),'sceneSha256':hashlib.sha256(args.scene.read_bytes()).hexdigest(),'cases':cases}
    args.output.write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({'output':str(args.output),'cases':len(cases)}))
if __name__=='__main__':main()
