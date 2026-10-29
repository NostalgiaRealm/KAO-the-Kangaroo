#!/usr/bin/env python3
"""Read-only verification of existing normal BMP→PNG sky-sprite conversions."""
import hashlib,json
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parents[1]
names=set()
for path in (root/'public/assets/scenes').rglob('*.json'):
 for key,value in json.loads(path.read_text()).get('config',{}).items():
  if key.startswith('moon')and key.endswith('.texture'):names.add(value.lower())
rows=[]
for name in sorted(names):
 source=root/f'extracted/misc/sky/{name}.bmp';prepared=root/f'public/assets/images/misc/sky/{name}.bmp.png';original=Image.open(source).convert('RGBA');converted=Image.open(prepared).convert('RGBA')
 rows.append({'source':str(source.relative_to(root)),'prepared':str(prepared.relative_to(root)),'size':list(original.size),'sourceSha256':hashlib.sha256(source.read_bytes()).hexdigest(),'preparedSha256':hashlib.sha256(prepared.read_bytes()).hexdigest(),'rgbaPixelsIdentical':original.tobytes()==converted.tobytes()})
print(json.dumps(rows))
