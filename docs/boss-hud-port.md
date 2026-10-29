# Restored boss-head HUD

The C4/native32 audiovisual comparison exposed missing boss-head icons. The
port now loads all four original64×64 RGBA textures and draws the remaining
hit indicators with the original48×48 size,Y16 and60-unit spacing. The row
starts at`320−30*requiredHits` in the640-wide reference view and keeps that
left edge after hits. Types6/1/3/4 select artwork1/2/3/4 in actor order; the
last matching type wins. The final boss has no such texture in the original.
This restores omitted presentation; it changes no boss rules or counters.

Original endpoint/initializer evidence is in `native-boss-hud.md`.
`src/hud.js` reads the live `NativeBosses` counters supplied by `src/main.js`.
Boss icons draw before the ordinary inventory, and the accessible canvas label
includes the remaining hits. Source-app initialization sets the pause-layout
class after the asynchronous boss setup as well as on later mode changes.

The browser pause button moves below the original inventory row in these
boss scenes. It remains44×44 CSS pixels and follows the fitted game rectangle
and HUD scale. This is a browser control placement adaptation, preserving the
original artwork's visibility. The row retains the existing responsive HUD
center anchor for wider and portrait views; original X320 remains authoritative
at640×480.

## Focused validation

- The original execution fixture has23 initializer cases and66 draw cases,
  including all difficulty totals, four textures, remaining/excess hits,
  disabled-hero input, clocks, mixed actor order and handle−1/0. It records87
  direct sprite submissions plus42 initializer-followed submissions.
- Three new source tests compare the actual canvas submissions against all65
  representable asset/absent-handle draw cases and all23 initializer cases,
  then check fixed row placement and responsive anchors. The controlled native
  device handle0 probe has no corresponding PNG handle in the port and is
  explicitly outside that asset mapping comparison.
- One existing boss/bonus/ordinary inventory visibility test passes. No health,
  physics, audio or unrelated test suite was rerun.
- One focused browser invocation passes8 original-art/type/count panels and3
  CSS layout sizes, then enters Boss1 through ordinary Continue/map controls
  in a fresh isolated context containing the unchanged genuine Level6 save.
  At tick121 it has100health and three visible bear icons at X230/290/350;
  each48×48 region contains1388 nontransparent pixels. The pause control is
  at(16,76),44×44, clear of the native row. No fight was repeated for this fix.
- Both the panel image and actual entry screenshot were inspected. These are
  Linux headless Chromium/Canvas2D and SwiftShader source-app checks, not
  physical-device or native pixel parity.

One production build transforms184modules in417ms, yielding
`index-DZOuRK_h.js` and`index-D-drXq-v.css`. Exactly `src/hud.js`, `src/main.js`
and `src/style.css` differ from archived C4 product source; the remaining
source is unchanged. Browser-checked source hashes are retained and match the
built source. The new production bundle has no separate runtime rerun yet.
The genuine Level09 campaign continues on immutable BJ until a durable
level-completion migration is appropriate.

Evidence: `evidence/native/boss-hud-emulated.json`,
`boss-hud-port-tests.txt`, `boss-hud-inventory-gate-test.txt`,
`evidence/browser/boss-hud-presentation/result.json`, `panels.png`,
`ordinary-entry.png`, and `evidence/browser/boss-hud-build.txt`.
