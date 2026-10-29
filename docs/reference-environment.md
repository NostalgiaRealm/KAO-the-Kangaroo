# Original reference environment

Original identity verified on 2026-10-22; active 32-bit reference baseline verified on 2026-10-23. Machine-readable identities, configuration and hashes are in [`evidence/reference-environment.json`](../evidence/reference-environment.json). This report concerns the supplied **original-disc installation**, not the previously tested GOG installation.

## Source identity and preservation

- Original Wine prefix: `/home/rick/Games/kao-original-disc/`.
- Installed game: `/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/`.
- Unpacked disc: `/home/rick/Games/UnpackedISO/KAO The Kangaroo/`.
- Disc image: `/home/rick/Games/KAO The Kangaroo.iso` (SHA-256 `7ba6af564719833b85bf3f30fcc5a32493d999b77f320fcaf150bcc2df805985`).
- The reported mount `/run/media/rick/KAO/` is present, mounted read-only as iso9660 from `/dev/loop23`; `losetup` identifies that device with the image above.
- Existing `current.sav` is 1,168 bytes. `kao.set`, `kao.ini`, all installed files, the three Wine registry files, and both applicable Lutris configurations were hashed before runtime work. [`source-preservation.json`](../evidence/reference/source-preservation.json) verifies those 21 files stayed unchanged.
- The installation's existing log identifies `KAO <Denis>`, engine version **1.18.6**, build **Oct 9 2000 21:52:43**. Installer registry key is `tate\KAO the Kangaroo\1.00.000`; installer and engine version strings are different kinds of identity.

The entire prefix was copied using `cp -a --reflink=auto` into `.local/reference/prefix`. Runtime changes, settings, saves and logs stay in this workspace copy. Original executables and DLLs are unmodified.

## Lutris, Wine and wrapper

Lutris database game ID **62**, name **KAO Original Disc**, uses `/home/rick/.local/share/lutris/games/kao-original-disc-1792517108.yml`. Its executable and prefix match the supplied paths. The runner configuration `/home/rick/.local/share/lutris/runners/wine.yml` selects **wine-11.15-amd64**; the actual runner reports `wine-11.15`. Launch binary:

`/home/rick/.local/share/lutris/runners/wine/wine-11.15-amd64/bin/wine`

The prefix sets `ddraw=native,builtin`. The installed local `ddraw.dll` matches the x32 DLL from `/home/rick/Documents/d7vk_XP/dist/d7vk-xp-0.1/x32/ddraw.dll` byte-for-byte. The successful runtime log confirms **D7VK xp-0.1** loads, uses the **AMD Radeon RX 6700 XT**, and selects `VK_PRESENT_MODE_IMMEDIATE_KHR`.

The runner configuration contains inherited `dxvk: false`, `dgvoodoo2: true`, `d3d_extras: true`, `dxvk_nvapi: true`, `vkd3d: true`. The actual loaded local DDraw module, prefix override, and D7VK startup log establish which implementation this reference game uses; the global dgVoodoo setting does not establish the loaded game renderer.

## Logical framing versus wrapper resolution

The untouched original `kao.ini` requests `RInterface=rdx6`, `RDevice=0`, **640×480**, **16 bpp**, fullscreen (`Windowed=0`), `Triple=0`, `EnableSoft=0`, `Clip=1`. All earlier native visual captures through `foliage-native.png` retain this historical 16-bit baseline. Sound requests 22,050 Hz, stereo, 16-bit.

**The active copied reference now uses 640×480, 32 bpp, at the user’s explicit request.** The supplied disc `autorun.exe` and its `data` directory were copied into `.local/reference/launcher`; its English → Configure → Video mode UI selected `640 x 480 32 bpp`. [`launcher-32bit-modes.png`](../evidence/reference/launcher-32bit-modes.png) records the actual mode list. Closing Configure wrote `BPP=32` to the cloned installation. The launcher also rewrote `Triple=1`; its exact output is retained as [`launcher-32bit-generated.ini`](../evidence/reference/launcher-32bit-generated.ini), and the previous `Triple=0` was restored in the clone to isolate the requested color-depth change. [`reference-32bit-active.ini`](../evidence/reference/reference-32bit-active.ini) records the resulting configuration. Original installation/prefix/saves remain unchanged.

