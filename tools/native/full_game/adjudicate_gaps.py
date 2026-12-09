#!/usr/bin/env python3
"""Byte-level adjudication of the gap triage: every undefined executable range gets one or more
classified pieces. Routines that decode cleanly from a piece start to an unconditional RET/JMP,
with every direct branch target inside the image, are written as reviewed entries for a new
Ghidra attempt (RecoverReviewedEntries.java); everything else is classified, never invented.

  adjudicate_gaps.py --triage T.json --input X.dll --entries out.tsv --report out.json
"""
import argparse, json, hashlib
from pathlib import Path
import pefile, capstone

PAD = {0xcc, 0x90}
NOPS = [bytes.fromhex(h) for h in ('8d4900', '8d642400', '8da42400000000', '8d9b00000000', '8bff', '8d4000', '8d742600', '8db600000000', '8dbf00000000')]


def pad_len(b, i):
    j = i
    while j < len(b):
        if b[j] in PAD:
            j += 1; continue
        for n in NOPS:
            if b.startswith(n, j):
                j += len(n); break
        else:
            break
    return j - i


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--triage', type=Path, required=True)
    ap.add_argument('--input', type=Path, required=True)
    ap.add_argument('--entries', type=Path, required=True)
    ap.add_argument('--report', type=Path, required=True)
    a = ap.parse_args()
    raw = a.input.read_bytes()
    pe = pefile.PE(data=raw)
    base = pe.OPTIONAL_HEADER.ImageBase
    text = [(base + s.VirtualAddress, base + s.VirtualAddress + max(s.Misc_VirtualSize, s.SizeOfRawData)) for s in pe.sections if s.Characteristics & 0x20000000]
    lo, hi = base, base + pe.OPTIONAL_HEADER.SizeOfImage
    in_text = lambda v: any(s <= v < e for s, e in text)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = False
    tri = json.loads(a.triage.read_text())
    entries, pieces = [], []

    def routine(b, va, i):
        """Linear decode from b[i]; return (end_index, last_mnemonic, targets) or None."""
        targets, j = [], i
        while j < len(b):
            ins = next(md.disasm(b[j:j + 16], va + j, 1), None)
            if ins is None:
                return None
            m = ins.mnemonic
            if m in ('call', 'jmp') or m.startswith('j') or m == 'loop':
                op = ins.op_str
                if op.startswith('0x'):
                    t = int(op, 16)
                    if not in_text(t):
                        return None
                    targets.append(t)
            if m in ('int3',) and j == i:
                return None
            if m in ('hlt', 'in', 'out', 'insb', 'insd', 'outsb', 'outsd', 'arpl', 'les', 'lds', 'into', 'bound', 'aam', 'aad', 'daa', 'das', 'aaa', 'aas') :
                return None
            j += ins.size
            if m in ('ret', 'retf') or m == 'jmp':
                return j, m, targets
        return None

    for r in tri['ranges']:
        if r['kind'] != 'undefined':
            continue
        start, length = int(r['start'], 16), r['length']
        b = pe.get_data(start - base, length)
        i = 0
        while i < len(b):
            p = pad_len(b, i)
            if p:
                pieces.append({'start': f'{start + i:08x}', 'length': p, 'class': 'padding'}); i += p; continue
            # import thunk table: FF 25 <IAT>
            j = i
            while b.startswith(b'\xff\x25', j) and j + 6 <= len(b) and lo <= int.from_bytes(b[j + 2:j + 6], 'little') < hi:
                entries.append((start + j, f'import_thunk_{start + j:08x}', f'JMP dword [{int.from_bytes(b[j + 2:j + 6], "little"):08x}] import thunk in undefined range {r["start"]}.'))
                j += 6
            if j > i:
                pieces.append({'start': f'{start + i:08x}', 'length': j - i, 'class': 'import-thunks', 'count': (j - i) // 6}); i = j; continue
            z = i
            while z < len(b) and b[z] == 0:
                z += 1
            if z - i >= 8 or z == len(b):
                pieces.append({'start': f'{start + i:08x}', 'length': z - i, 'class': 'zero-fill'}); i = z; continue
            if (start + i) % 4 == 0:
                k = i
                while k + 4 <= len(b) and in_text(int.from_bytes(b[k:k + 4], 'little')):
                    k += 4
                if k - i >= 8:
                    pieces.append({'start': f'{start + i:08x}', 'length': k - i, 'class': 'code-pointer-table', 'count': (k - i) // 4}); i = k; continue
            got = routine(b, start, i)
            if got and got[0] - i >= 3:
                end, last, targets = got
                va = start + i
                before = pe.get_data(va - base - 1, 1)[0]
                head = b[i:i + 3]
                prologue = head == b'\x55\x8b\xec' or (head[0] in (0x83, 0x81) and head[1] == 0xec) or head[0] in (0x53, 0x56, 0x57, 0x51, 0x6a, 0x68, 0x8b, 0xa1)
                asm = [f'{x.address:08x}  {x.mnemonic} {x.op_str}'.rstrip() for x in md.disasm(b[i:end], va)]
                if before in (0xcc, 0x90, 0xc3, 0xc2) and (va % 16 == 0 or prologue):
                    entries.append((va, f'gap_routine_{va:08x}', f'Linear decode of undefined range {r["start"]}+{i:#x}: {end - i} bytes, valid x86 to an unconditional {last.upper()} at {start + end:08x}; preceded by byte {before:02x} (padding/return), {"16-byte aligned" if va % 16 == 0 else "prologue-like first instruction"}; {len(targets)} direct branch targets, all in executable sections; {r["incoming_reference_count"]} recorded incoming references to the range.'))
                    pieces.append({'start': f'{va:08x}', 'length': end - i, 'class': 'routine', 'end': last})
                else:
                    pieces.append({'start': f'{va:08x}', 'length': end - i, 'class': 'code-fragment', 'end': last, 'preceded_by': f'{before:02x}', 'assembly': asm})
                i = end; continue
            # unresolved: up to next padding byte
            k = i + 1
            while k < len(b) and not pad_len(b, k) and b[k] != 0:
                k += 1
            seg = b[i:k]
            cls = 'ascii-data' if all(32 <= c < 127 for c in seg) else 'unresolved'
            pieces.append({'start': f'{start + i:08x}', 'length': k - i, 'class': cls, 'bytes': seg.hex(), 'assembly': [f'{x.address:08x}  {x.mnemonic} {x.op_str}'.rstrip() for x in md.disasm(seg, start + i)]}); i = k

    from collections import Counter
    totals = Counter(); counts = Counter()
    for p in pieces:
        totals[p['class']] += p['length']; counts[p['class']] += 1
    a.entries.parent.mkdir(parents=True, exist_ok=True)
    with a.entries.open('w') as f:
        f.write(f'# Original {a.input.name} SHA256 {hashlib.sha256(raw).hexdigest()}\n# Generated by tools/native/full_game/adjudicate_gaps.py from {a.triage.name}; names are placeholders, evidence is byte decoding.\naddress\tname\tevidence\n')
        for va, name, ev in sorted(entries):
            f.write(f'{va:08x}\t{name}\t{ev}\n')
    a.report.write_text(json.dumps({'input': a.input.name, 'input_sha256': hashlib.sha256(raw).hexdigest(), 'triage': a.triage.name,
                                    'bytes_by_class': dict(totals), 'pieces_by_class': dict(counts), 'entries': len(entries), 'pieces': pieces}, indent=1) + '\n')
    print(json.dumps({'module': a.input.name, 'bytes': dict(totals), 'pieces': dict(counts), 'entries': len(entries)}))


if __name__ == '__main__':
    main()
