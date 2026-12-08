# Changelog

## 1.0.0 — 2026-12-08

First release: the browser port of KAO the Kangaroo (Titus/X-Ray Interactive, 2000, Windows disc edition), the decompilation it is checked against, and the original game files it is built from. [Release notes](docs/releases/1.0.0.md).

### Added

- The port: a Three.js runtime with a 125 Hz fixed simulation that loads the original levels, models, textures, animations, scripts, music, sound and videos, converted from `kao.pak` and `kao.exe` by `tools/prepare_assets.py`.
- The campaign: startup logos, the in-engine intro, menus, the world map, levels, bonus stages and bosses, with the original v4 save layout in browser storage (current game and nine named slots).
- Keyboard, controller and touch controls. Camera-relative movement by default, the original tank controls in Options.
- Browser settings: resolution, render scale, aspect ratio, and export of any save as the original `.sav` file.
- The decompilation of the game in `recovered-source/`: 9,338 function records and 9,337 C outputs, with assembly, input hashes and verification.
- The original game files in `original-game/`: the installed game (`kao.pak` in pieces under `large-files/`) and the disc's launcher and setup.
- Every correction made after the decompile, with its proposal and outcome, in `docs/post-decompilation-changes.md` (PD001–PD161).
- The website deploy script (`tools/deploy-website.sh`) and the release tools (`tools/package-release.mjs`, `tools/publish-release.sh`).

### Known limits

- Normal progression has been played through Levels 1–6, Boss 1 and Levels 8–10. The full campaign, every optional stage and whole-game audiovisual parity are unverified.
- The phone performance work (PD101–PD155) was measured on Level 1 only, in an emulated phone with a software GPU.
- Fullscreen on first click (PD159) and `.sav` export compatibility with the PC game (PD161) have not been tested in a real browser or with the original game.