Read-only process memory confirms width640, height480 and BPP32 at `0x4d344c/50/54`. The D7VK log confirms requested `X8R8G8B8`, actual `VK_FORMAT_B8G8R8A8_UNORM`, and contained640×480 swapchain. See [`32bit-runtime-mode.json`](../evidence/reference/32bit-runtime-mode.json) and [`32bit-d7vk.log`](../evidence/reference/32bit-d7vk.log). The wrapper still renders internally with its existing2560×1440 override. The port uses full-color WebGL; the historical16-bit output is not a requested emulation target.

The only active (uncommented) entry in the installed `dxvk.conf` is:

```ini
d7vk.resolution = 2560x1440
```

There are **no active forced MSAA, anisotropy, refresh-rate or vsync overrides** in this supplied configuration. The older GOG validation's extra graphics overrides do not apply here.

The new log explicitly records:

```text
D3D9DeviceEx::ResetSwapChain: Requested Presentation Parameters
  Width: 640
  Height: 480
D7VK: Render resolution 640x480 logical -> 2560x1440 physical
D7VK: Raster viewport 640x480 logical -> 2560x1440 physical
Presenter: Actual swapchain properties:
  Buffer size: 2560x1440
```

Captured intro and menu frames have a centered 1,920×1,440 content region with 320-pixel pillarboxes within the 2,560×1,440 window. This is observed presentation; it does not establish camera FOV. Camera projection must still be recovered separately. D7VK scaling is not evidence of native widescreen support.

## Disc mapping failure and clone-only repair

The supplied prefix has `f:` → `/run/media/rick/KAO` but `f::` → `/dev/sr1`, which is absent. Its `e::` → `/dev/loop23` now points at the current mounted KAO ISO, while original `e:` still points at an older RedCat mount. Wine automatically refreshed the clone's `e:` during startup.

The first untouched clone attempt displayed an Error before videos. The filesystem trace records raw `e::` access failing with `EACCES` and unavailable `f::`. Its partly obscured screenshot is not sufficient to quote the complete error text.

Pointing **only the clone's** `e::` and `f::` symlinks to the readable supplied ISO file allowed startup, videos, 3D intro and menu to run. There was no executable patch, no source-prefix edit and no mount modification. See `.local/reference/logs/startup-files.trace` for the failed attempt and [`d7vk-startup.log`](../evidence/reference/d7vk-startup.log) for successful D7VK initialization.

## Reproducible reference launch

Run from `/home/rick/Documents/Rebuilds/KAO the Kangaroo/`:

```bash
python3 tools/reference_runtime.py prepare
DXVK_CONFIG='dxvk.maxFrameRate = 30' python3 tools/reference_runtime.py launch --desktop 640x480 --label reference-32bit
```

The preparation reuses the existing working prefix, or copies it if absent; it never resets the existing clone's save. Subsequent launches enforce the user-selected `BPP=32`; a newly created clone still needs the copied original launcher configuration above before it can launch. Launching preserves local `ddraw.dll`, `dxvk.conf`, `kao.ini` and `kao.set`, uses the verified Wine runner and clone prefix, sets `LC_ALL=''` as in Lutris, and redirects runtime logs into `.local/reference/logs/`. Exact launch arguments and environment are recorded in `evidence/reference/<label>-launch.json`. Use the bounded desktop form above to avoid taking over the host display. Native640×480 mode may resize the requested Wine desktop to640×480; verify containment before continuing. Omitting `--desktop` invokes the originally configured full-screen reference and should not be used routinely.

The bounded menu tests used a runtime-only cap, `DXVK_CONFIG='dxvk.maxFrameRate = 60'` (later30), because fast presentation exposed an original paused-timer busy loop. This environment change is recorded per launch and is not a source configuration edit. `--contained` additionally uses a dedicated Xvfb display, but that attempted environment failed to produce usable gameplay on this host; it is retained for diagnostics, not presented as a validated reference recipe.

