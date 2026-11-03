#!/usr/bin/env python3
"""Write kao.exe's own icon as a standard .ico file.

The original ships no separate .ico: the game's icon is the RT_GROUP_ICON
resource in kao.exe (group 114), which Windows shows for the executable and its
shortcuts. This rebuilds the .ico container from that group and its RT_ICON
images. Every image is copied byte for byte; only the 16-byte directory entries
change their last field from a resource id to a file offset.
"""
import argparse, hashlib, json, struct
from pathlib import Path

RT_ICON, RT_GROUP_ICON = 3, 14


def resources(exe):
    """{type: {id: bytes}} for the first language of every resource."""
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    if exe[:2] != b'MZ' or exe[pe:pe + 4] != b'PE\0\0': raise ValueError('Not a PE file')
    sections, optional = struct.unpack_from('<H', exe, pe + 6)[0], struct.unpack_from('<H', exe, pe + 20)[0]
    magic = struct.unpack_from('<H', exe, pe + 24)[0]
    directories = pe + 24 + (96 if magic == 0x10b else 112)
    rva = struct.unpack_from('<I', exe, directories + 2 * 8)[0]
    table = pe + 24 + optional
    spans = [struct.unpack_from('<IIII', exe, table + 40 * i + 8) for i in range(sections)]

    def offset(address):
        for size, start, raw_size, raw in spans:
            if start <= address < start + max(size, raw_size): return raw + address - start
        raise ValueError(f'RVA {address:#x} is outside every section')

    root = offset(rva)

    def entries(at):
        named, ids = struct.unpack_from('<HH', exe, at + 12)
        for i in range(named + ids):
            name, target = struct.unpack_from('<II', exe, at + 16 + 8 * i)
            yield name, target

    found = {}
    for kind, types in entries(root):
        if not types & 0x80000000 or kind & 0x80000000: continue
        for name, langs in entries(root + (types & 0x7fffffff)):
            if name & 0x80000000 or not langs & 0x80000000: continue
            _, data = next(entries(root + (langs & 0x7fffffff)))
            address, size = struct.unpack_from('<II', exe, root + data)
            found.setdefault(kind, {})[name] = exe[offset(address):offset(address) + size]
    return found


def icon(exe, group=None):
    found = resources(exe)
    groups = found.get(RT_GROUP_ICON, {})
    if not groups: raise ValueError('No icon group')
    group = min(groups) if group is None else group
    data = groups[group]
    reserved, kind, count = struct.unpack_from('<HHH', data, 0)
    if reserved != 0 or kind != 1: raise ValueError('Not an icon group')
    entries = [struct.unpack_from('<BBBBHHIH', data, 6 + 14 * i) for i in range(count)]
    images = [found[RT_ICON][entry[-1]] for entry in entries]
    out, at = bytearray(struct.pack('<HHH', 0, 1, count)), 6 + 16 * count
    for (width, height, colors, zero, planes, bits, size, _), image in zip(entries, images):
        if size != len(image): raise ValueError('Icon size does not match its resource')
        out += struct.pack('<BBBBHHII', width, height, colors, zero, planes, bits, size, at); at += size
    for image in images: out += image
    return group, entries, bytes(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('exe', type=Path); ap.add_argument('--output', type=Path, required=True)
    ap.add_argument('--group', type=int)
    args = ap.parse_args()
    exe = args.exe.read_bytes(); group, entries, data = icon(exe, args.group)
    args.output.parent.mkdir(parents=True, exist_ok=True); args.output.write_bytes(data)
    print(json.dumps({'source': args.exe.name, 'sourceSha256': hashlib.sha256(exe).hexdigest(), 'group': group,
                      'images': [{'width': e[0] or 256, 'height': e[1] or 256, 'colors': e[2], 'bitCount': e[5], 'bytes': e[6], 'resource': e[7]} for e in entries],
                      'output': str(args.output), 'sha256': hashlib.sha256(data).hexdigest(), 'bytes': len(data)}))


if __name__ == '__main__': main()
