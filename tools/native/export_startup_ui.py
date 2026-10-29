#!/usr/bin/env python3
"""Read the verified disc PE's front-end tables; never execute or modify it."""
from pathlib import Path
import argparse, configparser, hashlib, json, struct

root = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('exe', type=Path)
p.add_argument('--output', type=Path, default=root/'public/assets/startup-ui.json')
a = p.parse_args()
b = a.exe.read_bytes()
digest = hashlib.sha256(b).hexdigest()
assert digest == 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
pe = struct.unpack_from('<I', b, 60)[0]
count = struct.unpack_from('<H', b, pe+6)[0]
start = pe+24+struct.unpack_from('<H', b, pe+20)[0]
sections = [struct.unpack_from('<IIII', b, start+i*40+8) for i in range(count)]
def offset(va):
    for _, rva, size, raw in sections:
        relative = va-0x400000-rva
        if 0 <= relative < size:
            return raw+relative
    raise ValueError(hex(va))
def string(va):
    i = offset(va)
    return b[i:b.index(b'\0', i)].decode('cp1252')
localization_path = root/'public/assets/text/text/localize.win/denis.eng'
localization = configparser.ConfigParser(interpolation=None)
localization.read(localization_path)
def localized(raw):
    return localization['Menu'][raw[1:-1]].strip('"') if raw.startswith('#') else raw
def rows(address):
    result = []
    while True:
        values = struct.unpack_from('<13I', b, offset(address))
        if values[3] == 10:
            return result
        result.append(dict(address=hex(address), text=localized(string(values[0])),
                           scale=struct.unpack_from('<f', b, offset(address)+4)[0],
                           gapAfter=values[2]))
        address += 52
result = dict(format='kao-startup-ui-v1', sourceSha256=digest,
    localizationSha256=hashlib.sha256(localization_path.read_bytes()).hexdigest(),
    main=rows(0x4d5ff8), difficulty=rows(0x4d6168),
    splash=dict(image='images/misc/start.win/titus.bmp.png', fadeInTicks=240,
                holdTicks=121, fadeOutTicks=240, ticksPerSecond=125),
    loading=dict(text=next(localization[section]['Loading'].strip('"') for section in localization.sections() if 'Loading' in localization[section]), x=600, y=400, scale=0.6000000238418579,
                 align='right', bonusImage='images/misc/bonus.bmp.png', darkEvenRows=True),
    evidence=dict(startup='0x44c1e0', splashFade='0x44bbb0 / 0x453dd0',
                  hold='0x44bc40: timer > 120', load='0x451ed0', font='0x457bf0',
                  menu='0x4594f0; layout constants in credits.json'),
    scope='Static original tables and drawing rules, corroborated by retained native menu captures. Browser loading duration follows actual asset readiness.')
a.output.parent.mkdir(parents=True, exist_ok=True)
a.output.write_text(json.dumps(result, indent=2)+'\n')
print(a.output)