For file-access evidence, `--trace` adds `strace`; do not use a traced run for timing measurements. Exit through the original game menu before launching another instance. Then verify source preservation:

```bash
python3 tools/reference_runtime.py verify
```

Early snapshots used `spectacle`. Current bounded captures use Xlib `get_image` on the owned640×480 Wine desktop only. `tools/native/capture_reference_view.py` validates the process command and window size, temporarily stops only the copied game to read memory and capture its last presented frame, then resumes it in `finally`. Its visible frame can precede the sampled simulation tick by one presentation interval. Native keyboard observations use XTest with explicit key-down/key-up, with no source data modifications.

## Startup and menus observed

The actual order is **Titus logo → `x-ray.avi` → `tate.avi` → in-engine intro → main menu**, correcting the reported AVI order. The main startup function at `0x44c1e0` corroborates this order. See `evidence/native/pseudocode/0044c1e0.c` and the numbered `evidence/reference/iso-startup-*.png` captures.

Both AVIs are present alongside `kao.exe`:

| File | Picture | Codec | Duration | Audio |
|---|---|---|---|---|
| `x-ray.avi` | 320×240, 30 fps | Cinepak | 4.700 s | PCM signed 16-bit, stereo, 44,100 Hz |
| `tate.avi` | 320×240, 30000/1001 fps | Cinepak | 13.046367 s | PCM signed 16-bit, stereo, 22,050 Hz |

The in-engine intro shows animated forest scenery, koala, bridge and characters; screenshots establish changing camera views. They are not a timing-complete cinematic record.

The main menu with the supplied save has `CONTINUE`, `NEW GAME`, `LOAD GAME`, `OPTIONS`, `CREDITS`, `EXIT`, over an animated shore scene. `CONTINUE` is selected and available. Options contain `CUSTOMIZE`, `RESTORE KEYS`, `MUSIC VOLUME`, `SOUND VOLUME`, `BRIGHTNESS`, and `MENU`. Captured controls match the installed `kao.set` and expose 14 actions, including player-dropped checkpoints, two attacks, glove throwing, look and close camera. Screenshots `menu-options-actual.png` and `menu-bindings.png` show the exact labels and layout.

With the clone's `current.sav` temporarily moved aside, `CONTINUE` is visibly dark and cannot be selected; `NEW GAME` is initially selected. `LOAD GAME` is also dark when no named saves exist. New Game offers `EASY`, `NORMAL`, `HARD`, defaults to Normal, then starts level 1 directly. Subsequent executable launches still played both AVIs and the in-engine intro; Escape during the in-engine intro reaches the menu. AVI skip keys have not been systematically measured.

The first level, pause menu, world map, camera controls, first coin, dropped checkpoint and per-tick movement have now been recorded. [`native-runtime-observations.md`](native-runtime-observations.md) indexes the evidence and states its limits. Measurements read the original process memory without patches or writes. Earlier measurements had a filesystem-traced shared Wine server; subsequent camera and pickup measurements used both an untraced game and untraced Wine server. The native tick counter advances at approximately 125 Hz; elapsed-time estimates alone do not determine input timing.

## Matched 32-bit foliage comparison

The first level was entered through New Game → Normal in both runtimes. The new native reference and browser build `index-C5IDb0Yk.js` were sampled at simulation tick502 with the initial player pose. Native [`foliage-32bit-native.png`](../evidence/reference/foliage-32bit-native.png) and browser [`foliage-32bit-fixed-browser.png`](../evidence/browser/foliage-32bit-fixed-browser.png) show the corrected tree orientation. The native original transform uses Z/Y/X source-angle order, with the port’s reflected-coordinate matrix recovered from original functions `0x42cad0/0x42dc50`.

