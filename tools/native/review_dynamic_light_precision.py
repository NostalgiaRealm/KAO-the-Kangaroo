#!/usr/bin/env python3
"""Source-instruction light rounding probes; no original or port changes."""
import argparse, hashlib, json, math, random, struct
from pathlib import Path
from emulate_dynamic_lights import run

f = lambda x: struct.unpack('<f', struct.pack('<f', x))[0]

def fixtures():
    rng = random.Random(0x499be0)
    cases = []
    for index, radius in enumerate([100, 300, 700, 1250, 173.125, 63.5, 4096, 10000]):
        origin = [f(rng.uniform(-10000, 10000)) for _ in range(3)]
        colors = [400, 256, 168] if index % 2 == 0 else [255, 127, 64]
        vertices = []
        for sample in range(160):
            # Deliberately probe an integer-byte boundary rather than spend
            # thousands of calls sampling values far from any visible change.
            channel = sample % 3
            contribution = rng.randrange(1, colors[channel])
            distance = f(radius * (1 - contribution / colors[channel]))
            direction = [rng.uniform(-1, 1) for _ in range(3)]
            norm = math.sqrt(sum(x*x for x in direction))
            position = [f(o + d * distance / norm) for o, d in zip(origin, direction)]
            vertices.append({'position': position, 'rgb': [3, 7, 11]})
        cases.append({'name': f'byte-boundary-{index}', 'bounds': [-30000]*3+[30000]*3,
                      'vertices': vertices, 'lights': [{'position': origin, 'radius': f(radius), 'color': colors}]})
    return cases

def main():
    p = argparse.ArgumentParser(); p.add_argument('exe', type=Path); p.add_argument('--output', required=True, type=Path)
    a = p.parse_args(); binary = a.exe.read_bytes()
    expected = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
    assert hashlib.sha256(binary).hexdigest() == expected
    cases = fixtures()
    for case in cases: case['nativeRGB'] = run(binary, case)
    report = {'schema': 1, 'scope': 'Controlled original instruction execution at gameplay PC24; not a native screenshot or campaign check',
              'inputSha256': expected, 'fpcw': '0x007f', 'functions': ['00499a60', '00499be0', '004b3040'],
              'toolSha256': hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
              'harnessSha256': hashlib.sha256(Path(__file__).with_name('emulate_dynamic_lights.py').read_bytes()).hexdigest(),
              'cases': cases}
    with a.output.open('x') as out: json.dump(report, out, indent=2); out.write('\n')
    print(json.dumps({'cases': len(cases), 'vertices': sum(len(c['vertices']) for c in cases), 'output': str(a.output)}))

if __name__ == '__main__': main()
