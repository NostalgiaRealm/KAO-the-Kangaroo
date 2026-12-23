# Vibration in the Dreamcast release

Source for PD206. Read on 2026-12-23 from a disc image of the European Dreamcast release (`e-kao.cdi`, not in this repository): `1ST_READ.BIN`, 841,440 bytes, MD5 `f26ee156ef2e0ea607e477b5006ad461`, loaded at `0x8c010000`, decompiled with Ghidra 12.1.4 (SuperH4 little endian).

**Confirmed that this release vibrates:** the program links `pdVib Ver 2.01`; [Sega Retro](https://segaretro.org/Jump_Pack) lists the game for the Jump Pack and a [review](https://www.gamevortex.com/gamevortex/soft_rev.php/561/kao-the-kangaroo-dreamcast.html) names the support. **The Windows program** keeps the texts (`#UseVibPack#`) and the flag `0x4d8a0c`, without code that drives a device.

Library wrappers: init `0x8c09a69c`, kick `0x8c09a6fc` (once a frame), start `0x8c09a784`, stop `0x8c09a7f0`, enable and disable `0x8c09a86c`.

## Every call

Arguments: power, frequency, flags (0x80 inhale, 0x08 exhale), auto stop (one byte), inclination.

| Dreamcast routine | Arguments | Event | Windows routine and the state that decides |
|---|---|---|---|
| `0x8c03fb58` | 5, 15, 0x80, 1, 1 | "Use vibration pack: Yes" | menu action 0x1e; here the setting's own switch |
| `0x8c053adc`, `0x8c053bc8` | 5, 15, 0x80, 1, 1 | Kao is hurt and lives | `0x463570`, `0x463690`; health `0x4daad0` |
| `0x8c06dcf4` | 7, 30, 0, 600, 7 | Kao hits an ordinary enemy | `0x40cca0`; state byte `0x513ca0 + i*0x2e0` becomes 5 |
| `0x8c07c2d4` | 7, 15, 0, 1000, 7 | held by a type 1 beam | `0x47dcc0`; the beam's byte +0x64 is 1 |
| `0x8c07c2d4` | 7, 15, 0, 100, 7 | touches a beam | `0x47dcc0`; `0x566998` set to 0x104 |
| `0x8c084eb8` | fan/50+1, fan/10+20, 0, 10, 0 | hovercraft, by its fan | `0x487490`; the blades' alpha |
| `0x8c085684` | 5, 50, 0, 30, 0 in the air; 2, 40, 0, 100, 0 on water | water vehicle | `0x488510`; `0x5ab2a0` |
| `0x8c0871f8` | 3, 50, 0, 100, 7 | snowboard on the snow | `0x48c4d0`; `0x5ab2a0` is 0 |
| `0x8c0871f8` | 7, 15, 0, 300, 7 | snowboard lands | `0x48c4d0`; `0x5ab2a8` was 2, the branch of the landing sound |
| `0x8c07765c` | 15 falling to 7, 25, 0x80, 0, 1 | Kao is stunned (stars) | `0x477610`; `0x55b07c`, `0x566044 == 0x565934`, `0x5aaf88`, `0x566040 < 8` |

## What is confirmed, inferred and open

- **Confirmed (code):** the calls, arguments and conditions above, in both programs.
- **Inferred:** how strong and long a pulse feels. The model is the Dreamcast emulator Flycast's (`core/hw/maple/maple_devs.cpp`): strength power/7; length 1000 · (|inclination| · power with an inclination flag, else 1) / frequency ms, at most auto stop · 250 + 250 ms; frequency at least 15; auto stop is one byte, so 600, 1000 and 300 become 88, 232 and 44.
- **Adapted:** two motors of a browser pad for one motor with a frequency (PD206).
- **Seen in headless play of the port:** hurt, enemy hit, beam held, beam touched, hovercraft (level.22), water and air (level.15). Stunned was forced through its state. The two snowboard effects were not seen in play.
- **Not verified:** a physical controller; the Dreamcast itself.

The scripts (disc reader, SH-4 disassembler, Ghidra scripts) are in the game's tool archive, see [AGENTS.md](../AGENTS.md#tool-archive).