All seven selected near-spawn proxy frame indices agree. The prominent tree `maxobj12` world-vertex maximum residual fell from258.229 units with the former axis mapping to0.707725 units with the corrected mapping; mean residual is0.258389. Other selected residuals are0.918–3.592 units for ROS1 foliage and11.159 maximum for ROS3. These are **not** pixel-parity or exact interpolation results: the native buffers contain last-rendered vertices and can lag sampled simulation time, and culled objects can retain stale buffers. The comparison keeps those limitations explicit in [`foliage-32bit-comparison.json`](../evidence/reference/foliage-32bit-comparison.json). The remaining18-unit camera-yaw difference (native65229, browser65247) was traced to omitted authored camera state in the shipped `world/level.01/savegame.bin`, rather than angle math. Original `0x4a4310` reads player state then `0x429a10` reads camera bytes42–111. Those bytes contain exactly the live native smoothed XYZ and yaw65229, endpoint yaw65248, orbital yaw65253 and distance195. [`camera-level01-authored-state.json`](../evidence/reference/camera-level01-authored-state.json) records offsets/provenance; [`camera-32bit-newgame-entry.json`](../evidence/reference/camera-32bit-newgame-entry.json) confirms the authored pose is present before tick0. The asset/runtime integration of that state is tracked separately from this capture. Browser capture reported zero page errors.

All pre-switch captures and raw observations remain preserved as historical16-bit evidence. Future native visual comparisons use the verified32-bit clone setting.

The authored-camera integration was subsequently checked in browser build `index-Z6p9_Ly9.js` at the same tick502. All three camera coordinates and all three stored angles now equal the32-bit reference exactly after the coordinate reflection. See [`camera-authored-browser-comparison.json`](../evidence/reference/camera-authored-browser-comparison.json) and [`foliage-32bit-authored-camera-browser.png`](../evidence/browser/foliage-32bit-authored-camera-browser.png). This camera result does not extend the foliage interpolation or pixel-parity claim.

## Level 2 fall recovery

The actually earned Level1 campaign save was copied unchanged into the disposable native clone and accepted by the original's Continue → world map → Level2 flow. This establishes a bounded save-compatibility observation; it is not native-earned campaign progression. [`level02-earned-save-fixture.json`](../evidence/reference/level02-earned-save-fixture.json) records the save hash and backup.

Trusted keyboard input reached the first stepping-stump platform and placed a checkpoint. Falling near native X565/Z−1517 left health100 unchanged. Counter `0x578d84` first appeared as4 at tick11477/Y−883.56, reached128 at11602 and a sampled maximum504 before retry. A life was deducted, the clock rewound and Kao returned to the checkpoint. All240 live owner bounds were retained; the original nearby-owner radius is600, and the deepest nearby owner `detach3` has minimumY−845.39355. This explains the counter onset without an invented fixed death plane.

The earned browser run on `index-Z6p9_Ly9.js` exposed the missing counter by falling indefinitely. Source-backed recovery was then observed on `index-Sz0-0Ekm.js`: the same class of fall preserved health100, deducted a life, restored the exact placed checkpoint pose and selected the `enter` animation at checkpointTick+1. [`level02-fall-comparison.json`](../evidence/reference/level02-fall-comparison.json) indexes the original and browser traces and their sampling limits. These are separate normal-input trajectories, not synchronized per-tick motion comparisons.

The native process was closed after capture, the clone's previous save restored, and the launcher-selected32-bit setting retained. [`level02-fall-cleanup.json`](../evidence/reference/level02-fall-cleanup.json) and the refreshed preservation report confirm all21 protected original files remained unchanged. Browser course continuation uses the existing earned profile through ordinary Continue and level entry, without rewriting its saved progress.

## Remaining limits

No full campaign, boss, ending, controller-device, or original-Windows-machine validation is claimed. Enemy records now have bounded first-level captures. AVI skip behavior, exact intro event timing, audiovisual synchronization, camera collision across all scenes and full gameplay parity remain unmeasured. A few first-level trajectories, enemies and pickups are bounded evidence, not proof of campaign behavior. The reference runtime still needs this local Wine/CD environment; the finished browser runtime must not.


## Level4 earned-save visual baseline

The original32-bit clone accepted the exact native-format Slot3 save earned by the browser's normal Level3 completion. Its provenance and digest are in `evidence/reference/level04-earned-slot3-fixture.json`; the fixture does not establish native campaign completion. Ordinary Continue and map Enter produced `level04-entry-32bit.json/.png` at tick500, recording player/camera/projection and actual sky/fog/sea globals. The starting tree tunnel occludes sky and sea. A separate trusted-arrow approach produced `level04-path-32bit.json/.png` with visible sea at tick12518; input events, elapsed times and coordinate targets are retained in `level04-visual32-route.json`.

