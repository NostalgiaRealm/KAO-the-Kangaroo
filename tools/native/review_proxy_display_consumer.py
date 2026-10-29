#!/usr/bin/env python3
"""Verify retained original display-call bytes and preserve prospective source.

Reads existing original bytes/listings only. No emulation or decompiler run.
"""
import hashlib, json, re, struct
from pathlib import Path

def sha(path): return hashlib.sha256(Path(path).read_bytes()).hexdigest()

exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe')
assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
binary=exe.read_bytes(); pe=struct.unpack_from('<I',binary,0x3c)[0]
count=struct.unpack_from('<H',binary,pe+6)[0];opt=pe+24
base=struct.unpack_from('<I',binary,opt+28)[0]
sections=opt+struct.unpack_from('<H',binary,pe+20)[0]
def read(va,size):
    rva=va-base
    for i in range(count):
        off=sections+i*40
        virtual_size,start,raw_size,raw=struct.unpack_from('<IIII',binary,off+8)
        if start<=rva and rva+size<=start+raw_size:return binary[raw+rva-start:raw+rva-start+size]
    raise ValueError(hex(va))

root=Path('recovered-source/modules/installed-kao.exe/attempt-0003/export')
functions=['004a8310','004a9f30','004aa480','004ac6e0','004ad5c0','00415ad0','00411d70','00494f00']
inputs={str(exe):sha(exe),str(Path(__file__).relative_to(Path.cwd())):sha(__file__)}
verified=[]
for name in functions:
    rows=[]
    for line in (root/'assembly'/f'{name}.asm').read_text().splitlines():
        m=re.fullmatch(r'([0-9a-f]{8})\t([0-9a-f]+)\t(.+)',line)
        if not m:continue
        address=int(m[1],16);data=bytes.fromhex(m[2]);assert read(address,len(data))==data
        rows.append({'address':m[1],'bytes':m[2],'instruction':m[3]})
    assert rows
    verified.append({'function':name,'instructions':len(rows),'bytes':sum(len(r['bytes'])//2 for r in rows)})
    for directory,suffix in [('assembly','asm'),('functions','c')]:
        path=root/directory/f'{name}.{suffix}';inputs[str(path)]=sha(path)

# Source ordinary-render sequence: callback(arg2=1), then world buffer into
# projection. Both original direct CALLs land on the same verified ILT stub.
calls=[]
for address in [0x4aa085,0x4aa5ad]:
    data=read(address,5);assert data[0]==0xe8
    target=address+5+struct.unpack('<i',data[1:])[0];assert target==0x402932
    jump=read(target,5);assert jump[0]==0xe9
    body=target+5+struct.unpack('<i',jump[1:])[0];assert body==0x494f00
    calls.append({'call':f'{address:08x}','bytes':data.hex(),'ilt':f'{target:08x}','iltBytes':jump.hex(),'body':f'{body:08x}'})

diagnostic=Path('evidence/native/proxy-display-producer-comparison-20261026.json')
report=json.loads(diagnostic.read_text());inputs[str(diagnostic)]=sha(diagnostic)
before=Path('evidence/native/proxy-display-producer-before-20261026')
snapshots={}
for path,h in report['inputs'].items():
    assert sha(path)==h,path;inputs[path]=h
    if path.startswith('src/'):
        target=before/path;target.parent.mkdir(parents=True,exist_ok=True)
        with target.open('xb') as handle:handle.write(Path(path).read_bytes())
        assert sha(target)==h;snapshots[path]={'path':str(target),'sha256':h};inputs[str(target)]=h

out={
 'schema':1,'scope':__doc__,'status':'Source consumer chain verified; no original projected execution or GPU measurement.',
 'verifiedOriginal':verified,'counts':{'functions':len(verified),'instructions':sum(r['instructions']for r in verified),'bytes':sum(r['bytes']for r in verified)},'projectionCalls':calls,
 'callerFacts':[
  '004a9f30 first ordinary pass checks visibility+5c, calls owner+20(owner,1), then for negative explosion tick+6c and cleardeformflag10 passes worldvertices+38/count+44 to00494f00 with view0057d728.',
  '004aa480 repeats this per-owner path. Projected32-byte records+3c become model+18 for drawing; alpha pass reuses them.',
  '004ad5c0 installs004ac6e0 for animated proxies;004ac6e0 selects output buffer through00415ad0, invokes4136d0/413360, and clears the world output binding afterwards.',
  '004a8310 initializes owner+6c to-1 and type6 immutable authored transform. Source tasciag1 andkladka_1 flags0x11000f select ordinary nonvehicle/nondeforming visible content; their initialization scripts play motion0.',
  '00494f00 assembly rounds separate view components in X-product+Z-product+Y-product+translation order, then applies reciprocal/projected viewport constants. The decompiler expression order is not an arithmetic oracle.'
 ],
 'sourceSnapshots':snapshots,
 'limitations':[
  'The producer diagnostic materializes local+owner positions on CPU only; Three uses a fused model-view matrix on GPU.',
  'No source display-path evidence justifies replacing GPU projection, clipping, aspect adaptation, color policy or frame scheduling.',
  'No visible pixel error, original camera state or live draw was measured. A source-conformance producer change requires a separate prospective review and focused GPU integration check.'
 ],'inputs':inputs}
output=Path('evidence/native/proxy-display-consumer-source-review-20261026.json')
with output.open('x')as handle:json.dump(out,handle,indent=2);handle.write('\n')
print(json.dumps({'output':str(output),'sha256':sha(output),'counts':out['counts'],'snapshots':len(snapshots)}))
