#!/usr/bin/env python3
"""Read-only extraction of Kao's event DSL registration tables from shipped PE."""
import argparse
import hashlib
import json
from pathlib import Path
import struct

parser = argparse.ArgumentParser()
parser.add_argument('exe', type=Path)
parser.add_argument('--out', type=Path, default=Path('evidence/native/script-functions.json'))
args = parser.parse_args()
data = args.exe.read_bytes()
pe = struct.unpack_from('<I', data, 0x3c)[0]
count = struct.unpack_from('<H', data, pe + 6)[0]
optional_size = struct.unpack_from('<H', data, pe + 20)[0]
sections = [struct.unpack_from('<IIII', data, pe + 24 + optional_size + i * 40 + 8) for i in range(count)]

def offset(va):
    for _, rva, size, raw in sections:
        relative = va - 0x400000 - rva
        if 0 <= relative < size:
            return raw + relative
    raise ValueError(f'unmapped VA {va:#x}')

def u32(va):
    return struct.unpack_from('<I', data, offset(va))[0]

def string(va):
    start = offset(va)
    return data[start:data.index(0, start)].decode('ascii')

def target(va):
    if not va:
        return None
    at = offset(va)
    if data[at] == 0xe9:
        return va + 5 + struct.unpack_from('<i', data, at + 1)[0]
    return va

types = []
for va in range(0x4d1408, 0x4d1498, 12):
    types.append({'id': u32(va+4), 'prefix': string(u32(va)), 'resolver': target(u32(va+8))})

def functions(base, count):
    result = []
    for i in range(count):
        va = base + 12 * i
        signature, name, thunk = (u32(va + j * 4) for j in range(3))
        type_id, argc, a1, a2 = signature.to_bytes(4, 'little')
        result.append({'tableIndex': i, 'tableAddress': va, 'signature': signature,
                       'targetType': type_id, 'targetPrefix': types[type_id]['prefix'],
                       'name': string(name), 'arguments': [a1, a2][:argc],
                       'thunk': thunk, 'handler': target(thunk)})
    return result

directives = []
for va in range(0x4d0c80, 0x4d0d40, 16):
    directives.append({'name': string(u32(va)), 'length': u32(va+4),
                       'kind': u32(va+8), 'noParameters': bool(u32(va+12))})
skills = [{'name': string(u32(0x4d1498 + i*8)), 'mask': u32(0x4d149c+i*8)} for i in range(4)]
result = {'binarySha256': hashlib.sha256(data).hexdigest(), 'format': 'absolute PE virtual addresses as integers',
          'sourceFunctions': {'resolveSymbol': 0x441100, 'parseDirective': 0x441960, 'parseSkill': 0x441a90,
                              'parseFile': 0x441df0, 'parseActions': 0x4423c0, 'evaluate': 0x4429a0,
                              'dispatchQueue': 0x443150},
          'types': types, 'directives': directives, 'skillAliases': skills,
          'conditions': functions(0x4d0d40, 49), 'actions': functions(0x4d0f90, 95)}
args.out.parent.mkdir(parents=True, exist_ok=True)
args.out.write_text(json.dumps(result, indent=2) + '\n')
print(f'{args.out}: {len(result["conditions"])} conditions, {len(result["actions"])} actions')
