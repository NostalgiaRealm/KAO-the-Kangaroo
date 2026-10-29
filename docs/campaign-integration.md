# Campaign, world map and saves

`src/game/campaign.js` implements the original v4 committed campaign state over `BrowserStore`. Its serialized bytes use `src/game/native-save.js`, including the original checksum. Slot 0 is `current.sav`, slots 1–9 are `kao1.sav`–`kao9.sav`; browser keys are `campaign:0` through `campaign:9` within the store's namespace. Original installation saves are never written by this module.

Construct `new NativeCampaign(store, await fetch('/assets/progression.json').then(r => r.json()))`. The metadata contains all 31 original progression entries, the executable's four-direction neighbor table, difficulty-specific main-stage requirements and literal bonus targets from shipped scripts. It also contains map images, region rectangles and count text coordinates.

## Main menu and map integration

- `slots()` returns 10 objects with `slot`, `exists`, `valid`, and decoded summary fields. Invalid/corrupt storage includes `error`; show that error when the user requests the damaged save. Fresh `Continue` is disabled without a valid slot 0. `Load Game` is disabled if there are no valid named slots.
- `newGame(1|2|4)` writes current immediately and returns a level-entry descriptor. Normal is `2`. New Game enters the first level directly, not the map.
- `loadSlot(0)` returns `mapState()` for Continue. `loadSlot(1..9)` returns the selected save's map state and makes that campaign current. Neither resumes a running checkpoint archive.
- `mapState()` returns `{selected, sceneId, difficulty, unlocked, inventory, collected, required}`. `select('left'|'right'|'up'|'down')` follows only the original neighbor if unlocked and reports whether it moved. `selectLevel(index)` supports an explicit browser pointer adaptation; original map input is arrows and Return, with no native mouse hit testing found.
- `enterLevel()` returns the entry descriptor for the selected level. It resets health to 100 and carried checkpoints to 1 and loads committed inventory/collected item bits.
- Map Escape opens Continue, Load Game, Save Game, Options, Main Menu. In-level pause is Continue, Back to Map, Options, Main Menu; Save Game belongs to the map.
- `saveSlot(1..9)` writes the committed map campaign, including immediately overwriting an occupied slot when selected. This Windows build shows no overwrite confirmation; the bounded native capture verified this. Optional `{overwrite:false}` enables a caller guard and throws `CampaignError` with code `slot-occupied`, but that is not the native save menu behavior. Saving while a level is active is rejected. After saving, show the bare map, not the save list or pause menu.
- Call `flushCurrent()` when leaving/tearing down the map to persist changed selection. The original marks selection dirty and writes current on map teardown. Storage errors are thrown visibly; do not silently ignore them.
- `exportSlot(slot)` returns native bytes. `importSlot(bytes,slot,{overwrite})` validates signature, checksum, size and level count before writing. Neither changes the active campaign until `loadSlot` is called.

## Entry descriptors and staged progress

An entry has `{kind,index,sceneId,difficulty,inventory,collectedWords,itemCount,levelEntry,restore}`. `kind` is `main` or `bonus`. The caller loads the scene, creates the player, copies inventory, and initializes `NativePickups` with the same difficulty. A nonzero saved `itemCount` must equal the scene's item count; reject mismatches, matching `0x4b06b0`. Then use `pickups.applyCollectedState(entry.collectedWords,{levelEntry:entry.levelEntry})`.

The `{player,pickups,vehicleTicks?}` snapshot parameter uses actual `NativePlayer` and `NativePickups` fields. `snapshot()` stages current inventory and inactive-item bits, and counts newly inactive coin/life/glove records once. The native test is the active byte, including difficulty-excluded items; it does not test a separate collected flag. Random items count their resolved type. Staging never commits the campaign to disk.

`backToMap()` discards the active temporary record and inventory, preserving the last committed campaign. This is distinct from stage completion and matches the native Back to Map command plus the observed coin reset. `finishScene(snapshot)` snapshots and commits an ordinary main level, unlocks/selects the native next entry, writes current, and returns `{kind:'map',...mapState()}`. It ignores the obsolete target string supplied by ordinary `vNext(...)`: the original enters the map. Persistent coins are truncated to WORD and gloves/lives to BYTE, matching the native assignment. Vehicle records retain the greatest tick count at progression indices 2,9,14,21,26.

