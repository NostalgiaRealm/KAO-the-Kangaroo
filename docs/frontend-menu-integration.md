# Original options, controls and save/load helpers

Source inspection and helper implementation, 2026-10-25. This document describes
the helper contract; integrated browser/native32 coverage is recorded separately
in `startup-menu-loading.md`. Static table recovery alone is not visual parity.

`tools/native/export_frontend_menus.py` validates the disc executable SHA256,
reads the52-byte menu records and shipped English localization, and exports
`public/assets/frontend-menus.json`. Main options are at`0x4d8a18`, main load
at`0x4d8180`, save at`0x4d8660`, and keyboard controls at`0x4d7508`. The runtime
contains only prepared metadata and original glyph/slider textures.

## Native layout and behavior

Options: title scale1.3, gap−16; Customize, Restore Keys, Music Volume, Sound
Volume and Brightness scale0.7; Brightness gap16; Menu scale1.0. English slider
labels start atX40, slider texture atX450 with100px width,20px thumb and80px
travel. The native French layout changes these columns; the supplied English
port uses English metadata. Labels and textures use the native selected tint
(255,200,180), normal(180,180,180), disabled(120,120,120). The slider thumb uses
`s_volume.bmp` for brightness too; it does not use the similarly named
`s_gamma.bmp`. All these rules come from`0x4594f0`; retained assembly is
`evidence/native/frontend-menu-layout-disassembly.txt`.

Save/load: title scale1.0 gap−16; nine rows scale0.4, last gap16; Menu scale0.8.
Occupied slots display`KAO1.SAV` through`KAO9.SAV`; empty slots display`EMPTY SLOT`.
Only accessibility labels include slot numbers. Loading disables empty rows;
saving permits them. Native slot selection previews the selected save's map
(`0x449b50`, commands10/11, selected callback with parameter4=2); this requires
caller integration without committing the preview to the active campaign.
Save overwrites immediately and returns to the bare map, as prior runtime
observations established.

Controls: original heading CONTROLS scale0.6 gap−8,14 action rows scale0.35,
last action gap8, Menu scale0.6. Labels startX40, keynamesX380. The selected key
row receives multiplier1.4, not the ordinary menu1.1. Key capture paints the
keyname red while the action label retains its normal selection color. The
256-entry scancode-name table at`0x4d3d20` supplies labels such as UP, LCONTROL,
NUMPAD0 and `undef`. Browser codes map to the original names; unusual browser
keys without a native name use a readable browser-derived fallback.

`0x458a90` bounds Up/Down at the first/last available row. Only successful focus
changes play`engine/mnu_move`; linked page changes play`engine/mnu_entr`.
Left/right sliders change normalized values by float32(.01), clamped0..1.
Restore Keys is an action on the same page, not a page change. Selecting Sound
Volume starts`engine/sfx_test` and leaving the row stops it. Native key capture
removes the newly assigned key from all other14 actions. Delete or Backspace
outside capture clears the selected binding. Preserve empty arrays in settings
normalization to represent intentionally unbound actions. The browser's extra
Pause action and controller/touch mappings remain available through Browser
settings; they must not become inaccessible through this original table.

The generic page transition shares credits timing: previous page through31,
new page at32, complete at63 ticks. It collapses label heights and vertical
positions aboutY330 with the shore/logo orY240 without it. Slider widths also
collapse; thumb position remains X450 +80*value. Input is blocked throughout.

## Brightness

`0x45a410` maps slider0..1 to gamma0.5..3.0. Neutral gamma1 means slider0.2.
The graphics interface invokes the shipped`rdx6f.dll` gamma routine, which
builds identical16-bit ramps forR/G/B and passes them to gamma control. This
is a display-output correction, not a scene-light intensity change. The
exponent is **1/gamma**, established by`0x10001d80`, not guessed.

`evidence/native/frontend-gamma-reference.json` links the executable interface,
DLL hash, addresses and constants. The retained assembly is
`frontend-gamma-ramp-disassembly.txt`. Native entries are
`trunc(65535*pow(i/256,1/gamma))`, i1..255, with entry0=0. Thus even neutral
native gamma has endpoint65279. A continuous browser component transfer over
the full0..1 output range intentionally avoids native ramp quantization and
endpoint darkening. Use sRGB component transfer for browser output; the SVG
default linearRGB changes the meaning. Hardware/Wine application has not been
measured in this static investigation.

## Integration

Import`FrontendMenuView`, `NativeMenuTransition`, `assignNativeBinding` and
`nativeBrightnessGamma` from`src/frontend-menus.js`, plus the helper CSS.
The root must fill the fitted4:3 menu viewport. Keep the scene/logo/music in
the caller. The helper does not open dialogs or mutate campaign/settings.

```js
const view = new FrontendMenuView(root, {
  font: originalFont, metadata: frontendMetadata, creditsMetadata,
  activate: (action, argument) => { /* back/customize/restore/slot/bind */ },
  change: (setting, value) => { /* musicVolume/effectsVolume/brightness */ },
  focus: (action, argument) => { /* slot map preview, sound preview */ },
});
await view.load();
view.setPage('options', {values:settings});
view.setPage('load', {slots:campaign.slots()});
view.setPage('save', {slots:campaign.slots()});
view.setPage('controls', {bindings:settings.bindings, captureAction:null});
view.focusFirst();
view.draw({phase:1, centerY:330, transitioning:false});
// Capture preserves existing DOM controls and focus:
view.setCapture('forward');
// Returns a new bindings object, clearing duplicates:
settings.bindings=assignNativeBinding(settings.bindings,'forward','KeyW');
```