`level04-visual32-d7vk.log` again confirms32-bitX8R8G8B8/B8G8R8A8 output. Cleanup restored the clone's previous current save andINI hashes, retainedBPP32 and found no owned game process. All21 original preservation hashes passed; the complete check is embedded in `level04-visual32-cleanup.json`. These images add two bounded reference views and do not assert full scene or pixel parity.

## Reflection and space-accessory32-bit references

Clone-only native campaign fixtures selected Level09, Level15 and boss04 through the ordinary Continue/map flow. These are explicitly visual fixtures, not earned campaign progress. A preliminary `ReleaseVersion=0` direct bonus08 attempt did not load that scene: original `0x44d610` forces the release flag back to1 after reading the INI, and the command-line selector checks that flag. The temporary cloned INI edit was restored. `bonus08-developer-launch-unavailable.json` records this limitation.

`level09-reflection32-entry.json/.png` and two trusted-input approaches provide scene views but did not demonstrate an active reflective floor. The Level15 dock entry also starts on nonreflective wood. Ordinary arrows boarded its jet ski and reached the water. Two delayed capture attempts allowed the moving vehicle to hit an obstacle; their traces and images remain retained as failed attempts, not successful reference comparisons.

The immediate third capture succeeded: `level15-reflection32-active.json/.png` records tick7549, health100 and native position `(1264.121094,1287.932007,1196.241821)`. Map reflection availability, the player's reflective-floor flag and the draw-reflection byte are all1; mirror height is1287.932007. The image visibly contains Kao and the jet ski reflected in the water. `level15-reflection32-board3.json` retains the preceding ordinary arrow input. No position, health or game-memory writes were used.

`boss4-helmet32-entry.json/.png` records the original boss04 entry at tick500 with health100, position `(294.636902,183.999054,485.068787)` and camera `(442.645325,533.998291,720.394043)`, angles `[59690,26913,0]`. Kao's helmet and rear bottle are visible along with the boss shield and electrical rings. Both successful captures report actual640×480×32 display state. The process is briefly stopped for read-only state and last-presented-frame capture; presentation can lag the sampled state by one30fps interval. These are bounded presentation references, without a synchronized pixel-parity claim.

`reflection-helmet32-cleanup.json` confirms the owned game stopped, previous cloned current save andINI restored exactly, BPP32 retained and all21 protected original files unchanged. Per-launch D7VK logs and synthetic-save provenance are retained alongside the images. The earned browser profile was paused throughout and was not changed by these fixtures.

## Front-end reference after the disc mount disappeared — 2026-10-25

The old `/run/media/rick/KAO` directory was absent. `capture_startup_ui32.py` uses a workspace copy of the supplied unpacked disc at `.local/reference/disc-files`, temporarily maps only clone e:/f: to it, and retains the supplied readable ISO for raw e::/f::. It restores directory mappings, Current, INI and SET after closing its owned game. `startup-ui32-20261025-c/report.json` records successful native640×480×32 startup, menus, loading and Level1 entry; all21 original preservation hashes pass. A preceding CD-prompt attempt and short-wait attempt remain recorded separately. This repair changes no original install, mount or original prefix.

## Level11 earned-save entry32 reference

The exact1296-byte Current exported from the browser-earned Level10 completion
was accepted unchanged by the original's Continue/map/Level11 entry sequence.
`level11-earned32-20261025-a` captures native301/1001 and private audio with fresh
D7VK32bit output proof. Native entry position, yaw, camera angles and inventory
match the archived latestD7 browser entry; camera position differs by less than
0.00002units. These are nearby idle ticks, not synchronized pixel or traversal
parity. See `docs/level11-native-reference.md` and the capture's`comparison.json`.
All protected originals, cloned saves/settings, optical links and audio routing
passed restoration checks. The actual owned native process is closed. Ice,
platform, placed-checkpoint and Bonus11 native comparisons remain outstanding.