The last boss returns `{kind:'outro',sceneId:'movies/outro'}` without committing. Call `finishOutro()` when that cinematic completes; it performs the normal commit/map action. EXTRA unlocks only on Normal/Hard without cheats, with all 30 regular entries unlocked and each stage's combined main+bonus collected coins meeting its main-stage configured requirement. There is no invented aggregate bonus requirement.

## Bonus archives and death

The production main loop uses `queueNativeSceneTransition(request,tick,{pending,bonusArchive})` before starting a fade. Native `0x44cf00` rejects an existing transition or parent bonus archive; it does not test misc `bonus.*` properties. Script/zone difficulty rules remain authoritative. See `docs/native-bonus-transition.md` for the original-code fixture and the corrected20-map entrance blocker.

`beginBonus(literalSceneId,snapshot,worldArchive)` stages main progress and returns the bonus entry with current health/inventory. The target must appear in that main scene's shipped `vBonus` script. `worldArchive` is a deep-copied, caller-owned complete main-world checkpoint state, including scene, player pose, simulation tick, object states and current checkpoint archives. Campaign code cannot invent omitted world state.

`finishScene(snapshot)` in a bonus acts as `returnFromBonus(snapshot)`: it stages bonus records and returns a main entry with `restore` containing the main archive, `levelEntry:false`, and the current bonus health/inventory. Restore the world archive and apply returned inventory afterward. Reapply parent collected words only when `restoreCollectedState` is true: original `5581ec` is set by a consumed death/retry inside the bonus. A death-free return preserves archived pickup states exactly. Neither transition commits disk. Back to Map from a bonus discards both temporary records.

Ordinary death/retry is handled by `NativeLifecycle`; retain this campaign's temporary state through retries. `gameOver()` removes current logically by storing null, resets the campaign, and returns `{kind:'main-menu',continueAvailable:false}`. Named saves remain available.

## Map rendering and reproduction

`progression.json` has `levels[i].map.sourceRect` in 768×576 source pixels and `logicalRect` in the original 640×480 logical canvas. Rectangles are `[x,y,width,height]`. The exporter computes inclusive native endpoints exactly. Scale each entire opaque source image to 640×480 first, then copy the corresponding logical rectangle. `02.opaque.png` is the full base and unlocked state, `01.opaque.png` locked, and `03.opaque.png` selected highlight. Alpha in the original TGA is region ID 100–130, not visual transparency.

Selected pulse uses `t=timer&2047; if(t>1023)t=2048-t; alpha=(t*255)>>10`, then integer RGB `(unlocked*alpha+selected*(255-alpha))/255`. The protected `CallDLL` timer alias is unresolved; millisecond units are inferred. Bottom inventory text is left aligned at lives `(80,420)`, gloves `(220,420)`, coins `(380,420)`, using native format `*%i` (asterisk followed by count). Selected `%i/%i` collected/required text is centered at `(565,90)`, `(565,200)`, `(565,310)`, respectively. All use font scale 0.6. If required is negative, print `*%i` left aligned.

Regenerate after normal asset preparation:

```sh
python3 tools/native/export_progression_reference.py '/home/rick/Games/kao-original-disc/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe' --output public/assets
node --test tests/campaign.test.js
```

The exporter validates the original-disc executable SHA256 before reading addresses. It writes `evidence/native/progression-reference.json`, `menu-camera.json` and `cinematic-timeline.json` as well. `--skip-cinematics` needs only manifest, decoded text and map PNGs; omit it to derive the cinematic timeline from the prepared camera tracks.

The campaign tests exercise persistence, corruption, immediate overwrite, failure/retry, bitmap/count semantics, bonus staging/return, map navigation, final outro, EXTRA and game-over deletion. These are source-derived behavioral tests, not a claim that the entire native campaign or every caller world archive has been played through. Native occupied rows display their filename (`KAO1.SAV`), with no level/difficulty/date summaries; empty rows show `EMPTY SLOT`.
