#!/usr/bin/env python3
"""Menu-only original32 renderer observation; no process-memory writes.

Only Escape passes startup. Never selects a menu item or enters gameplay.
All clone saves/configuration and four drive links are restored after the
identity-checked owned game exits. Original files remain read-only.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import signal
import struct
import sys
import time

import pefile
from PIL import Image
from Xlib import X, XK, display
from Xlib.ext import xtest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.reference_runtime import PREFIX, GAME_REL, LOGS, launch
from tools.native.capture_player_controls import OwnedWindow, process_identity, verify_sources, color_log_proof

RENDERER_SHA = '7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f'
GAME_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
sha = lambda b: hashlib.sha256(b).hexdigest()


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--label', required=True)
    ap.add_argument('--model-light-table', action='store_true', help='Also read the initialized 512-float model shade table without changing game memory')
    a = ap.parse_args()
    if not re.fullmatch(r'keyed-renderer32-[a-z0-9-]+', a.label):
        ap.error('Use a fresh keyed-renderer32-<label>')
    game = PREFIX / GAME_REL
    assert game.is_dir(), 'Existing configured disposable clone required'
    assert sha((game / 'kao.exe').read_bytes()) == GAME_SHA
    dll = game / 'rdx6f.dll'
    assert sha(dll.read_bytes()) == RENDERER_SHA
    assert re.search(r'^\s*BPP\s*=\s*32\s*$', (game / 'kao.ini').read_text(), re.M)
    protected = verify_sources()
    assert protected['allUnchanged']
    def find_pid():
        matches = []
        for p in Path('/proc').glob('[0-9]*'):
            try:
                if (p / 'cmdline').read_bytes().split(b'\0')[0] == str(game / 'kao.exe').encode():
                    matches.append(int(p.name))
            except OSError:
                pass
        assert len(matches) <= 1, 'Multiple exact clone processes'
        return matches[0] if matches else None
    assert find_pid() is None, 'Refusing an existing clone process'
    out = ROOT / 'evidence/reference' / a.label
    out.mkdir(exist_ok=False)
    backup = ROOT / '.local/reference' / (a.label + '-backup')
    backup.mkdir(exist_ok=False)
    paths = [*game.glob('*.sav'), game / 'kao.ini', game / 'kao.set']
    original = {p.name: p.read_bytes() for p in paths if p.is_file()}
    for name, data in original.items():
        (backup / name).write_bytes(data)
    links = {name: os.readlink(PREFIX / 'dosdevices' / name) for name in ('e:', 'f:', 'e::', 'f::')}
    report = {'scope': __doc__, 'label': a.label, 'toolSha256': sha(Path(__file__).read_bytes()),
              'gameSha256': GAME_SHA, 'rendererSha256': RENDERER_SHA,
              'protectedBefore': protected, 'cloneBefore': {n: sha(b) for n, b in original.items()},
              'driveLinksBefore': links, 'keys': [], 'samples': [], 'startedUnix': time.time(),
              'nativeMemoryWrites': False, 'menuSelections': False, 'status': 'started'}
    pid = fd = owned = process = None
    def identity():
        current = process_identity(pid)
        if process is not None:
            assert current == process, 'Owned PID identity changed'
        return current
    def read(addr, size):
        value = os.pread(fd, size, addr)
        assert len(value) == size, f'Short process read at {addr:x}'
        return value
    def u(addr):
        return struct.unpack('<I', read(addr, 4))[0]
    def sample():
        identity()
        return {'wall': time.time(), 'scene': read(0x55a888, 64).split(b'\0')[0].decode('ascii', errors='replace'),
                'tick': u(0x557d3c), 'menu': u(0x55ace8), 'playing': u(0x55b07c),
                'mode': [u(x) for x in (0x4d344c, 0x4d3450, 0x4d3454)]}
    try:
        disc = ROOT / '.local/reference/disc-files'
        assert (disc / 'data').is_dir()
        for name in ('e:', 'f:'):
            p = PREFIX / 'dosdevices' / name
            p.unlink()
            p.symlink_to(disc)
        os.environ['DXVK_CONFIG'] = 'dxvk.maxFrameRate = 30'
        launch(a.label, False, desktop='640x480')
        deadline = time.monotonic() + 25
        while not pid and time.monotonic() < deadline:
            pid = find_pid()
            if not pid: time.sleep(.05)
        assert pid, 'Owned game did not start'
        process = identity()
        report['process'] = process
        fd = os.open(f'/proc/{pid}/mem', os.O_RDONLY)
        d = display.Display()
        try:
            while not owned and time.monotonic() < deadline:
                prop = d.screen().root.get_full_property(d.intern_atom('_NET_CLIENT_LIST'), X.AnyPropertyType)
                for wid in prop.value if prop else []:
                    w = d.create_resource_object('window', int(wid))
                    if str(w.get_wm_name()).startswith('KAOReference'):
                        try: owned = OwnedWindow(int(wid)); break
                        except RuntimeError: pass
                if not owned: time.sleep(.05)
        finally:
            d.close()
        assert owned, 'Owned active 640x480 reference window unavailable'
        report['window'] = owned.inspect()
        deadline = time.monotonic() + 70
        next_escape = time.monotonic() + 1
        while time.monotonic() < deadline:
            owned.inspect()
            row = sample()
            report['samples'].append(row)
            if row['scene'] == 'menu' and row['menu']:
                assert row['mode'] == [640, 480, 32]
                break
            assert not row['scene'].startswith(('level.', 'bonus.', 'boss.')), 'Unexpected gameplay scene'
            if time.monotonic() >= next_escape:
                key = owned.d.keysym_to_keycode(XK.string_to_keysym('Escape'))
                assert key
                assert not (owned.d.query_keymap()[key // 8] & (1 << (key % 8))), 'Escape already held'
                try:
                    identity(); owned.inspect()
                    xtest.fake_input(owned.d, X.KeyPress, key); owned.d.sync(); time.sleep(.08)
                finally:
                    xtest.fake_input(owned.d, X.KeyRelease, key); owned.d.sync()
                report['keys'].append({'key': 'Escape', 'wall': time.time()})
                next_escape = time.monotonic() + .8
            time.sleep(.1)
        else:
            raise RuntimeError('Startup did not reach menu within70seconds')
        time.sleep(.5)
        row = sample()
        assert row['scene'] == 'menu' and row['menu'] and row['mode'] == [640, 480, 32]
        maps = Path(f'/proc/{pid}/maps').read_text()
        (out / 'maps.txt').write_text(maps)
        candidates = set()
        for line in maps.splitlines():
            if 'rdx6f.dll' not in line.lower(): continue
            fields = line.split()
            candidates.add(int(fields[0].split('-')[0], 16) - int(fields[2], 16))
        bases = []
        for base in candidates:
            try:
                if read(base, 2) == b'MZ': bases.append(base)
            except OSError: pass
        assert len(bases) == 1, f'Cannot identify unique renderer PE base: {bases}'
        base = bases[0]
        pe = pefile.PE(str(dll))
        assert u(base + 0x3c) == pe.DOS_HEADER.e_lfanew
        assert u(base + pe.DOS_HEADER.e_lfanew) == 0x4550
        pe.relocate_image(base)
        mapped = pe.get_memory_mapped_image()
        code = []
        for offset, count in ((0x5680, 0x6e), (0x5d50, 0x182), (0x7070, 0x98)):
            actual = read(base + offset, count)
            assert actual == mapped[offset:offset+count], f'Renderer code differs at RVA{offset:x}'
            code.append({'rva': hex(offset), 'bytes': count, 'sha256': sha(actual), 'matchesRelocatedOriginal': True})
        idx = u(base + 0x25cbc)
        assert idx < 16, 'Unexpected selected device index'
        record = base + 0x25e20 + idx * 0x2fc4
        flag_addr = record + 0x2fb4
        assert flag_addr == base + 0x28dd4 + idx * 0x2fc4
        formats = []
        for mode in range(3):
            raw = read(base + 0x25d34 + mode * 32, 32)
            fields = dict(zip(('size', 'flags', 'fourCC', 'rgbBitCount', 'rMask', 'gMask', 'bMask', 'alphaMask'), struct.unpack('<8I', raw)))
            assert fields['size'] == 32
            packing = struct.unpack('<9I', read(base + 0x25da0 + mode * 36, 36))
            formats.append({'mode': mode, 'rva': hex(0x25d34+mode*32), 'rawHex': raw.hex(),
                            'surfacePixelFormat': fields, 'packing': {'bitCount': packing[0], 'shifts': list(packing[1:5]), 'widths': list(packing[5:9])}})
        tex = read(base + 0x31d30, 1024 * 0x234)
        active = []
        for handle in range(1, 1024):
            off = handle * 0x234
            if struct.unpack_from('<I', tex, off + 0x14)[0] == 0: continue
            fields = struct.unpack_from('<10I', tex, off)
            if fields[4] == 1:
                active.append({'handle': handle, 'surfacePointer': hex(fields[0]), 'texturePointer': hex(fields[1]),
                               'mode': fields[4], 'active': fields[5], 'width': fields[6], 'height': fields[7],
                               'palettePreconverted': fields[8], 'directlyLockable': fields[9]})
        report['renderer'] = {'base': hex(base), 'codeVerification': code, 'selectedDeviceIndex': idx,
            'selectedDeviceRecord': hex(record), 'workaroundFlagAddress': hex(flag_addr), 'workaroundFlagOffset': '0x2fb4',
            'legacyHardwareColorKey': u(flag_addr), 'keyedFormatFallback': u(base + 0x25d28),
            'formatPresent': [u(base + 0x25d94 + i * 4) for i in range(3)], 'formats': formats,
            'stateCacheAndAdjacentCountersRaw': list(struct.unpack('<18I', read(base + 0xde144, 72))),
            'loadedKeyedTextures': active}
        report['menuSnapshot'] = row
        if a.model_light_table:
            table = read(0x00521954, 512 * 4)
            (out / 'model-light-table.bin').write_bytes(table)
            report['modelLightTable'] = {'address': '0x00521954', 'floatCount': 512,
                'initializedGuardAddress': '0x00522958', 'initializedGuard': u(0x00522958),
                'file': 'model-light-table.bin', 'sha256': sha(table),
                'scope': 'Read-only live menu table bits, not an observation of initialization FPU state'}
            assert report['modelLightTable']['initializedGuard'] == 1
        owned.inspect()
        raw = owned.window.get_image(0, 0, 640, 480, X.ZPixmap, 0xffffffff)
        Image.frombytes('RGB', (640, 480), raw.data, 'raw', 'BGRX').save(out / 'menu.png')
        for path in sorted(LOGS.glob('*.log'), key=lambda p: p.stat().st_mtime, reverse=True):
            try:
                report['colorProof'] = color_log_proof(path, process['startTicks'])
                (out / 'd7vk.log').write_bytes(path.read_bytes())
                break
            except RuntimeError: pass
        assert 'colorProof' in report, 'No fresh native32 format log'
        report['status'] = 'captured'
    except BaseException as error:
        report['error'] = f'{type(error).__name__}: {error}'
        raise
    finally:
        if fd is not None: os.close(fd)
        if pid is None: pid = find_pid()
        if pid and Path(f'/proc/{pid}').exists():
            identity(); os.kill(pid, signal.SIGTERM)
            end = time.monotonic() + 6
            while Path(f'/proc/{pid}').exists() and time.monotonic() < end: time.sleep(.05)
            if Path(f'/proc/{pid}').exists():
                identity(); os.kill(pid, signal.SIGKILL)
                end = time.monotonic() + 3
                while Path(f'/proc/{pid}').exists() and time.monotonic() < end: time.sleep(.05)
            assert not Path(f'/proc/{pid}').exists(), 'Refuse file restoration while owned game lives'
        if owned: owned.release(); owned.d.close()
        for p in game.glob('*.sav'):
            if p.name not in original: p.unlink()
        for name, data in original.items(): (game / name).write_bytes(data)
        for name, target in links.items():
            p = PREFIX / 'dosdevices' / name
            assert p.is_symlink(), 'Refuse replacing unexpected drive object'
            p.unlink(); p.symlink_to(target)
        report['cloneRestored'] = {n: (game / n).read_bytes() == b for n, b in original.items()}
        report['driveLinksRestored'] = {n: os.readlink(PREFIX / 'dosdevices' / n) == t for n, t in links.items()}
        report['protectedAfter'] = verify_sources()
        report['ownedProcessExited'] = not find_pid()
        report['endedUnix'] = time.time()
        (out / 'report.json').write_text(json.dumps(report, indent=2) + '\n')
        assert all(report['cloneRestored'].values()) and all(report['driveLinksRestored'].values())
        assert report['protectedAfter']['allUnchanged'] and report['ownedProcessExited']
    print(out, flush=True)


if __name__ == '__main__':
    main()
