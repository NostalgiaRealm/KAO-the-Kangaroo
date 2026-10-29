#!/usr/bin/env python3
"""Read literal PE constants without executing or changing the original."""
import struct,sys
from pathlib import Path
p=Path(sys.argv[1]).read_bytes();pe=struct.unpack_from('<I',p,60)[0]
sections=[struct.unpack_from('<IIII',p,pe+24+struct.unpack_from('<H',p,pe+20)[0]+i*40+8) for i in range(struct.unpack_from('<H',p,pe+6)[0])]
for item in sys.argv[2:]:
 a,fmt=item.split(':');a=int(a,16)
 for _,r,s,o in sections:
  if 0<=a-0x400000-r<s:
   print(hex(a),fmt,struct.unpack_from('<'+fmt,p,o+a-0x400000-r)[0]);break
