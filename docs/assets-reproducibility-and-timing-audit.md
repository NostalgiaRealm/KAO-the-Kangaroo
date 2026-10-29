# Isolated asset preparation and timing coverage audit

Audit date: 2026-10-25. The retained browser build was `index-ooNM-ht5.js`, SHA-256 `44f935ebfe57028b9200fd15ff3a76f0ca4adc2ec28f5a9beb9c26e0dc832714`. This audit did not replace public assets, rebuild the product, access the preserved campaign browser, or write to the original installation.

## Clean preparation

`evidence/assets-reproducibility-oonm.json` records a successful fresh preparation from all four original inputs (`kao.pak`, `kao.exe`, `x-ray.avi`, `tate.avi`), using copied converter/exporter sources in `.local/reference/asset-repro-oonm`. It records their hashes, exact command, full generated inventory, original hashes before/after, and unchanged public tree/build proof. The original four files, six copied tools, current prepared assets and built bundle were unchanged throughout conversion.

The run took 13.95 seconds at low priority on one CPU, parsed 2,979 members, 65 scenes and 303 models, and reported no conversion errors. It produced the same 2,928 output paths: 2,621 files were byte-identical and 307 differed. This is **not a byte-identical full rebuild**. The exhaustive classification in `evidence/assets-reproducibility-oonm-classification.json` binds every changed file to its captured hashes:

| Files | Difference | Runtime significance |
| --- | --- | --- |
| 302 models | 2,245 original `parentIndex` fields newly exported | Current sole consumer is the hero eye/head presentation. That hero model already contains its original parent indices. No consumed value differs in these 302 models. |
| 2 JSON files | Key order only: hero model and `scenes/level.21.json` | Entire parsed values equal. |
| 1 manifest | 1,279 image annotations, 304 changed record-output hash maps, two video output hashes | Removing only these annotations and substituting corresponding prior hashes makes the complete manifest equal. |
| 2 MP4 videos | Automatic x264 thread count: current files used seven, isolated one-CPU run used one | Explicit seven-thread re-encoding reproduces both existing files byte-for-byte. |

All image, audio and text outputs reproduce byte-for-byte. The three native shared-texture corrections also reproduce: active checkpoint uses the available checkpoint texture; Windows hero bottle and cosmos use the hero texture. Both prepared-model and manifest mappings agree. All 307 differences are classified; no prepared file was silently replaced.

`parentIndex` is consumed only by `nativeBoneDescendants` in `src/game/player-bone-presentation.js`, for the hero's head/eyes. Current and freshly generated `models/charact/denis.win/output.bin.json` are semantically identical. Therefore the new parent metadata on other models does not establish a runtime defect or justify a mass regeneration.

The explicit video follow-up is retained in `evidence/assets-reproducibility-oonm-video-threads7.json`. With FFmpeg 8.1.3 / x264 core165 r3222, the encoder settings differed only in thread count. The isolated follow-up adds `-threads:v 7` to the existing H.264 CRF18/YUV420P, AAC192k, fast-start recipe. This establishes reproduction in the tested environment, not bitwise stability across arbitrary encoder versions.

### Reproduce without replacing the current assets

Use a new tag; the helper refuses existing workspaces/reports:

```sh
python3 tools/audit_preparation_reproducibility.py \
  --source '/path/to/original/KAO the Kangaroo' --tag UNIQUE
```

It copies the six exact preparation sources into a fresh project-shaped directory, sets fresh `public/assets`, `extracted` and `decoded` directories, and executes the copied pipeline there. `evidence/assets-reproducibility-oonm-driver.py` preserves the exact driver executed for this audit; its hash matches the report. The current helper only shortens final console output; report/conversion logic is unchanged. `tools/classify_preparation_reproducibility.py` separately verifies and classifies this retained run; an initial classification attempt used the wrong video-report field name and stopped before writing anything, then the corrected classifier passed.

Using `--output` alone is not complete isolation: native exporters derive evidence/localization paths from their script root, and the main converter writes a cwd evidence report/compiler cache. The copied project layout is intentional. Complete preparation also needs `kao.exe` for progression, frontend, startup and cinematic metadata. The runtime uses prepared relative assets; source installation and native tools are preparation dependencies, not browser runtime dependencies. The separate copied-site resource/request audit provides browser evidence for that runtime boundary.

## Timing evidence scope

`evidence/native/timing-coverage-oonm.json` inventories current relative import closures and retained evidence. The historical seven-schedule reports cover 125, 30, 60, 120, 144, 240 Hz and an irregular schedule for 2,000 ticks. They contain no embedded source hashes. Their retention beside a later source archive does not prove they ran that later source. They remain historical checks, not fresh execution of every latest component or validation on physical displays.

At this audit snapshot, the two validator import closures (44 and 50 files) matched the DAk source archive; neither imports `TriangleWorld` or `src/game/collision.js`. Their world fixtures use prescribed ground/wall/pose adapters. Thus rerunning all seven schedules would not test the new carry cutoff.

The older focused player reports had stale hashes for player, vehicle, lifecycle and scene-event sources. A narrow refresh was run instead:

```sh
node tools/validate_control_cache_timing.mjs evidence/native/player-latest-two-schedule-oonm.json
```

It passed 60 Hz and irregular schedules with identical 2,000-sample state/event/audio histories for its player/cache/input/delay/camera/pickup/checkpoint/death/sound and speed/ice/pause fixtures. All 12 recorded source hashes matched, with before/after source protection. This is CPU fixture validation; it does not extend to AI/bosses/hazards, native audio output, full gameplay, the physical display, or browser backend behavior. Main/menu/WebAudio changes are outside this validator's imported closure and require their own focused checks.

The carry change has separate native-instruction and latest-built browser evidence: `evidence/native/level12-platform-carry-bounded.json` and `evidence/browser/platform-carry-built-oonm-c.json`. Native 99/100/101 displacement behavior, preserved support ownership, one original Level12 displacement, and ordinary moving support were checked in the actual built browser. See `native-level12-platform-carry.md`. No full suite was rerun for this audit.
