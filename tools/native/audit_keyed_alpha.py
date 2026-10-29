#!/usr/bin/env python3
"""Bounded installed-rdx6f machine-code evidence; no driver or original process runs.

Capture fixed-function API arguments with stdcall stubs, original key packing,
and the first texture-surface descriptor. Analytical edge examples are labelled
separately from executed native code. All output is new and exclusive.
"""
import argparse
import hashlib
import json
import struct
from pathlib import Path

import capstone
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_EIP, UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX

EXPECTED = "7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f"
ROOT = Path(__file__).resolve().parents[2]
BASE = 0x10000000
ARENA, STOP, STACK = 0x20000000, 0x20000000, 0x20018000
DEVICE, TABLE, RECORD = 0x20001000, 0x20002000, 0x20004000
STUBS = {0x20003000: ("SetRenderState", 3), 0x20003020: ("SetTextureStageState", 4),
         0x20003040: ("SetTexture", 3), 0x20003060: ("SetColorKey", 3),
         0x20003080: ("CreateSurface", 4)}


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=ROOT / "evidence/native/keyed-alpha-audit-20261026.json")
    args = parser.parse_args()
    if args.output.exists():
        raise SystemExit(f"Refusing to replace evidence: {args.output}")
    source = ROOT / "recovered-source/inputs/installed-rdx6f.dll/rdx6f.dll"
    assert sha(source) == EXPECTED
    pe = pefile.PE(str(source))
    memory = pe.get_memory_mapped_image()
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(BASE, (pe.OPTIONAL_HEADER.SizeOfImage + 4095) & ~4095)
    u.mem_write(BASE, memory)
    u.mem_map(ARENA, 0x20000)

    def put(address, *values):
        u.mem_write(address, struct.pack("<" + "I" * len(values), *values))

    def get(address, count=1):
        return list(struct.unpack("<" + "I" * count, u.mem_read(address, 4 * count)))

    calls = []

    def hook(uc, address, size, unused):
        if address not in STUBS:
            return
        name, n = STUBS[address]
        values = get(uc.reg_read(UC_X86_REG_ESP) + 4, n)
        event = {"method": name, "args": values}
        if name == "SetColorKey":
            event["keyLowHigh"] = get(values[2], 2)
        if name == "CreateSurface":
            event["descriptorDwords"] = get(values[1], 31)
            calls.append(event)
            uc.emu_stop()
            return
        calls.append(event)
        uc.reg_write(UC_X86_REG_EAX, 0)

    u.hook_add(UC_HOOK_CODE, hook)
    for addr, (name, n) in STUBS.items():
        u.mem_write(addr, bytes([0xc2, n * 4, 0]))  # COM stdcall callee pops arguments.
    put(DEVICE, TABLE)
    for offset, stub in [(0x58, 0x20003000), (0xa0, 0x20003020), (0x98, 0x20003040),
                         (0x74, 0x20003060), (0x18, 0x20003080)]:
        put(TABLE + offset, stub)
    put(0x100bed48, DEVICE)
    put(0x100bed34, DEVICE)
    put(0x10025cbc, 0)

    def call(entry, *values, stop=STOP):
        calls.clear()
        put(STACK, STOP, *values)
        u.reg_write(UC_X86_REG_ESP, STACK)
        u.emu_start(entry, stop, count=20000, timeout=1000000)
        assert u.reg_read(UC_X86_REG_EIP) == stop
        return [dict(c) for c in calls]

    put(0x10025e10, 0)
    initialization = call(0x100054f0)
    assert [c["args"][1:] for c in initialization if c["method"] == "SetTextureStageState"] == [
        [0, 6, 0], [0, 4, 4], [0, 5, 2], [0, 16, 2], [0, 17, 2]]
    toggles = []
    for hardware_key in (0, 1):
        put(0x10028dd4, hardware_key)
        for enabled in (0, 1):
            trace = call(0x10005680, enabled)
            states = [c["args"][1:] for c in trace]
            expected = [[41, enabled]] if hardware_key else [[24, 8], [25, 4 if enabled else 8], [15, enabled]]
            assert states == expected
            toggles.append({"hardwareKeyFlag": hardware_key, "enabled": enabled, "calls": trace})

    bindings = []
    for hardware_key in (0, 1):
        put(0x10028dd4, hardware_key)
        for mode in (0, 1, 2):
            put(0x100de144 + 3 * 4, 0xffffffff)
            put(0x100de18c, 0)
            put(0x10031d34 + 0x234, DEVICE)
            put(0x10031d40 + 0x234, mode)
            bindings.append({"hardwareKeyFlag": hardware_key, "textureMode": mode,
                             "calls": call(0x10005760, 3, 1)})
    put(0x100de144, 0xffffffff)
    filter_sequence = [{"value": v, "calls": call(0x10005760, 0, v)} for v in (0, 0, 1, 1, 0)]
    assert [len(x["calls"]) for x in filter_sequence] == [2, 0, 2, 0, 2]
    put(0x100de144 + 7 * 4, 0xffffffff)
    put(0x100de158, 0)
    fog_state = call(0x10005760, 7, 1)
    assert [c["args"][1:] for c in fog_state] == [[28, 1]]

    packing = []
    for name, bits, shifts, widths in [("A1R5G5B5", 16, (10, 5, 0, 15), (5, 5, 5, 1)),
                                      ("A8R8G8B8", 32, (16, 8, 0, 24), (8, 8, 8, 8))]:
        for mode in (0, 1, 2):
            put(0x10025da0 + mode * 0x24, bits, *shifts, *widths)
            for rgb in ((0, 0, 0), (1, 0, 0), (0, 1, 0), (0, 0, 1), (32, 128, 255), (255, 255, 255)):
                call(0x10007070, *rgb, 123, mode)
                value = u.reg_read(UC_X86_REG_EAX)
                alpha = (value >> shifts[3]) & ((1 << widths[3]) - 1)
                if mode == 1:
                    assert alpha == ((1 << widths[3]) - 1 if rgb == (0, 0, 0) else 0)
                packing.append({"formatFixture": name, "rgb": rgb, "alphaInput": 123,
                                "mode": mode, "packed": f"{value:08x}", "storedAlpha": alpha})

    # Surface construction is executed only to its first CreateSurface boundary.
    put(RECORD, *([0] * 142))
    put(RECORD + 0x10, 1)
    put(RECORD + 0x18, 64, 32)
    calls.clear()
    put(STACK, STOP, 0x20005000, 0x20006000, RECORD)
    u.reg_write(UC_X86_REG_ESP, STACK)
    u.emu_start(0x10006be0, STOP, count=10000, timeout=1000000)
    assert u.reg_read(UC_X86_REG_EIP) == 0x20003080
    surface = calls[-1]
    desc = surface["descriptorDwords"]
    assert desc[0] == 124 and desc[1] == 0x101007 and desc[26] == 0x1000 and desc[27] == 0x14
    assert desc[6] == 0  # dwMipMapCount unused/zero; no DDSD_MIPMAPCOUNT/caps MIPMAP or COMPLEX.

    color_keys = []
    for bits in (8, 16, 32):
        put(0x10028dd4, 1)
        put(RECORD, DEVICE)
        put(0x10025d40 + 32, bits)
        u.reg_write(UC_X86_REG_EBP, 0)
        u.reg_write(UC_X86_REG_EBX, RECORD)
        color_keys.append({"textureBits": bits, "calls": call(0x10006d3d, stop=0x10006d9a)})

    # This original upload's 32-bit indexed branch bypasses 10007070 and writes RGB with A=0.
    direct32 = []
    put(RECORD + 0x10, 1)
    put(RECORD + 0x18, 1, 1, 0)
    put(0x10025d40 + 32, 32)
    u.mem_write(0x20005000, bytes([0]))
    for color in (0x00000000, 0x00ffffff):
        put(0x20006000, color)
        put(0x20007000, 0xdeadbeef)
        call(0x100069b0, 0x20007000, 0x20005000, 0x20006000, RECORD, 4)
        direct32.append({"paletteBgra": f"{color:08x}", "output": f"{get(0x20007000)[0]:08x}"})

    decomp = ROOT / "recovered-source/modules/installed-rdx6f.dll/attempt-0002/export/functions"
    functions = ["10002030", "100021a0", "100054f0", "10005680", "10005760", "10005d50",
                 "10005f50", "100064e0", "100065f0", "100069b0", "10006be0", "10007070"]
    cs = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    instruction_ranges = {}
    for start, end in [(0x10005680, 0x100056ee), (0x10006d3d, 0x10006d9a), (0x10007070, 0x10007108)]:
        instruction_ranges[f"{start:08x}-{end - 1:08x}"] = [
            {"address": f"{i.address:08x}", "bytes": i.bytes.hex(), "instruction": f"{i.mnemonic} {i.op_str}"}
            for i in cs.disasm(memory[start - BASE:end - BASE], start)]
    existing = ROOT / "evidence/native/additive-upload-emulated.json"
    prior = json.loads(existing.read_text())
    assert prior["dllSha256"] == EXPECTED
    diffuse = [c for c in prior["cases"] if c["kind"] == "polygon" and not c["fogEnabled"]
               and c["visibility"] == 255 and c["mode"] in (0, 1, 2, 3)]
    assert all(c["input"] == c["output"] for c in diffuse if c["mode"] != 1)
    assert all((c["output"] >> 24) == 255 for c in diffuse if c["mode"] == 1)
    edge_examples = []
    for coverage in (0, 0.5, 0.9, 246 / 255, 247 / 255, 248 / 255, 1):
        for diffuse_alpha in (1, 0.5, 0.1, 0):
            inverse = (1 - coverage) * diffuse_alpha
            edge_examples.append({"coverage": coverage, "diffuseAlpha": diffuse_alpha,
                                  "nativeInverseAlpha": inverse,
                                  "nativeIdealPass": inverse <= 8 / 255 + 1e-15,
                                  "portCurrentPass": coverage * diffuse_alpha >= 0.5})
    out = {"schema": 1, "scope": __doc__, "binary": {"path": str(source.relative_to(ROOT)), "sha256": EXPECTED},
           "toolSha256": sha(__file__), "exportAttempt": "installed-rdx6f.dll/attempt-0002",
           "decompiledFunctionHashes": {f: sha(decomp / f"{f}.c") for f in functions},
           "initialization": initialization, "keyToggle": toggles, "textureBindings": bindings,
           "filterStateSequence": filter_sequence, "state7IsFog": fog_state,
           "keyPacking": packing, "firstTextureSurface": surface, "hardwareKeyCalls": color_keys,
           "indexed32UploadBypassesKeyPacking": direct32,
           "priorDiffuseUpload": {"path": str(existing.relative_to(ROOT)), "sha256": sha(existing), "cases": diffuse},
           "instructionRanges": instruction_ranges,
           "analyticalEdgeExamples": {"scope": "Algebra using continuously interpolated binary key alpha; not GPU results. Quantized equality boundaries need driver/pixel validation.", "cases": edge_examples},
           "assertionsPassed": True,
           "limitations": ["No graphics driver, real device-format selection, pixels, Wine or browser executed.",
                           "ARGB fixture masks are controlled inputs; do not claim current Wine selected format.",
                           "32-bit framebuffer mode is independent of enumerated texture precision; do not reduce port RGB precision.",
                           "Recovered C for10005680 loses COM stack cleanup; captured stdcall machine-code traces are authoritative."]}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("x") as f:
        json.dump(out, f, indent=2)
        f.write("\n")
    print(json.dumps({"path": str(args.output.relative_to(ROOT)), "sha256": sha(args.output),
                      "keyToggles": len(toggles), "bindings": len(bindings), "packingCases": len(packing),
                      "filterTransitions": len(filter_sequence), "assertionsPassed": True}))


if __name__ == "__main__":
    main()