`activate('slot',number)` handles save/load; `activate('bind',actionName)` starts
key capture. `view.controls[index]` corresponds to the native row index, with
holes for noninteractive headings. Real ranges support pointer, keyboard and
the existing controller navigation. Rebuild the controls page after assigning
a key and restore focus to its action. Menu/back is `activate('back')`.

`NativeMenuTransition(creditsMetadata).begin(from,to,tick)` returns false during
an active transition. `update(tick)` returns`page`, `phase`, `transitioning` and,
on settling,`completed:true`. The caller switches real dialogs at the midpoint,
keeps backgrounds consistent, and drains input while transitioning. A timestamp
jump settles the transition instead of adding a cosmetic wait.

Browser settings access belongs outside the original table. Portrait layouts
may reflow hit targets and use DOM labels to preserve readability: the native
0.35/0.4 scales alone are too small on a phone. Such reflow is an intentional
platform adaptation, not verified original layout.

Nine focused source tests pass with`node --test tests/frontend-menus.test.js`.
They cover source rows and signed gaps, slot eligibility and labels, measured
logical options coordinates, map centering, transition input boundaries and
stalls, slider collapse, gamma mapping, all14 control actions/key labels, and
unbinding/duplicate removal. No broad suite or native process was launched by
this helper task.

## Pause hierarchy, entry focus and input polling

Further static recovery adds the level pause table`0x4d8078` and map pause
table`0x4d88d0`. Neither has a PAUSED heading. Level pause contains Continue,
Back To Map, Options, Main Menu; map pause contains Continue, Load Game,
Save Game, Options, Main Menu. Every row uses scale0.9 and gap0.
`44bfef..44c024` initializes level pause with logo flag1, so its center isY330;
`44bf4e..44bf66` initializes map pause with logo0, so its center isY240.
These entry calls clear any submenu transition and select the first available
row, Continue. Escape toggles the top-level pause menu directly. There is no
page-collapse animation merely for opening or closing pause. The submenu
links still use the ordinary collapse animation. The assembly is retained in
`evidence/native/frontend-pause-entry-disassembly.txt`.

The metadata now preserves each context's linked table: `optionsPause` returns
to level pause, `optionsMap` returns to map pause, and their respective
`controlsPause`/`controlsMap` return to the matching options page. `loadMap` and
Save return to map pause. The visual options/control rows are identical across
these variants; caller context determines logo, background and return target.
The helper accepts `setPage('pause')` and `setPage('mapPause')`, dispatching
`resume`, `backMap`, `options`, `mainMenu`, `load`, and `save`. Pass disabled
`load` when no named slots exist. Save remains subject to caller campaign
eligibility. The browser Escape/Back route must return to the immediate parent
submenu without resuming gameplay behind it.

Entry selection is now established from three routines, not just inferred:
`45a1c0` initializes a menu, `458a90` chooses a linked child, and `459e40`
applies the midpoint switch. All scan forward for an enabled selectable row
while explicitly excluding type2 key rows. Therefore Controls initially
selects its bottom Menu row, even if a previously selected key row was cached.
`view.focusInitial()` implements this source rule; `focusFirst()` remains a
simple accessibility helper. The native row index is cached in first-row+48
when following a child link or Escape link. Difficulty defaults to Normal
(index1), but selecting Easy/Hard then escaping preserves that selection when
reopening. Selecting a difficulty to start a game has no child link, so that
Enter path does not update the cached selection. Returning to the main menu
from Options/Difficulty restores the main row that opened the submenu.

There is **no held Up/Down repeat** in the native keyboard menu path:
`44e140` records the first new rising-edge key in`55a6b0`; `458a90` consumes
and clears it for each vertical movement. Left/right slider adjustments instead
read held scancode bytes directly on every rendered menu poll. Their frequency
is therefore originally tied to presentation polling; browser repeat scheduling
must be documented as a timing adaptation if decoupled from render frames.

The slider transparency defect found by the integrated browser screenshot was
fixed in the helper: `458740` requests texture mode1 through`453440` for every
volume/gamma bitmap, the existing original color-key mode. Exact black pixels
must become transparent **before** tinting and scaling. A plain opaque PNG
caused black rectangles which are absent from the native screenshot.
`keyMenuTexture` applies the same exact-black rule as the established character
AlphaTexture preparation path, preserving colored pixels and original alpha.

The expanded focused suite now has12 passing tests, including slider color-key
behavior, exact pause rows/links/centers and source-derived entry selection.
No new native process or browser was launched during this static follow-up.

## Native screenshot corrections

The settled native32 capture (`frontend-native-capture.md`) revealed two
presentation omissions: level pause retains the original inventory HUD, and
map-backed pause/save/load use the full fitted4:3 map. `showMode` now retains
that HUD for gameplay pause; paused/preview map CSS hides the browser action
buttons and restores full map size. Ordinary interactive map controls return
when the menu closes.

`44bfa6` tests the active screen-fade mode via`4541c0`; `44bfb3` tests the
active mask via`457b50`. Ordinary gameplay pause is rejected while either is
nonzero. The new-game opening is125ticks and mask state clears strictly after
its duration. The browser now honors these presentation gates. Focus loss,
rendering interruption and graphics-context loss explicitly bypass them to
suspend safely; the source handler test covers both rejection and focus-loss
suspension. The additional native death/life-transition gate at`5581f0` is
recorded in the native notes and is not inferred from the generic spawn
animation. Browser comparison snapshots wait until tick300 to observe the
settled view rather than freezing the opening mask.
