# Original game files

The supplied Windows disc edition of KAO the Kangaroo (Titus/X-Ray Interactive, 2000), which the port, the asset converter and the decompile in [`recovered-source/`](../recovered-source/README.md) are built from. These files remain the original rights holders' content.

## `installed/`

The game folder as the disc's InstallShield setup installs it (`C:\Program Files (x86)\KAO the Kangaroo`). These ten files are the input of `npm run prepare:assets` and of the decompile:

| File | Bytes | SHA-256 |
|---|---:|---|
| `kao.exe` | 1,019,970 | `cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754` |
| `kao.pak` | 249,872,054 | `991b82830843015b5c22af43c93794610d67a56c1a078b01ef4992181df66f5d` |
| `Kaodll32.dll` | 98,304 | `cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e` |
| `rdx6f.dll` | 163,899 | `7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f` |
| `tate.avi` | 5,887,488 | `208c57ca76d3314f33a96956939cf53d39d843ccc84aaa07725eeaac92e1836f` |
| `x-ray.avi` | 2,549,760 | `5af835e9bfe66d0c460ff8dea9b1f8fb2245bfaac3fb628417c0f16d4cf7ece6` |
| `LLload.bmp` | 90,056 | `654f6e12091ea8e26f925c44533834be7855f428b39ff250e3f113b283d59162` |
| `NOMOUSE.COM` | 20,480 | `ee3783fa06b70c97b5706f1b7d90216eb0d4c48f5a92a6ebff325d43aa0b233d` |
| `NOMOUSE.PIF` | 995 | `fef0b246e38cddf2345e1878487c3abc4c6e8f93f7e346029af8ad745a02ecb6` |
| `NOMOUSE.SP` | 20,592 | `f7b6c10c827f3c6adc28bbf4da5e8701cc4f85ba21b6082cc4671c6228139ddb` |

Every hash equals the installation identity recorded on 2026-10-20 in [`evidence/reference-environment.json`](../evidence/reference-environment.json), the installation all port work was measured against.

`kao.pak` is over GitHub's 100 MB limit per file. Git holds it in four pieces in [`large-files/`](../large-files/), with checksums. `npm ci` (or `node tools/large-files.mjs restore`) joins them, checks the SHA-256 and writes `installed/kao.pak`.

Left out of `installed/`: what the game, Wine or the reference setup wrote there later. That covers `kao.ini`, the installed `kao.set` (the disc's default is `disc/data/kao.set`, identical to the freshly installed one), `current.sav` and other saves, the installer log `Uninst.isu`, and the D7VK wrapper `ddraw.dll` with `dxvk.conf`.

## `disc/`

The disc's own files from `KAO The Kangaroo.iso` (667,580,416 bytes, SHA-256 `7ba6af564719833b85bf3f30fcc5a32493d999b77f320fcaf150bcc2df805985`, the same image as in [`docs/reference-environment.md`](../docs/reference-environment.md)): `autorun.exe` and `AUTORUN.INF`, the language launcher and read-me files in `data/`, and the InstallShield setup in `install/`.

Two parts are left out:

- `install/DATA1.CAB` (180,264,653 bytes): the compressed installer payload. Its game files are in `installed/`.
- `Laserlok/` (480 MB in five files): LaserLock copy-protection filler, not game content.
